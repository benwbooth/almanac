#!/usr/bin/env python3
"""End-to-end feature test suite for Almanac (CLI + UIPROBE_SCRIPT GUI)."""

import json
import os
import select
import socket
import struct
import subprocess
import sys
import tempfile
import threading
import time
import zlib
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
BIN = ROOT / "out" / "almanac"


def make_env(tmp_dir: Path, extra: dict | None = None) -> dict:
    env = os.environ.copy()
    env["XDG_CONFIG_HOME"] = str(tmp_dir / "config")
    env["XDG_DATA_HOME"] = str(tmp_dir / "data")
    env["XDG_CACHE_HOME"] = str(tmp_dir / "cache")
    env["XDG_STATE_HOME"] = str(tmp_dir / "state")
    env["BEN_NO_CRASH_UI"] = "1"
    env["BEN_UI_PERF"] = "1"
    for k in ("UIPROBE_SCRIPT", "UIPROBE_OUT", "BENUI_SCREENSHOT"):
        env.pop(k, None)
    if extra:
        env.update(extra)
    return env


def decode_png_rgba(path: Path) -> tuple[int, int, bytes]:
    """Minimal pure-stdlib PNG decoder supporting 8-bit RGB/RGBA non-interlaced PNGs."""
    data = path.read_bytes()
    assert data[:8] == b"\x89PNG\r\n\x1a\n", f"Invalid PNG header: {path}"
    pos = 8
    width = height = bit_depth = color_type = 0
    idat = bytearray()
    while pos < len(data):
        length = struct.unpack(">I", data[pos : pos + 4])[0]
        ctype = data[pos + 4 : pos + 8]
        chunk = data[pos + 8 : pos + 8 + length]
        pos += 12 + length
        if ctype == b"IHDR":
            width, height, bit_depth, color_type, comp, filt, interlace = struct.unpack(
                ">IIBBBBB", chunk
            )
            assert bit_depth == 8 and interlace == 0, f"Unsupported PNG format: {bit_depth}/{interlace}"
        elif ctype == b"IDAT":
            idat.extend(chunk)
        elif ctype == b"IEND":
            break
    bpp = 4 if color_type == 6 else 3
    raw = zlib.decompress(bytes(idat))
    stride = width * bpp
    out = bytearray(height * stride)
    in_pos = 0
    for y in range(height):
        ftype = raw[in_pos]
        in_pos += 1
        row_off = y * stride
        for x in range(stride):
            val = raw[in_pos + x]
            a = out[row_off + x - bpp] if x >= bpp else 0
            b = out[row_off - stride + x] if y > 0 else 0
            c = out[row_off - stride + x - bpp] if (x >= bpp and y > 0) else 0
            if ftype == 0:
                recon = val
            elif ftype == 1:
                recon = (val + a) & 0xFF
            elif ftype == 2:
                recon = (val + b) & 0xFF
            elif ftype == 3:
                recon = (val + ((a + b) >> 1)) & 0xFF
            elif ftype == 4:
                p = a + b - c
                pa, pb, pc = abs(p - a), abs(p - b), abs(p - c)
                pr = a if (pa <= pb and pa <= pc) else (b if pb <= pc else c)
                recon = (val + pr) & 0xFF
            else:
                raise ValueError(f"Unsupported PNG filter {ftype}")
            out[row_off + x] = recon
        in_pos += stride
    if bpp == 3:
        rgba = bytearray(width * height * 4)
        for i in range(width * height):
            rgba[i * 4 : i * 4 + 3] = out[i * 3 : i * 3 + 3]
            rgba[i * 4 + 3] = 255
        return width, height, bytes(rgba)
    return width, height, bytes(out)


def region_diff_ratio(
    img1: tuple[int, int, bytes],
    img2: tuple[int, int, bytes],
    x0: int,
    y0: int,
    x1: int,
    y1: int,
    step: int = 2,
) -> float:
    w1, h1, b1 = img1
    w2, h2, b2 = img2
    assert (w1, h1) == (w2, h2), f"Image size mismatch: {(w1, h1)} vs {(w2, h2)}"
    x0, y0 = max(0, x0), max(0, y0)
    x1, y1 = min(w1, x1), min(h1, y1)
    diff = 0
    total = 0
    for y in range(y0, y1, step):
        row = y * w1 * 4
        for x in range(x0, x1, step):
            off = row + x * 4
            if (
                abs(b1[off] - b2[off]) > 8
                or abs(b1[off + 1] - b2[off + 1]) > 8
                or abs(b1[off + 2] - b2[off + 2]) > 8
            ):
                diff += 1
            total += 1
    return diff / max(1, total)


def region_unique_colors(
    img: tuple[int, int, bytes], x0: int, y0: int, x1: int, y1: int, step: int = 4
) -> int:
    w, h, b = img
    x0, y0 = max(0, x0), max(0, y0)
    x1, y1 = min(w, x1), min(h, y1)
    colors = set()
    for y in range(y0, y1, step):
        row = y * w * 4
        for x in range(x0, x1, step):
            off = row + x * 4
            colors.add((b[off] >> 3, b[off + 1] >> 3, b[off + 2] >> 3))
    return len(colors)


def collect_texts(node: dict, out: list[dict] | None = None) -> list[dict]:
    if out is None:
        out = []
    if "text" in node and node["text"]:
        out.append(node)
    for ch in node.get("c", []):
        collect_texts(ch, out)
    return out


def find_nodes(node: dict, *, id_name: str | None = None, type_name: str | None = None) -> list[dict]:
    res = []

    def walk(n: dict) -> None:
        ok = True
        if id_name is not None and n.get("id") != id_name:
            ok = False
        if type_name is not None and n.get("t") != type_name:
            ok = False
        if ok:
            res.append(n)
        for ch in n.get("c", []):
            walk(ch)

    walk(node)
    return res


def color_luminance(hex_color: str) -> float:
    s = hex_color.lstrip("#")
    if len(s) == 8:
        s = s[2:]
    r = int(s[0:2], 16)
    g = int(s[2:4], 16)
    b = int(s[4:6], 16)
    return 0.299 * r + 0.587 * g + 0.114 * b


class Runner:
    def __init__(self) -> None:
        self.passed: list[str] = []
        self.failed: list[tuple[str, str]] = []

    def run_test(self, name: str, fn) -> None:
        try:
            fn()
            self.passed.append(name)
            print(f"[PASS] {name}")
        except Exception as exc:
            self.failed.append((name, str(exc)))
            print(f"[FAIL] {name}: {exc}")


def main() -> int:
    if not BIN.exists():
        print(f"ERROR: Almanac binary not found at {BIN}", file=sys.stderr)
        return 1

    r = Runner()

    with tempfile.TemporaryDirectory(prefix="almanac-features-") as tmp:
        tmp_dir = Path(tmp)

        # ── 1. CLI Tests ──────────────────────────────────────────────────────
        def test_cli_version() -> None:
            cp = subprocess.run(
                [str(BIN), "--version"],
                env=make_env(tmp_dir),
                capture_output=True,
                text=True,
                timeout=30,
            )
            assert cp.returncode == 0, f"exit={cp.returncode} stderr={cp.stderr}"
            assert "almanac 0.1.0" in cp.stdout, f"unexpected stdout: {cp.stdout!r}"

        def test_cli_help() -> None:
            cp = subprocess.run(
                [str(BIN), "--help"],
                env=make_env(tmp_dir),
                capture_output=True,
                text=True,
                timeout=30,
            )
            assert cp.returncode == 0, f"exit={cp.returncode} stderr={cp.stderr}"
            for flag in ("--events", "--open-event", "--new-event", "--compose", "--sample", "--screenshot"):
                assert flag in cp.stdout, f"missing {flag} in --help output"

        def test_cli_events_sample() -> None:
            cp = subprocess.run(
                [str(BIN), "--events", "2026-12-01", "2027-01-31", "--sample"],
                env=make_env(tmp_dir),
                capture_output=True,
                text=True,
                timeout=30,
            )
            assert cp.returncode == 0, f"exit={cp.returncode} stderr={cp.stderr}"
            payload = json.loads(cp.stdout)
            assert "calendars" in payload and len(payload["calendars"]) >= 1, "missing calendars"
            assert "events" in payload and len(payload["events"]) >= 3, "missing events"
            titles = {ev.get("title", "") for ev in payload["events"]}
            for expected in ("Team stand-up", "Pay rent", "Sam Lee's Birthday"):
                assert expected in titles, f"missing sample event {expected!r} in {titles}"

        r.run_test("CLI --version", test_cli_version)
        r.run_test("CLI --help", test_cli_help)
        r.run_test("CLI --events --sample", test_cli_events_sample)

        # ── 2. Interactive GUI Tests via UIPROBE_SCRIPT ───────────────────────
        probe_out = tmp_dir / "probe_out"
        probe_out.mkdir(parents=True, exist_ok=True)
        script_path = tmp_dir / "probe.txt"
        script_path.write_text(
            "\n".join(
                [
                    "wait 250",
                    "paint",
                    "dump init",
                    "shot thread0",
                    # Hover / tooltip on AppMenu button (28, 26)
                    "move 28 26",
                    "wait 950",
                    "paint",
                    "shot hover_tooltip",
                    "move 640 26",
                    "wait 300",
                    # Select second thread (Riley Park) & capture body render
                    "click 390 211",
                    "wait 300",
                    "paint",
                    "dump thread1",
                    "shot thread1",
                    # Sidebar switching: Flagged -> Archive -> Inbox
                    "click 110 144",
                    "wait 200",
                    "paint",
                    "dump sidebar_flagged",
                    "click 110 317",
                    "wait 200",
                    "paint",
                    "dump sidebar_archive",
                    "click 110 94",
                    "wait 200",
                    "paint",
                    "dump sidebar_inbox",
                    # Scrolling message list
                    "wheel 390 350 -360",
                    "wait 150",
                    "paint",
                    "dump scrolled_down",
                    "wheel 390 350 360",
                    "wait 150",
                    "paint",
                    "dump scrolled_up",
                    # Search filtering ('budget')
                    "key f ctrl",
                    "wait 150",
                    "type budget",
                    "wait 600",
                    "paint",
                    "dump search_budget",
                    "key Escape",
                    "wait 150",
                    "key Escape",
                    "wait 150",
                    # Calendar view (Ctrl+2)
                    "key 2 ctrl",
                    "wait 200",
                    "paint",
                    "dump cal_view",
                    # Contacts view (Ctrl+3)
                    "key 3 ctrl",
                    "wait 200",
                    "paint",
                    "dump contacts_view",
                    # Back to Mail (Ctrl+1)
                    "key 1 ctrl",
                    "wait 200",
                    "paint",
                    # AppMenu -> View -> Light Appearance
                    "click 28 26",
                    "wait 150",
                    "move 112 146",
                    "wait 250",
                    "paint",
                    "dump view_submenu",
                    "click 363 409",
                    "wait 200",
                    "paint",
                    "dump theme_light",
                    # AppMenu -> View -> Dark Appearance
                    "click 28 26",
                    "wait 150",
                    "move 112 146",
                    "wait 250",
                    "click 363 436",
                    "wait 200",
                    "paint",
                    "dump theme_dark",
                    # Titlebar drag
                    "press 640 26",
                    "move 700 40",
                    "wait 50",
                    "release 700 40",
                    "wait 100",
                    "paint",
                    "dump after_drag",
                    # PaneGrip drag on sidebarPane right edge (default w=220, grip x=216..225)
                    "press 220 300",
                    "move 250 300",
                    "wait 50",
                    "move 280 300",
                    "wait 50",
                    "release 280 300",
                    "wait 150",
                    "paint",
                    "dump after_pane_grip",
                    "quit",
                ]
            )
            + "\n"
        )

        gui_cp = subprocess.run(
            [str(BIN), "--sample"],
            env=make_env(
                tmp_dir,
                {
                    "UIPROBE_SCRIPT": str(script_path),
                    "UIPROBE_OUT": str(probe_out),
                },
            ),
            capture_output=True,
            text=True,
            timeout=90,
        )

        def load_dump(name: str) -> dict:
            p = probe_out / f"{name}.json"
            assert p.exists(), f"missing dump {p} (exit={gui_cp.returncode})"
            data = json.loads(p.read_text())
            assert isinstance(data, list) and len(data) >= 1, f"empty window list in {name}"
            return data[0]["root"]

        def test_gui_exit_ok() -> None:
            assert gui_cp.returncode == 0, f"GUI probe exited {gui_cp.returncode}:\n{gui_cp.stderr[-1000:]}"

        def test_hover_tooltip() -> None:
            img0 = decode_png_rgba(probe_out / "thread0.png")
            img_tip = decode_png_rgba(probe_out / "hover_tooltip.png")
            ratio = region_diff_ratio(img0, img_tip, 0, 35, 340, 100, step=1)
            assert ratio > 0.02, f"Expected tooltip pixels to render below AppMenu button, diff_ratio={ratio:.4f}"

        def test_thread_selection_and_body_render() -> None:
            assert "page reloaded" in gui_cp.stderr, "Missing ALMANAC-PANE page reloaded log"
            assert "loading succeeded" in gui_cp.stderr, "Missing ALMANAC-PANE loading succeeded log"
            img0 = decode_png_rgba(probe_out / "thread0.png")
            img1 = decode_png_rgba(probe_out / "thread1.png")
            # Reader pane is x=560..1280, y=52..800
            uniq0 = region_unique_colors(img0, 560, 52, 1280, 800)
            uniq1 = region_unique_colors(img1, 560, 52, 1280, 800)
            diff = region_diff_ratio(img0, img1, 560, 52, 1280, 800, step=2)
            assert uniq0 >= 4 and uniq1 >= 4, f"Reader pane appears blank: uniq0={uniq0}, uniq1={uniq1}"
            assert diff > 0.01, f"Selecting second thread did not change rendered body: diff={diff:.4f}"

        def test_sidebar_switching() -> None:
            def header_texts(root: dict) -> list[str]:
                return [n["text"] for n in collect_texts(root) if 220 <= n["x"] <= 460 and n["y"] < 50]

            def subjects(root: dict) -> list[str]:
                return [n["text"] for n in collect_texts(root) if n.get("id") == "rowSubject"]

            init_root = load_dump("init")
            flagged_root = load_dump("sidebar_flagged")
            archive_root = load_dump("sidebar_archive")
            inbox_root = load_dump("sidebar_inbox")

            assert "Inbox" in header_texts(init_root), f"init header={header_texts(init_root)}"
            assert "Flagged" in header_texts(flagged_root), f"flagged header={header_texts(flagged_root)}"
            assert len(subjects(flagged_root)) < len(subjects(init_root)), (
                f"Flagged did not filter message list: {len(subjects(flagged_root))} vs {len(subjects(init_root))}"
            )
            assert "Archive" in header_texts(archive_root), f"archive header={header_texts(archive_root)}"
            assert subjects(archive_root) != subjects(flagged_root), "Archive list matched Flagged list"
            assert "Inbox" in header_texts(inbox_root), f"inbox return header={header_texts(inbox_root)}"
            assert len(subjects(inbox_root)) == len(subjects(init_root)), "Inbox return did not restore list"

        def test_message_list_scroll() -> None:
            init_ml = find_nodes(load_dump("sidebar_inbox"), id_name="messageList")
            down_ml = find_nodes(load_dump("scrolled_down"), id_name="messageList")
            up_ml = find_nodes(load_dump("scrolled_up"), id_name="messageList")
            assert init_ml and down_ml and up_ml, "messageList node missing"
            y0 = float(init_ml[0].get("contentY", 0.0))
            y_down = float(down_ml[0].get("contentY", 0.0))
            y_up = float(up_ml[0].get("contentY", 0.0))
            assert y_down > y0 + 50.0, f"Expected wheel down to increase contentY: y0={y0}, y_down={y_down}"
            assert y_up < y_down - 50.0, f"Expected wheel up to decrease contentY: y_down={y_down}, y_up={y_up}"

        def test_search_filtering() -> None:
            root = load_dump("search_budget")
            texts = collect_texts(root)
            all_str = [n["text"] for n in texts]
            subjects = [n["text"] for n in texts if n.get("id") == "rowSubject"]
            assert "budget" in all_str, f"Search input did not receive 'budget': {all_str[:20]}"
            assert any("budget" in s.lower() for s in subjects), f"No budget subject found: {subjects}"
            assert len(subjects) == 1, f"Expected 1 filtered subject for 'budget', got {subjects}"

        def test_calendar_view() -> None:
            root = load_dump("cal_view")
            texts = {n["text"] for n in collect_texts(root)}
            for expected in ("Calendar", "Day", "Week", "Month", "Year", "Today"):
                assert expected in texts, f"Missing Calendar UI text {expected!r}"

        def test_contacts_view() -> None:
            root = load_dump("contacts_view")
            texts = {n["text"] for n in collect_texts(root)}
            for expected in ("Contacts", "All Contacts", "12 cards", "Friends", "Coworkers"):
                assert expected in texts, f"Missing Contacts UI text {expected!r}"

        def test_appmenu_view_appearance() -> None:
            sub_texts = {n["text"] for n in collect_texts(load_dump("view_submenu"))}
            assert "Light Appearance" in sub_texts and "Dark Appearance" in sub_texts, (
                f"View submenu missing appearance entries: {sorted(sub_texts)}"
            )
            light_roots = find_nodes(load_dump("theme_light"), id_name="shotRoot")
            dark_roots = find_nodes(load_dump("theme_dark"), id_name="shotRoot")
            assert light_roots and dark_roots, "shotRoot missing in theme dumps"
            light_c = light_roots[0].get("color", "")
            dark_c = dark_roots[0].get("color", "")
            assert light_c != dark_c, f"Theme color did not change: light={light_c} dark={dark_c}"
            assert color_luminance(light_c) > color_luminance(dark_c) + 80.0, (
                f"Expected Light Appearance brighter than Dark Appearance: light={light_c}, dark={dark_c}"
            )

        def test_titlebar_drag() -> None:
            root = load_dump("after_drag")
            shot_roots = find_nodes(root, id_name="shotRoot")
            assert shot_roots, "shotRoot missing after titlebar drag"
            texts = {n["text"] for n in collect_texts(root)}
            assert "Mail" in texts and "Inbox" in texts, "UI corrupted after titlebar drag"

        def test_pane_grip_drag() -> None:
            before_nodes = find_nodes(load_dump("after_drag"), id_name="sidebarPane")
            after_nodes = find_nodes(load_dump("after_pane_grip"), id_name="sidebarPane")
            assert before_nodes and after_nodes, "sidebarPane node missing"
            w_before = float(before_nodes[0]["w"])
            w_after = float(after_nodes[0]["w"])
            assert w_after >= w_before + 30.0, (
                f"PaneGrip drag did not widen sidebarPane (MouseArea pointer grab): "
                f"before={w_before:.1f}, after={w_after:.1f}"
            )

        r.run_test("GUI probe session clean exit", test_gui_exit_ok)
        r.run_test("Hover / tooltip renders on AppMenu button", test_hover_tooltip)
        r.run_test("Thread selection & message body render", test_thread_selection_and_body_render)
        r.run_test("Mail sidebar switching (Inbox / Flagged / Archive)", test_sidebar_switching)
        r.run_test("Message list scrolling (contentY down & up)", test_message_list_scroll)
        r.run_test("Search filtering ('budget')", test_search_filtering)
        r.run_test("Calendar view (Ctrl+2)", test_calendar_view)
        r.run_test("Contacts view (Ctrl+3)", test_contacts_view)
        r.run_test("AppMenu -> View -> Light/Dark Appearance", test_appmenu_view_appearance)
        r.run_test("Titlebar drag (ChromeTitleArea)", test_titlebar_drag)
        r.run_test("PaneGrip drag resizes sidebarPane (MouseArea pointer grab)", test_pane_grip_drag)

        # ── 3. Regression Tests (Privacy Banner, Bridge Pump, Keyring/Accounts, RSS) ──
        def test_remote_privacy_banner_css() -> None:
            src = (ROOT / "src" / "qml" / "MessagePage.ben").read_text()
            assert ".remote .grow{flex:1 1 200px;min-width:160px;overflow-wrap:break-word}" in src, (
                "MessagePage.ben missing fixed .remote .grow CSS"
            )
            assert ".remote .grow{min-width:0;overflow-wrap:anywhere}" not in src, (
                "MessagePage.ben still contains broken 1-char-per-line .remote .grow CSS"
            )

        def test_bridge_pump_and_accounts_fixes() -> None:
            bridge_src = (ROOT / "src" / "bridge.ben").read_text()
            pump_start = bridge_src.index("pub def pump -> ()")
            pump_end = bridge_src.index("def hook_status_text", pump_start)
            pump_body = bridge_src[pump_start:pump_end]
            for field in ("st.open_url", "st.signing_in", "st.accounts_fallback", "st.accounts_gone", "st.is_dirty"):
                assert field in pump_body, f"bridge.ben pump() missing {field} change detection"

            live_types_src = (ROOT / "src" / "live_types.ben").read_text()
            assert 'dbus_secret_get_kv KEYCHAIN_SERVICE "username"' in live_types_src, (
                "live_types.ben must query keyring via username attribute (matching Rust keyring crate)"
            )
            accounts_src = (ROOT / "src" / "accounts.ben").read_text()
            assert 'raw.starts_with "dbus reply error: "' in accounts_src, (
                "accounts.ben map_err must strip dbus reply error prefix for SignedOut/NotAllowed"
            )
            mailstore_src = (ROOT / "src" / "mailstore.ben").read_text()
            ku_start = mailstore_src.index("pub def known_uids")
            ku_body = mailstore_src[ku_start : ku_start + 900]
            assert "c.prepare" in ku_body and "ORDER BY folder" in ku_body, (
                "mailstore.ben known_uids must stream via c.prepare + ORDER BY folder"
            )

        def test_rss_bounded_idle() -> None:
            rss_script = tmp_dir / "rss_probe.txt"
            rss_script.write_text("wait 6500\nquit\n")
            rss_out = tmp_dir / "rss_out"
            rss_out.mkdir(parents=True, exist_ok=True)
            proc = subprocess.Popen(
                [str(BIN), "--sample"],
                env=make_env(
                    tmp_dir,
                    {
                        "UIPROBE_SCRIPT": str(rss_script),
                        "UIPROBE_OUT": str(rss_out),
                    },
                ),
                stdout=subprocess.PIPE,
                stderr=subprocess.PIPE,
                text=True,
            )
            samples_kb: list[int] = []
            try:
                for _ in range(6):
                    time.sleep(1.0)
                    if proc.poll() is not None:
                        break
                    status_path = Path(f"/proc/{proc.pid}/status")
                    if status_path.exists():
                        for line in status_path.read_text().splitlines():
                            if line.startswith("VmRSS:"):
                                samples_kb.append(int(line.split()[1]))
                                break
                try:
                    proc.communicate(timeout=10)
                except subprocess.TimeoutExpired:
                    proc.terminate()
                    proc.communicate(timeout=5)
            finally:
                if proc.poll() is None:
                    proc.kill()
                    proc.wait()
            assert len(samples_kb) >= 3, f"Too few RSS samples collected: {samples_kb}"
            max_mb = max(samples_kb) / 1024.0
            delta_mb = (samples_kb[-1] - samples_kb[0]) / 1024.0
            assert max_mb < 600.0, f"RSS exceeded 600 MB during idle: {max_mb:.1f} MB ({samples_kb})"
            assert delta_mb < 100.0, f"RSS grew by {delta_mb:.1f} MB during 6s idle: {samples_kb}"

        def test_wayland_app_id() -> None:
            xdg = os.environ.get("XDG_RUNTIME_DIR", "")
            wl_disp = os.environ.get("WAYLAND_DISPLAY", "")
            assert xdg and wl_disp, "WAYLAND_DISPLAY / XDG_RUNTIME_DIR required to verify Wayland app_id"
            real_wl = Path(xdg) / wl_disp
            assert real_wl.exists(), f"Real Wayland socket missing: {real_wl}"

            sock_name = f"almanac-test-wl-{os.getpid()}"
            sock_path = Path(xdg) / sock_name
            sock_path.unlink(missing_ok=True)
            srv = socket.socket(socket.AF_UNIX, socket.SOCK_STREAM)
            srv.bind(str(sock_path))
            srv.listen(4)
            srv.settimeout(8.0)

            captured = bytearray()
            stop = threading.Event()
            expected_payload = b"\x08\x00\x00\x00almanac\x00"

            def _proxy() -> None:
                try:
                    cli, _ = srv.accept()
                except Exception:
                    return
                up = socket.socket(socket.AF_UNIX, socket.SOCK_STREAM)
                try:
                    up.connect(str(real_wl))
                    while not stop.is_set():
                        readable, _, _ = select.select([cli, up], [], [], 0.1)
                        for s in readable:
                            data, anc, _, _ = s.recvmsg(65536, socket.CMSG_SPACE(256))
                            if not data and not anc:
                                return
                            dst = up if s is cli else cli
                            if s is cli:
                                captured.extend(data)
                            dst.sendmsg([data] if data else [b""], anc)
                except Exception:
                    pass
                finally:
                    cli.close()
                    up.close()

            t = threading.Thread(target=_proxy, daemon=True)
            t.start()
            proc = None
            try:
                wl_env = make_env(
                    tmp_dir,
                    {
                        "WAYLAND_DISPLAY": sock_name,
                        "DBUS_SESSION_BUS_ADDRESS": "",
                        "BENUI_MULTI_INSTANCE": "1",
                    },
                )
                proc = subprocess.Popen(
                    [str(BIN), "--sample"],
                    env=wl_env,
                    stdout=subprocess.DEVNULL,
                    stderr=subprocess.DEVNULL,
                )
                deadline = time.monotonic() + 8.0
                while time.monotonic() < deadline:
                    if expected_payload in captured:
                        break
                    if proc.poll() is not None:
                        break
                    time.sleep(0.05)
                if proc.poll() is None:
                    proc.terminate()
                    try:
                        proc.wait(timeout=5)
                    except subprocess.TimeoutExpired:
                        proc.kill()
                        proc.wait()
            finally:
                stop.set()
                t.join(timeout=2.0)
                srv.close()
                sock_path.unlink(missing_ok=True)

            assert len(captured) > 0, "No Wayland wire traffic captured from Almanac"
            idx = captured.find(expected_payload)
            assert idx >= 8, "Wayland wire stream missing xdg_toplevel.set_app_id('almanac')"
            _obj_id, size_op = struct.unpack_from("<II", captured, idx - 8)
            opcode = size_op & 0xFFFF
            msg_size = size_op >> 16
            assert opcode == 3 and msg_size == 20, (
                f"Expected xdg_toplevel.set_app_id (opcode=3, size=20), got opcode={opcode}, size={msg_size}"
            )
            assert b"mail-" not in captured.lower(), "Wayland app_id must not be title-slugified ('mail-...')"

        def test_backed_inbox_not_stuck_loading() -> None:
            import sqlite3 as _sqlite3

            store_src = (ROOT / "src" / "store.ben").read_text()
            assert "static mut MAIL_READ_DONE: bool = true" in store_src, (
                "MAIL_READ_DONE must default to true so SQLite-backed startup does not stick loading=true forever"
            )
            assert "elif (not MAIL_READ_DONE) and (not self.db.backed)" in store_src, (
                "Store.initialize must not enter loading waiter when self.db.backed is true"
            )
            bridge_src = (ROOT / "src" / "bridge.ben").read_text()
            assert 'ui_core.notify r.h "count"' in bridge_src, (
                "RowCount setCount/insertAt/removeAt must notify 'count' so windowed ListView updates"
            )

            backed_tmp = tmp_dir / "backed_inbox"
            data_dir = backed_tmp / "data" / "almanac"
            data_dir.mkdir(parents=True, exist_ok=True)
            data_json = {
                "accounts": [{"id": "acct1", "name": "Test", "email": "me@example.com", "kind": "imap"}],
                "folders": [
                    {"id": "acct1:INBOX", "account": "acct1", "name": "Inbox", "kind": "inbox", "path": "INBOX"},
                ],
                "messages": [],
                "calendars": [],
                "events": [],
                "contacts": [],
                "groups": [],
                "sources": [],
                "next_id": 100,
                "theme": "light",
                "live": [],
                "folder_marks": {},
                "rules": [],
                "smart_mailboxes": [],
                "vips": [],
                "blocked": [],
                "muted": [],
                "signatures": [],
                "smart_groups": [],
                "outbox": [],
                "fired_alerts": [],
                "my_card": 0,
                "onboarded": True,
                "hearth_migrated": True,
                "html_version": 3,
                "is_sample": False,
                "subscriptions": [],
                "settings": {"conversations": True, "sort_by": "date", "sort_ascending": False},
                "calendar_looks": {},
            }
            (data_dir / "data.json").write_text(json.dumps(data_json))

            conn = _sqlite3.connect(str(data_dir / "mail.sqlite"))
            conn.executescript(
                """
                CREATE TABLE messages(
                    id INTEGER PRIMARY KEY, folder TEXT NOT NULL, source TEXT NOT NULL DEFAULT '',
                    uid INTEGER NOT NULL DEFAULT 0, date INTEGER NOT NULL DEFAULT 0,
                    from_name TEXT NOT NULL DEFAULT '', from_email TEXT NOT NULL DEFAULT '',
                    to_addr TEXT NOT NULL DEFAULT '', cc TEXT NOT NULL DEFAULT '',
                    subject TEXT NOT NULL DEFAULT '', body TEXT NOT NULL DEFAULT '',
                    html TEXT NOT NULL DEFAULT '', invite TEXT NOT NULL DEFAULT '',
                    read INTEGER NOT NULL DEFAULT 0, flagged INTEGER NOT NULL DEFAULT 0,
                    attachments TEXT NOT NULL DEFAULT '[]', raw_ref TEXT NOT NULL DEFAULT '',
                    remind_at INTEGER NOT NULL DEFAULT 0, message_id TEXT NOT NULL DEFAULT '',
                    partial INTEGER NOT NULL DEFAULT 0, in_reply_to TEXT NOT NULL DEFAULT '',
                    refs TEXT NOT NULL DEFAULT '', reply_to TEXT NOT NULL DEFAULT '',
                    preview TEXT NOT NULL DEFAULT '', flag_color INTEGER NOT NULL DEFAULT 0
                );
                CREATE TABLE meta(key TEXT PRIMARY KEY, value TEXT NOT NULL);
                CREATE TABLE folder_counts(folder TEXT PRIMARY KEY, total INTEGER NOT NULL DEFAULT 0,
                    unread INTEGER NOT NULL DEFAULT 0, flagged INTEGER NOT NULL DEFAULT 0);
                CREATE TABLE msg_threads(id INTEGER PRIMARY KEY, folder TEXT NOT NULL, tk TEXT NOT NULL,
                    date INTEGER NOT NULL, read INTEGER NOT NULL);
                CREATE INDEX msg_threads_by_conv ON msg_threads(folder, tk);
                CREATE TABLE convs(folder TEXT NOT NULL, tkey TEXT NOT NULL, latest INTEGER NOT NULL,
                    top_id INTEGER NOT NULL, n INTEGER NOT NULL, unread INTEGER NOT NULL,
                    PRIMARY KEY(folder, tkey)) WITHOUT ROWID;
                CREATE TABLE flag_colors(id INTEGER PRIMARY KEY, color INTEGER NOT NULL);
                INSERT INTO meta VALUES ('convs', '2'), ('counts', '2'), ('list', '1');
                INSERT INTO folder_counts VALUES ('acct1:INBOX', 3, 1, 0);
                """
            )
            for idx, (mid, subj, sender) in enumerate(
                [
                    (11, "Alpha launch notes", "Alice Smith"),
                    (12, "Beta schedule", "Bob Jones"),
                    (13, "Gamma invoice", "Carol Lee"),
                ]
            ):
                ts = 1798000000 + idx * 100
                tk = f"msg-{mid}@example.com"
                conn.execute(
                    "INSERT INTO messages (id, folder, date, from_name, from_email, to_addr, subject, body, read, message_id, preview) "
                    "VALUES (?, 'acct1:INBOX', ?, ?, 'sender@example.com', 'me@example.com', ?, 'Hello body', ?, ?, 'Hello body')",
                    (mid, ts, sender, subj, 0 if idx == 2 else 1, f"<{tk}>"),
                )
                conn.execute("INSERT INTO msg_threads VALUES (?, 'acct1:INBOX', ?, ?, ?)", (mid, tk, ts, 0 if idx == 2 else 1))
                conn.execute("INSERT INTO convs VALUES ('acct1:INBOX', ?, ?, ?, 1, ?)", (tk, ts, mid, 1 if idx == 2 else 0))
            conn.commit()
            conn.close()

            probe_dir = backed_tmp / "probe_out"
            probe_dir.mkdir(parents=True, exist_ok=True)
            probe_script = backed_tmp / "probe.txt"
            probe_script.write_text("wait 1200\npaint\ndump backed\n")
            env = make_env(
                backed_tmp,
                {
                    "ALMANAC_TEST_DATA": str(data_dir),
                    "ALMANAC_CEF_DISABLE": "1",
                    "UIPROBE_SCRIPT": str(probe_script),
                    "UIPROBE_OUT": str(probe_dir),
                },
            )
            cp = subprocess.run([str(BIN), "--real-data"], env=env, capture_output=True, text=True, timeout=25)
            assert cp.returncode == 0, f"backed inbox run failed: exit={cp.returncode} stderr={cp.stderr[-400:]}"
            dump_file = probe_dir / "backed.json"
            assert dump_file.exists(), "missing backed.json dump"
            dump = json.loads(dump_file.read_text())
            texts = [n.get("text", "") for w in dump for n in find_nodes(w.get("root", {}), type_name="Text")]
            assert not any("Loading mail" in t for t in texts), f"Inbox stuck on 'Loading mail...': {texts[:20]}"
            assert any("3 conversations" in t for t in texts), f"Expected '3 conversations' in header, got: {[t for t in texts if 'conv' in t or 'msg' in t or 'Inbox' in t]}"
            assert any("Gamma invoice" in t for t in texts), "Expected conversation row 'Gamma invoice' in middle pane"

        def test_cef_hidpi_2x_and_plain_wheel_no_zoom() -> None:
            web_cpp = (ROOT / "c" / "web_backend.cpp").read_text()
            assert "si->device_scale_factor = (float)sc;" in web_cpp, (
                "c/web_backend.cpp must set CEF device_scale_factor from display scale"
            )
            assert "almanac_web_render_scaled" in web_cpp, (
                "c/web_backend.cpp must export almanac_web_render_scaled"
            )
            bridge_src = (ROOT / "src" / "bridge.ben").read_text()
            assert "WebBackend.render_scaled html iw sc bg_argb" in bridge_src, (
                "bridge.ben must pass canvas_scale to WebBackend.render_scaled"
            )
            assert "ui.ui_draw_image_ex cid uri ix (iy - (_round_i64 sy_off)) log_w log_h" in bridge_src, (
                "bridge.ben must draw HiDPI CEF buffer using logical dimensions log_w x log_h"
            )

            hidpi_tmp = tmp_dir / "hidpi2x"
            probe_dir = hidpi_tmp / "probe_out"
            probe_dir.mkdir(parents=True, exist_ok=True)
            probe_script = hidpi_tmp / "probe.txt"
            probe_script.write_text(
                "\n".join(
                    [
                        "wait 400",
                        "paint",
                        "wait 2500",
                        "paint",
                        "wait 500",
                        "paint",
                        "shot before_wheel",
                        "wheel 850 400 120",
                        "wheel 850 400 120",
                        "wheel 850 400 120",
                        "wheel 850 400 120",
                        "wait 400",
                        "paint",
                        "shot after_wheel",
                    ]
                )
            )
            env = make_env(
                hidpi_tmp,
                {
                    "BENUI_TEST_SCALE": "2",
                    "UIPROBE_SCRIPT": str(probe_script),
                    "UIPROBE_OUT": str(probe_dir),
                },
            )
            cp = subprocess.run([str(BIN), "--sample"], env=env, capture_output=True, text=True, timeout=30)
            assert cp.returncode == 0, f"2x HiDPI CEF run failed: exit={cp.returncode} stderr={cp.stderr[-400:]}"
            before_png = probe_dir / "before_wheel.png"
            after_png = probe_dir / "after_wheel.png"
            assert before_png.exists() and after_png.exists(), "missing 2x HiDPI screenshots"
            img_before = decode_png_rgba(before_png)
            img_after = decode_png_rgba(after_png)
            # Plain wheel without Ctrl must NOT trigger WheelHandler zoom (reader header stays identical)
            hdr_diff = region_diff_ratio(img_before, img_after, 580, 60, 1240, 220, step=4)
            assert hdr_diff < 0.05, (
                f"Plain mouse wheel unexpectedly zoomed/changed reader header (diff={hdr_diff:.3f})"
            )

        r.run_test("Remote-content privacy banner CSS (no 1-char wrap)", test_remote_privacy_banner_css)
        r.run_test("Bridge pump() & accounts/keyring/known_uids regression checks", test_bridge_pump_and_accounts_fixes)
        r.run_test("Memory RSS stays bounded over 6s idle", test_rss_bounded_idle)
        r.run_test("Wayland xdg_toplevel app_id is 'almanac' (resolve_app_id)", test_wayland_app_id)
        r.run_test("SQLite-backed Inbox clears 'Loading mail...' and shows conversations", test_backed_inbox_not_stuck_loading)
        r.run_test("CEF 2x HiDPI scaling & plain wheel does not trigger zoom", test_cef_hidpi_2x_and_plain_wheel_no_zoom)

    total = len(r.passed) + len(r.failed)
    print(f"\nSUMMARY: {len(r.passed)}/{total} passed")
    if r.failed:
        for name, err in r.failed:
            print(f"  FAILED: {name} -> {err}")
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
