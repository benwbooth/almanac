#include "ben_common.hpp"

int64_t cli___hex_val(int64_t c) {
  BEN_TRACE_FN("cli___hex_val", "src/cli.ben", 26);
  BEN_TRACE_LINE(27);
  if (((c >= static_cast<int64_t>(48LL)) && (c <= static_cast<int64_t>(57LL)))) {
    return (c - static_cast<int64_t>(48LL));
  }
  BEN_TRACE_LINE(29);
  if (((c >= static_cast<int64_t>(65LL)) && (c <= static_cast<int64_t>(70LL)))) {
    return ((c - static_cast<int64_t>(65LL)) + static_cast<int64_t>(10LL));
  }
  BEN_TRACE_LINE(31);
  if (((c >= static_cast<int64_t>(97LL)) && (c <= static_cast<int64_t>(102LL)))) {
    return ((c - static_cast<int64_t>(97LL)) + static_cast<int64_t>(10LL));
  }
  BEN_TRACE_LINE(33);
  BEN_TRACE_LINE(33);
  return (-static_cast<int64_t>(1LL));
}

ben::String cli__pct_decode(const ben::String& s) {
  BEN_TRACE_FN("cli__pct_decode", "src/cli.ben", 36);
  BEN_TRACE_LINE(37);
  auto n = __ben_field_or_len(s);
  BEN_TRACE_LINE(38);
  auto out = ben::String("");
  BEN_TRACE_LINE(39);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(40);
  while ((i < n)) {
    auto b = ben::str_byte_at(s, i);
    if (((b == static_cast<int64_t>(37LL)) && ((i + static_cast<int64_t>(2LL)) < n))) {
      auto h0 = cli___hex_val(ben::str_byte_at(s, (i + static_cast<int64_t>(1LL))));
      auto h1 = cli___hex_val(ben::str_byte_at(s, (i + static_cast<int64_t>(2LL))));
      if (((h0 >= static_cast<int64_t>(0LL)) && (h1 >= static_cast<int64_t>(0LL)))) {
        out += ben::str_from_byte(((h0 * static_cast<int64_t>(16LL)) + h1));
        i += static_cast<int64_t>(3LL);
        continue;
      }
    }
    out += ben::str_from_byte(b);
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(51);
  return out;
}

ben::Array<ben::String> cli___split_addrs(const ben::String& s) {
  BEN_TRACE_FN("cli___split_addrs", "src/cli.ben", 53);
  BEN_TRACE_LINE(54);
  ben::Array<ben::String> out;
  BEN_TRACE_LINE(55);
  { auto __ben_iter = ben::str_split(s, ben::String(","));
  for (const auto& part : __ben_iter) {
    auto t = part.trim();
    if ((!t.empty())) {
      out.push_back(t);
    }
  } }
  BEN_TRACE_LINE(59);
  return out;
}

MailtoFields cli__compose_from_mailto(const ben::String& link) {
  BEN_TRACE_FN("cli__compose_from_mailto", "src/cli.ben", 69);
  BEN_TRACE_LINE(70);
  auto rest = link;
  BEN_TRACE_LINE(71);
  auto low = link.to_lower();
  BEN_TRACE_LINE(72);
  if (ben::str_starts_with(low, ben::String("mailto:"))) {
    rest = ben::ben_slice(link, static_cast<int64_t>(7LL), static_cast<int64_t>(link.size()));
  }
  BEN_TRACE_LINE(74);
  auto to_raw = rest;
  BEN_TRACE_LINE(75);
  auto query = ben::String("");
  BEN_TRACE_LINE(76);
  auto q_idx = ben::or_else(rest.find(ben::String("?")), (-static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(77);
  if ((q_idx >= static_cast<int64_t>(0LL))) {
    to_raw = ben::ben_slice(rest, static_cast<int64_t>(0LL), q_idx);
    query = ben::ben_slice(rest, (q_idx + static_cast<int64_t>(1LL)), static_cast<int64_t>(rest.size()));
  }
  BEN_TRACE_LINE(80);
  auto to_list = cli___split_addrs(cli__pct_decode(to_raw));
  BEN_TRACE_LINE(81);
  ben::Array<ben::String> cc_list;
  BEN_TRACE_LINE(82);
  ben::Array<ben::String> bcc_list;
  BEN_TRACE_LINE(83);
  auto subject = ben::String("");
  BEN_TRACE_LINE(84);
  auto body = ben::String("");
  BEN_TRACE_LINE(85);
  ben::Array<ben::String> files;
  BEN_TRACE_LINE(87);
  { auto __ben_iter = ben::str_split(query, ben::String("&"));
  for (const auto& kv : __ben_iter) {
    if (kv.empty()) {
      continue;
    }
    auto eq_idx = ben::or_else(kv.find(ben::String("=")), (-static_cast<int64_t>(1LL)));
    auto k = kv;
    auto v = ben::String("");
    if ((eq_idx >= static_cast<int64_t>(0LL))) {
      k = ben::ben_slice(kv, static_cast<int64_t>(0LL), eq_idx);
      v = ben::ben_slice(kv, (eq_idx + static_cast<int64_t>(1LL)), static_cast<int64_t>(kv.size()));
    }
    auto kl = cli__pct_decode(k).to_lower();
    auto vd = cli__pct_decode(v);
    if ((kl == ben::String("to"))) {
      { auto __ben_iter = cli___split_addrs(vd);
      for (const auto& a : __ben_iter) {
        to_list.push_back(a);
      } }
    } else {
      if ((kl == ben::String("cc"))) {
        { auto __ben_iter = cli___split_addrs(vd);
        for (const auto& a : __ben_iter) {
          cc_list.push_back(a);
        } }
      } else {
        if ((kl == ben::String("bcc"))) {
          { auto __ben_iter = cli___split_addrs(vd);
          for (const auto& a : __ben_iter) {
            bcc_list.push_back(a);
          } }
        } else {
          if ((kl == ben::String("subject"))) {
            subject = vd;
          } else {
            if ((kl == ben::String("body"))) {
              body = string__replace(vd, ben::make_arr_or_tup(ben::String("\r\n"), ben::String("\n")));
            } else {
              if (((kl == ben::String("attach")) || (kl == ben::String("attachment")))) {
                auto fpath = vd;
                if (ben::str_starts_with(fpath, ben::String("file://"))) {
                  fpath = cli__pct_decode(ben::ben_slice(fpath, static_cast<int64_t>(7LL), static_cast<int64_t>(fpath.size())));
                }
                if (fs__path_exists(fpath)) {
                  files.push_back(fpath);
                }
              }
            }
          }
        }
      }
    }
  } }
  BEN_TRACE_LINE(118);
  return MailtoFields{ben::str_join(to_list, ben::String(", ")), ben::str_join(cc_list, ben::String(", ")), ben::str_join(bcc_list, ben::String(", ")), ben::move(subject), ben::move(body), ben::move(files)};
}

ben::String cli__mailto_to_json(const MailtoFields& mf) {
  BEN_TRACE_FN("cli__mailto_to_json", "src/cli.ben", 127);
  BEN_TRACE_LINE(128);
  ben::Array<ben::String> att_q;
  BEN_TRACE_LINE(129);
  { auto __ben_iter = mf.attachments;
  for (const auto& f : __ben_iter) {
    att_q.push_back(json__quote(f));
  } }
  BEN_TRACE_LINE(131);
  return json__obj(ben::make_arr_or_tup(json__kv(ben::String("to"), mf.to), json__kv(ben::String("cc"), mf.cc), json__kv(ben::String("bcc"), mf.bcc), json__kv(ben::String("subject"), mf.subject), json__kv(ben::String("body"), mf.body), (ben::String("\"attachments\":") + ben::to_str(json__arr(att_q)))));
}

ben::String cli___usage() {
  BEN_TRACE_FN("cli___usage", "src/cli.ben", 140);
  BEN_TRACE_LINE(141);
  return ben::String("Almanac — Mail, Calendar and Contacts (BenLang + BenUI)\n\nUsage:\n  almanac [OPTIONS]\n    --events FROM TO [--sample]     Print events overlapping [FROM, TO) as JSON\n    --open-event ID START           Open event occurrence in Calendar\n    --new-event YYYY-MM-DD[THH:MM]  Open new event editor on date\n    --compose MAILTO                Open compose sheet from RFC 6068 mailto: URI\n    --open mail|calendar|contacts   Start in the specified section\n    --theme light|dark|system       Override theme appearance for this run\n    --sample                        Load sample mail, calendar and contacts data\n    --screenshot FILE               Render window off-screen and save PPM\n    --help, -h                      Show this help\n    --version, -V                   Show version");
}

ben::String cli___arg_after(const ben::Array<ben::String>& args, const ben::String& flag, int64_t offset) {
  BEN_TRACE_FN("cli___arg_after", "src/cli.ben", 143);
  BEN_TRACE_LINE(144);
  int64_t i = static_cast<int64_t>(1LL);
  BEN_TRACE_LINE(145);
  while ((i < __ben_field_or_len(args))) {
    if (((args[i] == flag) && ((i + offset) < __ben_field_or_len(args)))) {
      return args[(i + offset)];
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(149);
  return ben::String("");
}

bool cli___has_flag(const ben::Array<ben::String>& args, const ben::String& flag) {
  BEN_TRACE_FN("cli___has_flag", "src/cli.ben", 151);
  BEN_TRACE_LINE(152);
  int64_t i = static_cast<int64_t>(1LL);
  BEN_TRACE_LINE(153);
  while ((i < __ben_field_or_len(args))) {
    if ((args[i] == flag)) {
      return true;
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(157);
  return false;
}

CliOptions cli__parse_and_run_cli(const ben::Array<ben::String>& args) {
  BEN_TRACE_FN("cli__parse_and_run_cli", "src/cli.ben", 159);
  BEN_TRACE_LINE(160);
  auto opts = CliOptions{false, static_cast<int64_t>(0LL), ben::String(""), ben::String(""), false, ben::String(""), ben::String(""), ben::String(""), ben::String(""), ben::String(""), ben::String(""), ben::String(""), ben::String(""), {}, static_cast<int64_t>(0LL), ben::String(""), ben::String("")};
  BEN_TRACE_LINE(180);
  if ((cli___has_flag(args, ben::String("--help")) || cli___has_flag(args, ben::String("-h")))) {
    ben::print(cli___usage());
    opts.done = true;
    opts.exit_code = static_cast<int64_t>(0LL);
    return opts;
  }
  BEN_TRACE_LINE(186);
  if ((cli___has_flag(args, ben::String("--version")) || cli___has_flag(args, ben::String("-V")))) {
    ben::print(ben::String("almanac 0.1.0"));
    opts.done = true;
    opts.exit_code = static_cast<int64_t>(0LL);
    return opts;
  }
  BEN_TRACE_LINE(192);
  if (cli___has_flag(args, ben::String("--sample"))) {
    opts.use_sample = true;
  }
  BEN_TRACE_LINE(195);
  auto th = cli___arg_after(args, ben::String("--theme"), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(196);
  if ((((th == ben::String("light")) || (th == ben::String("dark"))) || (th == ben::String("system")))) {
    opts.theme_override = ben::move(th);
  }
  BEN_TRACE_LINE(199);
  auto op = cli___arg_after(args, ben::String("--open"), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(200);
  if (((((op == ben::String("mail")) || (op == ben::String("calendar"))) || (op == ben::String("contacts"))) || (op == ben::String("welcome")))) {
    opts.start_section = ben::move(op);
  }
  BEN_TRACE_LINE(203);
  auto shot = cli___arg_after(args, ben::String("--screenshot"), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(204);
  if ((!shot.empty())) {
    opts.screenshot_file = ben::move(shot);
  }
  BEN_TRACE_LINE(207);
  auto show_t = cli___arg_after(args, ben::String("--show"), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(208);
  if ((!show_t.empty())) {
    opts.show_target = ben::move(show_t);
  }
  BEN_TRACE_LINE(212);
  if (cli___has_flag(args, ben::String("--events"))) {
    auto from_s = cli___arg_after(args, ben::String("--events"), static_cast<int64_t>(1LL));
    auto to_s = cli___arg_after(args, ben::String("--events"), static_cast<int64_t>(2LL));
    auto fp = data__parse_dt(from_s);
    auto tp = data__parse_dt(to_s);
    if (((!fp.ok) || (!tp.ok))) {
      auto err_msg = ben::String("usage: almanac --events FROM TO (YYYY-MM-DD or YYYY-MM-DDTHH:MM)");
      ben::print(json__obj([&]() { auto _v0 = json__kv(ben::String("error"), err_msg); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()));
      opts.done = true;
      opts.exit_code = static_cast<int64_t>(2LL);
      return opts;
    }
    if (opts.use_sample) {
      auto db = data__sample_db();
      ben::print(data__events_to_json(db, from_s, to_s, ben::String("")));
    } else {
      auto db = data__load_saved_db();
      auto df = (ben::to_str(data__data_dir()) + ben::String("/data.json"));
      ben::print(data__events_to_json(db, from_s, to_s, df));
    }
    opts.done = true;
    opts.exit_code = static_cast<int64_t>(0LL);
    return opts;
  }
  BEN_TRACE_LINE(234);
  auto now_ms = ben::time_unix_millis();
  BEN_TRACE_LINE(237);
  if (cli___has_flag(args, ben::String("--open-event"))) {
    auto id_s = cli___arg_after(args, ben::String("--open-event"), static_cast<int64_t>(1LL));
    auto st_s = cli___arg_after(args, ben::String("--open-event"), static_cast<int64_t>(2LL));
    auto id_v = string__parse_i64(id_s, (-static_cast<int64_t>(1LL)));
    auto sp = data__parse_dt(st_s);
    if (((id_v >= static_cast<int64_t>(0LL)) && sp.ok)) {
      opts.open_event_id = id_v;
      opts.open_event_start = st_s;
      opts.launch_json = json__obj(ben::make_arr_or_tup(json__kv_int(ben::String("event"), id_v), json__kv(ben::String("start"), st_s), json__kv_int(ben::String("at"), now_ms)));
      opts.start_section = ben::String("calendar");
    }
  }
  BEN_TRACE_LINE(253);
  if (cli___has_flag(args, ben::String("--new-event"))) {
    auto day_s = cli___arg_after(args, ben::String("--new-event"), static_cast<int64_t>(1LL));
    auto dp = data__parse_dt(day_s);
    if (dp.ok) {
      opts.new_event_day = day_s;
      opts.launch_json = json__obj(ben::make_arr_or_tup(json__kv(ben::String("newEvent"), day_s), json__kv_int(ben::String("at"), now_ms)));
      opts.start_section = ben::String("calendar");
    }
  }
  BEN_TRACE_LINE(265);
  auto mailto_link = cli___arg_after(args, ben::String("--compose"), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(266);
  if (mailto_link.empty()) {
    int64_t i = static_cast<int64_t>(1LL);
    while ((i < __ben_field_or_len(args))) {
      if (ben::str_starts_with(args[i].to_lower(), ben::String("mailto:"))) {
        mailto_link = args[i];
        break;
      }
      i += static_cast<int64_t>(1LL);
    }
  }
  BEN_TRACE_LINE(273);
  if ((!mailto_link.empty())) {
    auto mf = cli__compose_from_mailto(mailto_link);
    opts.mailto_to = mf.to;
    opts.mailto_cc = mf.cc;
    opts.mailto_bcc = mf.bcc;
    opts.mailto_subject = mf.subject;
    opts.mailto_body = mf.body;
    opts.mailto_attachments = mf.attachments;
    opts.launch_json = json__obj(ben::make_arr_or_tup((ben::String("\"compose\":") + ben::to_str(cli__mailto_to_json(mf))), json__kv_int(ben::String("at"), now_ms)));
    opts.start_section = ben::String("mail");
  }
  BEN_TRACE_LINE(287);
  return opts;
}

