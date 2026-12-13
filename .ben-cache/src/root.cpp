#include "ben_common.hpp"

int64_t run_almanac() {
  BEN_TRACE_FN("run_almanac", "src/main.ben", 10);
  BEN_TRACE_LINE(11);
  auto args = ben::cli_args();
  BEN_TRACE_LINE(12);
  { auto __ben_iter = args;
  for (const auto& a : __ben_iter) {
    if ((a == ben::String("--self-test"))) {
      return controller__run_core_selftest();
    }
  } }
  BEN_TRACE_LINE(15);
  auto opts = cli__parse_and_run_cli(args);
  BEN_TRACE_LINE(16);
  if (opts.done) {
    return opts.exit_code;
  }
  BEN_TRACE_LINE(19);
  auto ctl = controller__almanac_controller_new();
  BEN_TRACE_LINE(20);
  controller__apply_cli_options(ctl, opts);
  BEN_TRACE_LINE(23);
  auto dbg_sec = env__get_env_or(ben::String("BENUI_SECTION"), ben::String(""));
  BEN_TRACE_LINE(24);
  if ((!dbg_sec.empty())) {
    if (((dbg_sec != ben::String("welcome")) && (!ctl.db.is_sample))) {
      controller__load_sample_into(ctl);
    }
    ctl.section = ben::move(dbg_sec);
  }
  BEN_TRACE_LINE(28);
  auto dbg_menu = env__get_env_or(ben::String("BENUI_MENU"), ben::String(""));
  BEN_TRACE_LINE(29);
  if ((!dbg_menu.empty())) {
    ctl.open_menu = ben::move(dbg_menu);
  }
  BEN_TRACE_LINE(31);
  auto dbg_sheet = env__get_env_or(ben::String("BENUI_SHEET"), ben::String(""));
  BEN_TRACE_LINE(32);
  if ((!dbg_sheet.empty())) {
    ctl.active_sheet = ben::move(dbg_sheet);
  }
  BEN_TRACE_LINE(36);
  auto has_disp = env__has_env(ben::String("WAYLAND_DISPLAY"));
  BEN_TRACE_LINE(37);
  auto has_shot = (env__has_env(ben::String("BENUI_SCREENSHOT")) || (!opts.screenshot_file.empty()));
  BEN_TRACE_LINE(38);
  if ((((!opts.launch_json.empty()) && (!has_disp)) && (!has_shot))) {
    ben::print(opts.launch_json);
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(42);
  int64_t win_w = static_cast<int64_t>(1120LL);
  BEN_TRACE_LINE(43);
  int64_t win_h = static_cast<int64_t>(700LL);
  BEN_TRACE_LINE(44);
  int64_t scroll_y = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(46);
  if ((!opts.screenshot_file.empty())) {
    env__set_env(ben::String("BENUI_SCREENSHOT"), opts.screenshot_file);
    auto c = ui__canvas_new(win_w, win_h);
    auto tree = ui_main_window__qml_almanac_window(ctl, win_w, win_h, scroll_y);
    ui__render_tree_hovered(c, tree, ben::String(""));
    (void)(ui__save_ppm(c, opts.screenshot_file));
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(54);
  if (ui__window_open_app(ben::String("Almanac"), ben::String("org.craft.pim.almanac"), true)) {
    auto init_w = ui__window_width();
    auto init_h = ui__window_height();
    if (((init_w >= static_cast<int64_t>(640LL)) && (init_h >= static_cast<int64_t>(480LL)))) {
      win_w = ben::move(init_w);
      win_h = ben::move(init_h);
    }
    auto canvas = ui__canvas_new(win_w, win_h);
    auto dirty = true;
    auto hovered = ben::String("");
    auto tree = ui_main_window__qml_almanac_window(ctl, win_w, win_h, scroll_y);
    while ((!ctl.should_quit)) {
      if (dirty) {
        tree = ui_main_window__qml_almanac_window(ctl, win_w, win_h, scroll_y);
        if (ctl.active_sheet.empty()) {
          scroll_y = ui__ui_scroll_value(tree);
        }
        ui__render_tree_hovered(canvas, tree, hovered);
        (void)(ui__window_present(canvas));
        dirty = false;
      }
      auto ev = ui__window_wait_event();
      if ((ev < static_cast<int64_t>(0LL))) {
        ctl.should_quit = true;
      } else {
        if ((ev == static_cast<int64_t>(1LL))) {
          auto act = ui__hit_test(tree, ui__mouse_x(), ui__mouse_y());
          if ((!act.empty())) {
            controller__ctl_dispatch(ctl, act);
            dirty = true;
          } else {
            if ((!ctl.open_menu.empty())) {
              ctl.open_menu = ben::String("");
              dirty = true;
            }
          }
        } else {
          if ((ev == static_cast<int64_t>(2LL))) {
            auto nw = ui__window_width();
            auto nh = ui__window_height();
            if (((nw >= static_cast<int64_t>(640LL)) && (nh >= static_cast<int64_t>(480LL)))) {
              win_w = nw;
              win_h = nh;
              ui__canvas_resize(canvas, win_w, win_h);
              dirty = true;
            }
          } else {
            if ((ev == static_cast<int64_t>(3LL))) {
              scroll_y += ui__ui_scroll_dy();
              if ((scroll_y < static_cast<int64_t>(0LL))) {
                scroll_y = static_cast<int64_t>(0LL);
              }
              dirty = true;
            } else {
              if ((ev == static_cast<int64_t>(4LL))) {
                if (controller__ctl_handle_key(ctl, ui__key_code(), ui__key_char())) {
                  dirty = true;
                }
              } else {
                if ((ev == static_cast<int64_t>(5LL))) {
                  auto nhov = ui__hit_test(tree, ui__mouse_x(), ui__mouse_y());
                  if ((nhov != hovered)) {
                    hovered = nhov;
                    dirty = true;
                  }
                }
              }
            }
          }
        }
      }
    }
  } else {
    ben::print((ben::String("almanac-ben: ") + ben::to_str(__ben_field_or_len(ctl.providers)) + ben::String(" account providers ready")));
  }
  BEN_TRACE_LINE(108);
  return static_cast<int64_t>(0LL);
}

