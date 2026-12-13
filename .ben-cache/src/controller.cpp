#include "ben_common.hpp"

ben::Array<AccountProvider> controller___build_providers() {
  BEN_TRACE_FN("controller___build_providers", "src/controller.ben", 67);
  BEN_TRACE_LINE(68);
  ben::Array<AccountProvider> p;
  BEN_TRACE_LINE(69);
  p.push_back(AccountProvider{ben::String("settings"), ben::String("AC"), ben::String("Open Settings › Accounts"), ben::String("Set up your accounts once there, for every app: they show up here by themselves"), ben::String("system"), static_cast<int64_t>(88LL), static_cast<int64_t>(86LL), static_cast<int64_t>(214LL)});
  BEN_TRACE_LINE(70);
  p.push_back(AccountProvider{ben::String("icloud"), ben::String("iC"), ben::String("iCloud"), ben::String("Mail, calendars and contacts"), ben::String("password"), static_cast<int64_t>(38LL), static_cast<int64_t>(132LL), static_cast<int64_t>(255LL)});
  BEN_TRACE_LINE(71);
  p.push_back(AccountProvider{ben::String("google"), ben::String("G"), ben::String("Google"), ben::String("Gmail, Google Calendar and Contacts — sign in on Google's own page"), ben::String("oauth"), static_cast<int64_t>(52LL), static_cast<int64_t>(128LL), static_cast<int64_t>(246LL)});
  BEN_TRACE_LINE(72);
  p.push_back(AccountProvider{ben::String("outlook"), ben::String("M"), ben::String("Outlook.com"), ben::String("Outlook, Hotmail, Live and Microsoft 365 — sign in on Outlook.com's own page"), ben::String("oauth"), static_cast<int64_t>(0LL), static_cast<int64_t>(114LL), static_cast<int64_t>(198LL)});
  BEN_TRACE_LINE(73);
  p.push_back(AccountProvider{ben::String("exchange"), ben::String("Ex"), ben::String("Microsoft Exchange"), ben::String("A work or school Exchange server"), ben::String("ews"), static_cast<int64_t>(12LL), static_cast<int64_t>(102LL), static_cast<int64_t>(180LL)});
  BEN_TRACE_LINE(74);
  p.push_back(AccountProvider{ben::String("yahoo"), ben::String("Y!"), ben::String("Yahoo"), ben::String("Yahoo Mail, calendars and contacts — sign in on Yahoo's own page"), ben::String("oauth"), static_cast<int64_t>(114LL), static_cast<int64_t>(14LL), static_cast<int64_t>(218LL)});
  BEN_TRACE_LINE(75);
  p.push_back(AccountProvider{ben::String("aol"), ben::String("Aol"), ben::String("AOL"), ben::String("AOL Mail, calendars and contacts — sign in on AOL's own page"), ben::String("oauth"), static_cast<int64_t>(36LL), static_cast<int64_t>(36LL), static_cast<int64_t>(40LL)});
  BEN_TRACE_LINE(76);
  return p;
}

AlmanacController controller__almanac_controller_new() {
  BEN_TRACE_FN("controller__almanac_controller_new", "src/controller.ben", 78);
  BEN_TRACE_LINE(79);
  auto td = data__today_date_parts();
  BEN_TRACE_LINE(80);
  return AlmanacController{controller___build_providers(), data__load_saved_db(), ben::String("welcome"), ben::String("light"), true, false, true, ben::String("local/inbox"), static_cast<int64_t>(7LL), ben::String("home"), ben::String("week"), td.year, td.month, td.day, static_cast<int64_t>(102LL), ben::String("all"), static_cast<int64_t>(201LL), ben::String(""), ben::String(""), ben::String(""), ben::String(""), static_cast<int64_t>(0LL), ben::String(""), false, false, ben::String(""), ben::String(""), ben::String(""), ben::String(""), ben::String(""), false, false, {}, static_cast<int64_t>(0LL), ben::String(""), data__fmt_date(td.year, td.month, td.day), ben::String("10:00"), ben::String(""), ben::String("work"), false, ben::String("google"), ben::String(""), ben::String(""), ben::String(""), ben::String("general")};
}

void controller__load_sample_into(AlmanacController& ctl) {
  BEN_TRACE_FN("controller__load_sample_into", "src/controller.ben", 128);
  BEN_TRACE_LINE(129);
  auto keep_app = ctl.appearance;
  BEN_TRACE_LINE(130);
  ctl.db = data__sample_db();
  BEN_TRACE_LINE(131);
  ctl.appearance = keep_app;
  BEN_TRACE_LINE(132);
  ctl.db.settings.appearance = ben::move(keep_app);
  BEN_TRACE_LINE(133);
  ctl.selected_folder = ben::String("local/inbox");
  BEN_TRACE_LINE(134);
  ctl.selected_msg_id = static_cast<int64_t>(7LL);
  BEN_TRACE_LINE(135);
  ctl.selected_event_id = static_cast<int64_t>(102LL);
  BEN_TRACE_LINE(136);
  ctl.selected_contact_id = static_cast<int64_t>(201LL);
  BEN_TRACE_LINE(137);
  if ((ctl.section == ben::String("welcome"))) {
    ctl.section = ben::String("mail");
  }
}

void controller__apply_cli_options(AlmanacController& ctl, const CliOptions& opts) {
  BEN_TRACE_FN("controller__apply_cli_options", "src/controller.ben", 140);
  BEN_TRACE_LINE(141);
  if ((!opts.theme_override.empty())) {
    if ((opts.theme_override == ben::String("system"))) {
      ctl.appearance = ben::String("dark");
    } else {
      ctl.appearance = opts.theme_override;
    }
    ctl.db.settings.appearance = ctl.appearance;
  }
  BEN_TRACE_LINE(147);
  if (opts.use_sample) {
    controller__load_sample_into(ctl);
  }
  BEN_TRACE_LINE(149);
  if ((!opts.start_section.empty())) {
    if (((!ctl.db.is_sample) && (opts.start_section != ben::String("welcome")))) {
      controller__load_sample_into(ctl);
    }
    ctl.section = opts.start_section;
  }
  BEN_TRACE_LINE(153);
  if ((((!opts.mailto_to.empty()) || (!opts.mailto_subject.empty())) || (!opts.mailto_body.empty()))) {
    if ((!ctl.db.is_sample)) {
      controller__load_sample_into(ctl);
    }
    ctl.section = ben::String("mail");
    ctl.compose_to = opts.mailto_to;
    ctl.compose_cc = opts.mailto_cc;
    ctl.compose_bcc = opts.mailto_bcc;
    ctl.compose_subject = opts.mailto_subject;
    ctl.compose_body = opts.mailto_body;
    ctl.compose_attachments = opts.mailto_attachments;
    ctl.active_sheet = ben::String("compose");
  } else {
    if ((opts.open_event_id > static_cast<int64_t>(0LL))) {
      if ((!ctl.db.is_sample)) {
        controller__load_sample_into(ctl);
      }
      ctl.section = ben::String("calendar");
      ctl.selected_event_id = opts.open_event_id;
      ctl.active_sheet = ben::String("event_details");
    } else {
      if ((!opts.new_event_day.empty())) {
        if ((!ctl.db.is_sample)) {
          controller__load_sample_into(ctl);
        }
        ctl.section = ben::String("calendar");
        ctl.edit_event_id = static_cast<int64_t>(0LL);
        ctl.edit_event_title = ben::String("");
        ctl.edit_event_date = opts.new_event_day;
        ctl.active_sheet = ben::String("event_editor");
      }
    }
  }
}

ben::Array<MailMessage> controller__visible_messages(const AlmanacController& ctl) {
  BEN_TRACE_FN("controller__visible_messages", "src/controller.ben", 179);
  BEN_TRACE_LINE(180);
  ben::Array<MailMessage> out;
  BEN_TRACE_LINE(181);
  { auto __ben_iter = ctl.db.messages;
  for (const auto& m : __ben_iter) {
    auto match_folder = false;
    if ((ctl.selected_folder == ben::String("smart:vip"))) {
      match_folder = (ben::contains_any(m.from_email, ben::String("riley@")) || ben::contains_any(m.from_email, ben::String("taylor@")));
    } else {
      if ((ctl.selected_folder == ben::String("smart:flagged"))) {
        match_folder = m.flagged;
      } else {
        if ((ctl.selected_folder == ben::String("smart:flag_red"))) {
          match_folder = (m.flagged && (m.flag_color == static_cast<int64_t>(0LL)));
        } else {
          if ((ctl.selected_folder == ben::String("smart:flag_blue"))) {
            match_folder = (m.flagged && (m.flag_color == static_cast<int64_t>(4LL)));
          } else {
            match_folder = (m.folder == ctl.selected_folder);
          }
        }
      }
    }
    if ((match_folder && query__msg_matches_query(m, ctl.search_query))) {
      out.push_back(m);
    }
  } }
  BEN_TRACE_LINE(195);
  return out;
}

ben::Option<MailMessage> controller__current_message(const AlmanacController& ctl) {
  BEN_TRACE_FN("controller__current_message", "src/controller.ben", 197);
  BEN_TRACE_LINE(198);
  auto vis = controller__visible_messages(ctl);
  BEN_TRACE_LINE(199);
  { auto __ben_iter = vis;
  for (const auto& m : __ben_iter) {
    if ((m.id == ctl.selected_msg_id)) {
      return ben::some(m);
    }
  } }
  BEN_TRACE_LINE(202);
  if ((__ben_field_or_len(vis) > static_cast<int64_t>(0LL))) {
    return ben::some(ben::get_idx<0>(vis));
  }
  BEN_TRACE_LINE(204);
  return ben::None;
}

int64_t controller__folder_count(const AlmanacController& ctl, const ben::String& folder_id) {
  BEN_TRACE_FN("controller__folder_count", "src/controller.ben", 206);
  BEN_TRACE_LINE(207);
  int64_t cnt = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(208);
  { auto __ben_iter = ctl.db.messages;
  for (const auto& m : __ben_iter) {
    if ((folder_id == ben::String("smart:flagged"))) {
      if (m.flagged) {
        cnt += static_cast<int64_t>(1LL);
      }
    } else {
      if ((folder_id == ben::String("smart:flag_red"))) {
        if ((m.flagged && (m.flag_color == static_cast<int64_t>(0LL)))) {
          cnt += static_cast<int64_t>(1LL);
        }
      } else {
        if ((folder_id == ben::String("smart:flag_blue"))) {
          if ((m.flagged && (m.flag_color == static_cast<int64_t>(4LL)))) {
            cnt += static_cast<int64_t>(1LL);
          }
        } else {
          if ((folder_id == ben::String("smart:vip"))) {
            if ((ben::contains_any(m.from_email, ben::String("riley@")) || ben::contains_any(m.from_email, ben::String("taylor@")))) {
              cnt += static_cast<int64_t>(1LL);
            }
          } else {
            if ((m.folder == folder_id)) {
              if ((ben::str_ends_with(folder_id, ben::String("/inbox")) || ben::str_ends_with(folder_id, ben::String("/junk")))) {
                if ((!m.is_read)) {
                  cnt += static_cast<int64_t>(1LL);
                }
              } else {
                cnt += static_cast<int64_t>(1LL);
              }
            }
          }
        }
      }
    }
  } }
  BEN_TRACE_LINE(227);
  return cnt;
}

ben::Array<Contact> controller__visible_contacts(const AlmanacController& ctl) {
  BEN_TRACE_FN("controller__visible_contacts", "src/controller.ben", 229);
  BEN_TRACE_LINE(230);
  ben::Array<Contact> out;
  BEN_TRACE_LINE(231);
  { auto __ben_iter = ctl.db.contacts;
  for (const auto& c : __ben_iter) {
    auto in_grp = true;
    if ((ctl.selected_group != ben::String("all"))) {
      in_grp = false;
      { auto __ben_iter = c.groups;
      for (const auto& g : __ben_iter) {
        if ((g == ctl.selected_group)) {
          in_grp = true;
        }
      } }
    }
    if ((in_grp && query__contact_matches_query(c, ctl.search_query))) {
      out.push_back(c);
    }
  } }
  BEN_TRACE_LINE(240);
  return out;
}

ben::Option<Contact> controller__current_contact(const AlmanacController& ctl) {
  BEN_TRACE_FN("controller__current_contact", "src/controller.ben", 242);
  BEN_TRACE_LINE(243);
  auto vis = controller__visible_contacts(ctl);
  BEN_TRACE_LINE(244);
  { auto __ben_iter = vis;
  for (const auto& c : __ben_iter) {
    if ((c.id == ctl.selected_contact_id)) {
      return ben::some(c);
    }
  } }
  BEN_TRACE_LINE(247);
  if ((__ben_field_or_len(vis) > static_cast<int64_t>(0LL))) {
    return ben::some(ben::get_idx<0>(vis));
  }
  BEN_TRACE_LINE(249);
  return ben::None;
}

ben::Option<CalendarEvent> controller__current_event(const AlmanacController& ctl) {
  BEN_TRACE_FN("controller__current_event", "src/controller.ben", 251);
  BEN_TRACE_LINE(252);
  { auto __ben_iter = ctl.db.events;
  for (const auto& e : __ben_iter) {
    if ((e.id == ctl.selected_event_id)) {
      return ben::some(e);
    }
  } }
  BEN_TRACE_LINE(255);
  if ((__ben_field_or_len(ctl.db.events) > static_cast<int64_t>(0LL))) {
    return ben::some(ben::get_idx<0>(ctl.db.events));
  }
  BEN_TRACE_LINE(257);
  return ben::None;
}

void controller___set_msg_folder(AlmanacController& ctl, int64_t id, const ben::String& target_folder) {
  BEN_TRACE_FN("controller___set_msg_folder", "src/controller.ben", 259);
  BEN_TRACE_LINE(260);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(261);
  while ((i < __ben_field_or_len(ctl.db.messages))) {
    if ((ctl.db.messages[i].id == id)) {
      auto m = ctl.db.messages[i];
      m.folder = target_folder;
      ctl.db.messages.set(i, m);
      break;
    }
    i += static_cast<int64_t>(1LL);
  }
}

void controller___toggle_msg_flag(AlmanacController& ctl, int64_t id) {
  BEN_TRACE_FN("controller___toggle_msg_flag", "src/controller.ben", 269);
  BEN_TRACE_LINE(270);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(271);
  while ((i < __ben_field_or_len(ctl.db.messages))) {
    if ((ctl.db.messages[i].id == id)) {
      auto m = ctl.db.messages[i];
      m.flagged = (!m.flagged);
      ctl.db.messages.set(i, m);
      break;
    }
    i += static_cast<int64_t>(1LL);
  }
}

void controller___toggle_msg_read(AlmanacController& ctl, int64_t id) {
  BEN_TRACE_FN("controller___toggle_msg_read", "src/controller.ben", 279);
  BEN_TRACE_LINE(280);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(281);
  while ((i < __ben_field_or_len(ctl.db.messages))) {
    if ((ctl.db.messages[i].id == id)) {
      auto m = ctl.db.messages[i];
      m.is_read = (!m.is_read);
      ctl.db.messages.set(i, m);
      break;
    }
    i += static_cast<int64_t>(1LL);
  }
}

void controller___mark_msg_read(AlmanacController& ctl, int64_t id) {
  BEN_TRACE_FN("controller___mark_msg_read", "src/controller.ben", 289);
  BEN_TRACE_LINE(290);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(291);
  while ((i < __ben_field_or_len(ctl.db.messages))) {
    if ((ctl.db.messages[i].id == id)) {
      auto m = ctl.db.messages[i];
      m.is_read = true;
      ctl.db.messages.set(i, m);
      break;
    }
    i += static_cast<int64_t>(1LL);
  }
}

void controller___toggle_calendar_visible(AlmanacController& ctl, const ben::String& cal_id) {
  BEN_TRACE_FN("controller___toggle_calendar_visible", "src/controller.ben", 299);
  BEN_TRACE_LINE(300);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(301);
  while ((i < __ben_field_or_len(ctl.db.calendars))) {
    if ((ctl.db.calendars[i].id == cal_id)) {
      auto c = ctl.db.calendars[i];
      c.visible = (!c.visible);
      ctl.db.calendars.set(i, c);
      break;
    }
    i += static_cast<int64_t>(1LL);
  }
}

void controller___send_compose(AlmanacController& ctl) {
  BEN_TRACE_FN("controller___send_compose", "src/controller.ben", 309);
  BEN_TRACE_LINE(310);
  if (ctl.compose_to.trim().empty()) {
    ctl.toast_msg = ben::String("Enter a recipient in To: before sending");
    ctl.toast_error = true;
    return;
  }
  BEN_TRACE_LINE(314);
  auto nid = ctl.db.next_id;
  BEN_TRACE_LINE(315);
  ctl.db.next_id += static_cast<int64_t>(1LL);
  BEN_TRACE_LINE(316);
  auto subj = ctl.compose_subject;
  BEN_TRACE_LINE(317);
  if (subj.empty()) {
    subj = ben::String("(No Subject)");
  }
  BEN_TRACE_LINE(319);
  auto body_html = ben::String("");
  BEN_TRACE_LINE(320);
  if ((ctl.compose_markdown || composer__looks_like_markdown(ctl.compose_body))) {
    body_html = composer__quotes_for_sending(composer__markdown_to_html(ctl.compose_body, (ctl.appearance == ben::String("dark"))));
  }
  BEN_TRACE_LINE(322);
  auto msg = MailMessage{ben::move(nid), ben::String("local/sent"), ben::String("Me"), ben::String("me@example.com"), ctl.compose_to, ctl.compose_cc, ben::move(subj), ctl.compose_body, ben::move(body_html), static_cast<int64_t>(9999999999LL), ben::String("Just now"), true, false, static_cast<int64_t>(0LL), ctl.compose_attachments, ben::String("")};
  BEN_TRACE_LINE(340);
  ctl.db.messages.push_back(ben::move(msg));
  BEN_TRACE_LINE(341);
  ctl.active_sheet = ben::String("");
  BEN_TRACE_LINE(342);
  ctl.compose_to = ben::String("");
  BEN_TRACE_LINE(343);
  ctl.compose_cc = ben::String("");
  BEN_TRACE_LINE(344);
  ctl.compose_bcc = ben::String("");
  BEN_TRACE_LINE(345);
  ctl.compose_subject = ben::String("");
  BEN_TRACE_LINE(346);
  ctl.compose_body = ben::String("");
  BEN_TRACE_LINE(347);
  ctl.compose_attachments = {};
  BEN_TRACE_LINE(348);
  ctl.toast_msg = ben::String("Message saved to Sent");
  BEN_TRACE_LINE(349);
  ctl.toast_error = false;
}

void controller___save_event(AlmanacController& ctl) {
  BEN_TRACE_FN("controller___save_event", "src/controller.ben", 351);
  BEN_TRACE_LINE(352);
  auto title = ctl.edit_event_title.trim();
  BEN_TRACE_LINE(353);
  if (title.empty()) {
    title = ben::String("Untitled Event");
  }
  BEN_TRACE_LINE(355);
  auto dp = data__parse_dt(ctl.edit_event_date);
  BEN_TRACE_LINE(356);
  auto d_str = ctl.edit_event_date;
  BEN_TRACE_LINE(357);
  if ((!dp.ok)) {
    d_str = data__fmt_date(ctl.cal_year, ctl.cal_month, ctl.cal_day);
  }
  BEN_TRACE_LINE(359);
  auto start_s = (ben::to_str(d_str) + ben::String("T") + ben::to_str(ctl.edit_event_time));
  BEN_TRACE_LINE(360);
  auto end_h = static_cast<int64_t>(11LL);
  BEN_TRACE_LINE(361);
  auto end_m = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(362);
  if ((__ben_field_or_len(ctl.edit_event_time) == static_cast<int64_t>(5LL))) {
    auto hh = data__parse_2digits(ctl.edit_event_time, static_cast<int64_t>(0LL));
    auto mm = data__parse_2digits(ctl.edit_event_time, static_cast<int64_t>(3LL));
    if (((hh >= static_cast<int64_t>(0LL)) && (mm >= static_cast<int64_t>(0LL)))) {
      end_h = (hh + static_cast<int64_t>(1LL));
      if ((end_h > static_cast<int64_t>(23LL))) {
        end_h = static_cast<int64_t>(23LL);
      }
      end_m = ben::move(mm);
    }
  }
  BEN_TRACE_LINE(370);
  auto end_s = (ben::to_str(d_str) + ben::String("T") + ben::to_str(data__pad2(end_h)) + ben::String(":") + ben::to_str(data__pad2(end_m)));
  BEN_TRACE_LINE(371);
  auto col_hex = ben::String("#2f7cf6");
  BEN_TRACE_LINE(372);
  { auto __ben_iter = ctl.db.calendars;
  for (const auto& c : __ben_iter) {
    if ((c.id == ctl.edit_event_cal)) {
      col_hex = c.color;
    }
  } }
  BEN_TRACE_LINE(375);
  if ((ctl.edit_event_id > static_cast<int64_t>(0LL))) {
    int64_t i = static_cast<int64_t>(0LL);
    while ((i < __ben_field_or_len(ctl.db.events))) {
      if ((ctl.db.events[i].id == ctl.edit_event_id)) {
        auto ev = ctl.db.events[i];
        ev.title = title;
        ev.start = start_s;
        ev.end_dt = end_s;
        ev.location = ctl.edit_event_loc;
        ev.calendar = ctl.edit_event_cal;
        ev.color = col_hex;
        ev.all_day = ctl.edit_event_all_day;
        ctl.db.events.set(i, ev);
        break;
      }
      i += static_cast<int64_t>(1LL);
    }
  } else {
    auto nid = ctl.db.next_id;
    ctl.db.next_id += static_cast<int64_t>(1LL);
    auto ev = CalendarEvent{nid, ctl.edit_event_cal, title, ben::move(start_s), ben::move(end_s), ctl.edit_event_all_day, ctl.edit_event_loc, ben::String(""), ben::String(""), ben::String(""), ben::move(col_hex), false};
    ctl.db.events.push_back(ben::move(ev));
    ctl.selected_event_id = ben::move(nid);
  }
  BEN_TRACE_LINE(409);
  ctl.active_sheet = ben::String("");
  BEN_TRACE_LINE(410);
  ctl.toast_msg = (ben::String("Saved event \"") + ben::to_str(title) + ben::String("\""));
  BEN_TRACE_LINE(411);
  ctl.toast_error = false;
}

void controller___shift_cal_period(AlmanacController& ctl, int64_t delta) {
  BEN_TRACE_FN("controller___shift_cal_period", "src/controller.ben", 413);
  BEN_TRACE_LINE(414);
  if ((ctl.cal_mode == ben::String("year"))) {
    ctl.cal_year += delta;
    return;
  }
  BEN_TRACE_LINE(417);
  if ((ctl.cal_mode == ben::String("month"))) {
    auto m = (ctl.cal_month + delta);
    auto y = ctl.cal_year;
    while ((m < static_cast<int64_t>(1LL))) {
      m += static_cast<int64_t>(12LL);
      y -= static_cast<int64_t>(1LL);
    }
    while ((m > static_cast<int64_t>(12LL))) {
      m -= static_cast<int64_t>(12LL);
      y += static_cast<int64_t>(1LL);
    }
    ctl.cal_year = y;
    ctl.cal_month = m;
    auto dim = data__days_in_month(y, m);
    if ((ctl.cal_day > dim)) {
      ctl.cal_day = ben::move(dim);
    }
    return;
  }
  BEN_TRACE_LINE(432);
  auto step_days = delta;
  BEN_TRACE_LINE(433);
  if ((ctl.cal_mode == ben::String("week"))) {
    step_days = (delta * static_cast<int64_t>(7LL));
  }
  BEN_TRACE_LINE(435);
  auto cur = data__days_from_civil(ctl.cal_year, ctl.cal_month, ctl.cal_day);
  BEN_TRACE_LINE(436);
  auto ndp = data__civil_from_days((cur + step_days));
  BEN_TRACE_LINE(437);
  ctl.cal_year = ndp.year;
  BEN_TRACE_LINE(438);
  ctl.cal_month = ndp.month;
  BEN_TRACE_LINE(439);
  ctl.cal_day = ndp.day;
}

void controller___open_reply(AlmanacController& ctl, bool reply_all, bool forward) {
  BEN_TRACE_FN("controller___open_reply", "src/controller.ben", 441);
  BEN_TRACE_LINE(442);
  auto mo = controller__current_message(ctl);
  BEN_TRACE_LINE(443);
  if (mo.is_none()) {
    return;
  }
  BEN_TRACE_LINE(445);
  auto m = mo.unwrap();
  BEN_TRACE_LINE(446);
  if (forward) {
    ctl.compose_to = ben::String("");
    ctl.compose_cc = ben::String("");
    ctl.compose_subject = (ben::String("Fwd: ") + ben::to_str(m.subject));
    ctl.compose_body = (ben::String("\n\n---------- Forwarded message ---------\nFrom: ") + ben::to_str(m.from_name) + ben::String(" <") + ben::to_str(m.from_email) + ben::String(">\nSubject: ") + ben::to_str(m.subject) + ben::String("\n\n") + ben::to_str(m.body));
  } else {
    ctl.compose_to = m.from_email;
    ctl.compose_cc = ben::String("");
    if (reply_all) {
      ctl.compose_cc = m.cc;
    }
    if (ben::str_starts_with(m.subject, ben::String("Re:"))) {
      ctl.compose_subject = m.subject;
    } else {
      ctl.compose_subject = (ben::String("Re: ") + ben::to_str(m.subject));
    }
    ctl.compose_body = (ben::String("\n\nOn ") + ben::to_str(m.date_label) + ben::String(", ") + ben::to_str(m.from_name) + ben::String(" wrote:\n> ") + ben::to_str(m.body));
  }
  BEN_TRACE_LINE(461);
  ctl.active_sheet = ben::String("compose");
  BEN_TRACE_LINE(462);
  ctl.focused_field = ben::String("compose_to");
}

void controller__ctl_dispatch(AlmanacController& ctl, const ben::String& act) {
  BEN_TRACE_FN("controller__ctl_dispatch", "src/controller.ben", 464);
  BEN_TRACE_LINE(465);
  if ((act == ben::String("window:close"))) {
    ctl.should_quit = true;
  } else {
    if ((act == ben::String("window:minimize"))) {
      ui__window_minimize();
    } else {
      if ((act == ben::String("window:maximize"))) {
        ui__window_toggle_maximize();
      } else {
        if ((act == ben::String("window:drag"))) {
          ui__window_start_move();
        } else {
          if ((act == ben::String("menu:toggle_app"))) {
            if ((ctl.open_menu == ben::String("app"))) {
              ctl.open_menu = ben::String("");
            } else {
              ctl.open_menu = ben::String("app");
            }
          } else {
            if (((act == ben::String("menu:close")) || (act == ben::String("popup:close")))) {
              ctl.open_menu = ben::String("");
            } else {
              if ((act == ben::String("toast:dismiss"))) {
                ctl.toast_msg = ben::String("");
                ctl.toast_error = false;
              } else {
                if ((act == ben::String("sidebar:toggle"))) {
                  ctl.sidebar_shown = (!ctl.sidebar_shown);
                  ctl.open_menu = ben::String("");
                } else {
                  if ((act == ben::String("theme:toggle"))) {
                    if ((ctl.appearance == ben::String("dark"))) {
                      ctl.appearance = ben::String("light");
                    } else {
                      ctl.appearance = ben::String("dark");
                    }
                    ctl.db.settings.appearance = ctl.appearance;
                    data__save_settings_json(ctl.db.settings);
                    ctl.open_menu = ben::String("");
                  } else {
                    if ((act == ben::String("theme:light"))) {
                      ctl.appearance = ben::String("light");
                      ctl.db.settings.appearance = ben::String("light");
                      data__save_settings_json(ctl.db.settings);
                      ctl.open_menu = ben::String("");
                    } else {
                      if ((act == ben::String("theme:dark"))) {
                        ctl.appearance = ben::String("dark");
                        ctl.db.settings.appearance = ben::String("dark");
                        data__save_settings_json(ctl.db.settings);
                        ctl.open_menu = ben::String("");
                      } else {
                        if ((act == ben::String("layout:toggle"))) {
                          ctl.classic_layout = (!ctl.classic_layout);
                          ctl.open_menu = ben::String("");
                        } else {
                          if ((act == ben::String("conv:toggle"))) {
                            ctl.conversations = (!ctl.conversations);
                            ctl.open_menu = ben::String("");
                          } else {
                            if ((act == ben::String("welcome:sample"))) {
                              controller__load_sample_into(ctl);
                              ctl.section = ben::String("mail");
                              ctl.toast_msg = ben::String("Loaded sample Mail, Calendar and Contacts");
                              ctl.toast_error = false;
                            } else {
                              if ((act == ben::String("welcome:skip"))) {
                                if (((!ctl.db.is_sample) && ctl.db.folders.empty())) {
                                  controller__load_sample_into(ctl);
                                }
                                ctl.section = ben::String("mail");
                              } else {
                                if (ben::str_starts_with(act, ben::String("nav:"))) {
                                  auto sec = ben::ben_slice(act, static_cast<int64_t>(4LL), static_cast<int64_t>(act.size()));
                                  if ((((sec != ben::String("welcome")) && (!ctl.db.is_sample)) && ctl.db.folders.empty())) {
                                    controller__load_sample_into(ctl);
                                  }
                                  ctl.section = ben::move(sec);
                                  ctl.open_menu = ben::String("");
                                  ctl.active_sheet = ben::String("");
                                } else {
                                  if (ben::str_starts_with(act, ben::String("folder:"))) {
                                    ctl.selected_folder = ben::ben_slice(act, static_cast<int64_t>(7LL), static_cast<int64_t>(act.size()));
                                    auto vis = controller__visible_messages(ctl);
                                    if ((__ben_field_or_len(vis) > static_cast<int64_t>(0LL))) {
                                      ctl.selected_msg_id = ben::get_idx<0>(vis).id;
                                    }
                                  } else {
                                    if (ben::str_starts_with(act, ben::String("msg:select:"))) {
                                      auto id = string__parse_i64(ben::ben_slice(act, static_cast<int64_t>(11LL), static_cast<int64_t>(act.size())), static_cast<int64_t>(0LL));
                                      if ((id > static_cast<int64_t>(0LL))) {
                                        ctl.selected_msg_id = id;
                                        controller___mark_msg_read(ctl, id);
                                      }
                                    } else {
                                      if (ben::str_starts_with(act, ben::String("msg:open_win:"))) {
                                        auto id = string__parse_i64(ben::ben_slice(act, static_cast<int64_t>(13LL), static_cast<int64_t>(act.size())), static_cast<int64_t>(0LL));
                                        if ((id > static_cast<int64_t>(0LL))) {
                                          ctl.detached_msg_id = ben::move(id);
                                          ctl.active_sheet = ben::String("message_window");
                                        }
                                      } else {
                                        if ((act == ben::String("msg:reply"))) {
                                          controller___open_reply(ctl, false, false);
                                        } else {
                                          if ((act == ben::String("msg:reply_all"))) {
                                            controller___open_reply(ctl, true, false);
                                          } else {
                                            if ((act == ben::String("msg:forward"))) {
                                              controller___open_reply(ctl, false, true);
                                            } else {
                                              if ((act == ben::String("msg:archive"))) {
                                                controller___set_msg_folder(ctl, ctl.selected_msg_id, ben::String("local/archive"));
                                                ctl.toast_msg = ben::String("Archived conversation");
                                              } else {
                                                if ((act == ben::String("msg:trash"))) {
                                                  controller___set_msg_folder(ctl, ctl.selected_msg_id, ben::String("local/trash"));
                                                  ctl.toast_msg = ben::String("Moved to Trash");
                                                } else {
                                                  if ((act == ben::String("msg:junk"))) {
                                                    controller___set_msg_folder(ctl, ctl.selected_msg_id, ben::String("local/junk"));
                                                    ctl.toast_msg = ben::String("Moved to Junk");
                                                  } else {
                                                    if ((act == ben::String("msg:flag"))) {
                                                      controller___toggle_msg_flag(ctl, ctl.selected_msg_id);
                                                    } else {
                                                      if ((act == ben::String("msg:unread"))) {
                                                        controller___toggle_msg_read(ctl, ctl.selected_msg_id);
                                                      } else {
                                                        if ((act == ben::String("mail:refresh"))) {
                                                          ctl.toast_msg = ben::String("All accounts up to date");
                                                          ctl.toast_error = false;
                                                        } else {
                                                          if ((act == ben::String("compose:open"))) {
                                                            ctl.compose_to = ben::String("");
                                                            ctl.compose_cc = ben::String("");
                                                            ctl.compose_bcc = ben::String("");
                                                            ctl.compose_subject = ben::String("");
                                                            ctl.compose_body = ben::String("");
                                                            ctl.active_sheet = ben::String("compose");
                                                            ctl.focused_field = ben::String("compose_to");
                                                            ctl.open_menu = ben::String("");
                                                          } else {
                                                            if ((act == ben::String("compose:send"))) {
                                                              controller___send_compose(ctl);
                                                            } else {
                                                              if ((act == ben::String("compose:save_draft"))) {
                                                                ctl.active_sheet = ben::String("");
                                                                ctl.toast_msg = ben::String("Draft saved");
                                                              } else {
                                                                if ((act == ben::String("compose:toggle_md"))) {
                                                                  ctl.compose_markdown = (!ctl.compose_markdown);
                                                                } else {
                                                                  if ((act == ben::String("compose:toggle_cc"))) {
                                                                    ctl.compose_show_cc = (!ctl.compose_show_cc);
                                                                  } else {
                                                                    if (ben::str_starts_with(act, ben::String("cal:mode:"))) {
                                                                      ctl.cal_mode = ben::ben_slice(act, static_cast<int64_t>(9LL), static_cast<int64_t>(act.size()));
                                                                    } else {
                                                                      if (ben::str_starts_with(act, ben::String("cal:toggle:"))) {
                                                                        controller___toggle_calendar_visible(ctl, ben::ben_slice(act, static_cast<int64_t>(11LL), static_cast<int64_t>(act.size())));
                                                                      } else {
                                                                        if ((act == ben::String("cal:prev"))) {
                                                                          controller___shift_cal_period(ctl, (-static_cast<int64_t>(1LL)));
                                                                        } else {
                                                                          if ((act == ben::String("cal:next"))) {
                                                                            controller___shift_cal_period(ctl, static_cast<int64_t>(1LL));
                                                                          } else {
                                                                            if ((act == ben::String("cal:today"))) {
                                                                              auto td = data__today_date_parts();
                                                                              ctl.cal_year = td.year;
                                                                              ctl.cal_month = td.month;
                                                                              ctl.cal_day = td.day;
                                                                            } else {
                                                                              if (ben::str_starts_with(act, ben::String("cal:pick_day:"))) {
                                                                                auto d_str = ben::ben_slice(act, static_cast<int64_t>(13LL), static_cast<int64_t>(act.size()));
                                                                                auto dp = data__parse_dt(d_str);
                                                                                if (dp.ok) {
                                                                                  ctl.cal_year = dp.year;
                                                                                  ctl.cal_month = dp.month;
                                                                                  ctl.cal_day = dp.day;
                                                                                }
                                                                              } else {
                                                                                if (ben::str_starts_with(act, ben::String("event:select:"))) {
                                                                                  auto id = string__parse_i64(ben::ben_slice(act, static_cast<int64_t>(13LL), static_cast<int64_t>(act.size())), static_cast<int64_t>(0LL));
                                                                                  if ((id > static_cast<int64_t>(0LL))) {
                                                                                    ctl.selected_event_id = ben::move(id);
                                                                                    ctl.active_sheet = ben::String("event_details");
                                                                                  }
                                                                                } else {
                                                                                  if ((act == ben::String("event:new"))) {
                                                                                    ctl.edit_event_id = static_cast<int64_t>(0LL);
                                                                                    ctl.edit_event_title = ben::String("");
                                                                                    ctl.edit_event_date = data__fmt_date(ctl.cal_year, ctl.cal_month, ctl.cal_day);
                                                                                    ctl.edit_event_time = ben::String("10:00");
                                                                                    ctl.edit_event_loc = ben::String("");
                                                                                    ctl.edit_event_cal = ben::String("work");
                                                                                    ctl.active_sheet = ben::String("event_editor");
                                                                                    ctl.focused_field = ben::String("event_title");
                                                                                  } else {
                                                                                    if ((act == ben::String("event:edit_selected"))) {
                                                                                      auto eo = controller__current_event(ctl);
                                                                                      if (eo.is_some()) {
                                                                                        auto ev = eo.unwrap();
                                                                                        ctl.edit_event_id = ev.id;
                                                                                        ctl.edit_event_title = ev.title;
                                                                                        if ((__ben_field_or_len(ev.start) >= static_cast<int64_t>(10LL))) {
                                                                                          ctl.edit_event_date = ben::ben_slice(ev.start, static_cast<int64_t>(0LL), static_cast<int64_t>(10LL));
                                                                                        }
                                                                                        if ((__ben_field_or_len(ev.start) >= static_cast<int64_t>(16LL))) {
                                                                                          ctl.edit_event_time = ben::ben_slice(ev.start, static_cast<int64_t>(11LL), static_cast<int64_t>(16LL));
                                                                                        }
                                                                                        ctl.edit_event_loc = ev.location;
                                                                                        ctl.edit_event_cal = ev.calendar;
                                                                                        ctl.edit_event_all_day = ev.all_day;
                                                                                        ctl.active_sheet = ben::String("event_editor");
                                                                                        ctl.focused_field = ben::String("event_title");
                                                                                      }
                                                                                    } else {
                                                                                      if ((act == ben::String("event:save"))) {
                                                                                        controller___save_event(ctl);
                                                                                      } else {
                                                                                        if ((act == ben::String("event:all_day_toggle"))) {
                                                                                          ctl.edit_event_all_day = (!ctl.edit_event_all_day);
                                                                                        } else {
                                                                                          if (ben::str_starts_with(act, ben::String("group:select:"))) {
                                                                                            ctl.selected_group = ben::ben_slice(act, static_cast<int64_t>(13LL), static_cast<int64_t>(act.size()));
                                                                                            auto vis = controller__visible_contacts(ctl);
                                                                                            if ((__ben_field_or_len(vis) > static_cast<int64_t>(0LL))) {
                                                                                              ctl.selected_contact_id = ben::get_idx<0>(vis).id;
                                                                                            }
                                                                                          } else {
                                                                                            if (ben::str_starts_with(act, ben::String("contact:select:"))) {
                                                                                              auto id = string__parse_i64(ben::ben_slice(act, static_cast<int64_t>(15LL), static_cast<int64_t>(act.size())), static_cast<int64_t>(0LL));
                                                                                              if ((id > static_cast<int64_t>(0LL))) {
                                                                                                ctl.selected_contact_id = ben::move(id);
                                                                                              }
                                                                                            } else {
                                                                                              if ((act == ben::String("contact:mail"))) {
                                                                                                auto co = controller__current_contact(ctl);
                                                                                                if (co.is_some()) {
                                                                                                  auto c = co.unwrap();
                                                                                                  ctl.compose_to = c.email;
                                                                                                  ctl.compose_subject = ben::String("");
                                                                                                  ctl.compose_body = ben::String("");
                                                                                                  ctl.active_sheet = ben::String("compose");
                                                                                                  ctl.focused_field = ben::String("compose_subject");
                                                                                                }
                                                                                              } else {
                                                                                                if ((act == ben::String("contact:new"))) {
                                                                                                  auto nid = ctl.db.next_id;
                                                                                                  ctl.db.next_id += static_cast<int64_t>(1LL);
                                                                                                  ben::Array<ben::String> empty_grps;
                                                                                                  auto nc = Contact{nid, ben::String("New"), ben::String("Contact"), ben::String(""), ben::String("new@example.com"), ben::String("+1 555 0199"), ben::String(""), ben::String(""), ben::String(""), ben::move(empty_grps), static_cast<int64_t>(52LL), static_cast<int64_t>(128LL), static_cast<int64_t>(246LL)};
                                                                                                  ctl.db.contacts.push_back(ben::move(nc));
                                                                                                  ctl.selected_contact_id = ben::move(nid);
                                                                                                  ctl.toast_msg = ben::String("Added New Contact");
                                                                                                } else {
                                                                                                  if (ben::str_starts_with(act, ben::String("add:"))) {
                                                                                                    auto prov = ben::ben_slice(act, static_cast<int64_t>(4LL), static_cast<int64_t>(act.size()));
                                                                                                    ctl.signin_provider = prov;
                                                                                                    if ((prov == ben::String("google"))) {
                                                                                                      ctl.active_sheet = ben::String("google_wizard");
                                                                                                    } else {
                                                                                                      ctl.active_sheet = ben::String("signin");
                                                                                                    }
                                                                                                    ctl.open_menu = ben::String("");
                                                                                                  } else {
                                                                                                    if (ben::str_starts_with(act, ben::String("sheet:open:"))) {
                                                                                                      ctl.active_sheet = ben::ben_slice(act, static_cast<int64_t>(11LL), static_cast<int64_t>(act.size()));
                                                                                                      ctl.open_menu = ben::String("");
                                                                                                    } else {
                                                                                                      if ((act == ben::String("signin:discover"))) {
                                                                                                        auto em = ctl.signin_email.trim();
                                                                                                        if (em.empty()) {
                                                                                                          ctl.active_sheet = ben::String("");
                                                                                                          ctl.focused_field = ben::String("");
                                                                                                        } else {
                                                                                                          auto cfg = protocols__discover_for_email(em);
                                                                                                          if (cfg.ok) {
                                                                                                            ctl.toast_msg = (ben::String("Discovered ") + ben::to_str(cfg.imap_host) + ben::String(":") + ben::to_str(cfg.imap_port) + ben::String(" + ") + ben::to_str(cfg.smtp_host) + ben::String(":") + ben::to_str(cfg.smtp_port));
                                                                                                            ctl.toast_error = false;
                                                                                                            ctl.active_sheet = ben::String("");
                                                                                                            ctl.focused_field = ben::String("");
                                                                                                          } else {
                                                                                                            ctl.toast_msg = (ben::String("Could not auto-discover servers for ") + ben::to_str(em));
                                                                                                            ctl.toast_error = true;
                                                                                                          }
                                                                                                        }
                                                                                                      } else {
                                                                                                        if ((act == ben::String("rules:apply"))) {
                                                                                                          auto cnt = desktop__apply_mail_rules(ctl.db, desktop__default_mail_rules());
                                                                                                          ctl.toast_msg = (ben::String("Applied mail rules (") + ben::to_str(cnt) + ben::String(" messages updated)"));
                                                                                                          ctl.toast_error = false;
                                                                                                        } else {
                                                                                                          if ((act == ben::String("sheet:close"))) {
                                                                                                            ctl.active_sheet = ben::String("");
                                                                                                            ctl.focused_field = ben::String("");
                                                                                                          } else {
                                                                                                            if (ben::str_starts_with(act, ben::String("settings:tab:"))) {
                                                                                                              ctl.settings_tab = ben::ben_slice(act, static_cast<int64_t>(13LL), static_cast<int64_t>(act.size()));
                                                                                                            } else {
                                                                                                              if ((act == ben::String("setting:compact"))) {
                                                                                                                ctl.db.settings.compact_list = (!ctl.db.settings.compact_list);
                                                                                                              } else {
                                                                                                                if ((act == ben::String("setting:remote"))) {
                                                                                                                  ctl.db.settings.load_remote = (!ctl.db.settings.load_remote);
                                                                                                                } else {
                                                                                                                  if ((act == ben::String("setting:smart"))) {
                                                                                                                    ctl.db.settings.smart_folders = (!ctl.db.settings.smart_folders);
                                                                                                                  } else {
                                                                                                                    if (ben::str_starts_with(act, ben::String("focus:"))) {
                                                                                                                      ctl.focused_field = ben::ben_slice(act, static_cast<int64_t>(6LL), static_cast<int64_t>(act.size()));
                                                                                                                    }
                                                                                                                  }
                                                                                                                }
                                                                                                              }
                                                                                                            }
                                                                                                          }
                                                                                                        }
                                                                                                      }
                                                                                                    }
                                                                                                  }
                                                                                                }
                                                                                              }
                                                                                            }
                                                                                          }
                                                                                        }
                                                                                      }
                                                                                    }
                                                                                  }
                                                                                }
                                                                              }
                                                                            }
                                                                          }
                                                                        }
                                                                      }
                                                                    }
                                                                  }
                                                                }
                                                              }
                                                            }
                                                          }
                                                        }
                                                      }
                                                    }
                                                  }
                                                }
                                              }
                                            }
                                          }
                                        }
                                      }
                                    }
                                  }
                                }
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  }
}

bool controller__ctl_handle_key(AlmanacController& ctl, int64_t kc, const ben::String& ch) {
  BEN_TRACE_FN("controller__ctl_handle_key", "src/controller.ben", 716);
  BEN_TRACE_LINE(717);
  if ((kc == static_cast<int64_t>(1LL))) {
    if ((!ctl.open_menu.empty())) {
      ctl.open_menu = ben::String("");
      return true;
    }
    if ((!ctl.active_sheet.empty())) {
      ctl.active_sheet = ben::String("");
      ctl.focused_field = ben::String("");
      return true;
    }
    if ((!ctl.focused_field.empty())) {
      ctl.focused_field = ben::String("");
      return true;
    }
    return false;
  }
  BEN_TRACE_LINE(729);
  if (ctl.focused_field.empty()) {
    return false;
  }
  BEN_TRACE_LINE(731);
  if ((ctl.focused_field == ben::String("search"))) {
    ctl.search_query = ui__key_edit(ctl.search_query, kc, ch);
    return true;
  }
  BEN_TRACE_LINE(734);
  if ((ctl.focused_field == ben::String("compose_to"))) {
    ctl.compose_to = ui__key_edit(ctl.compose_to, kc, ch);
    return true;
  }
  BEN_TRACE_LINE(737);
  if ((ctl.focused_field == ben::String("compose_cc"))) {
    ctl.compose_cc = ui__key_edit(ctl.compose_cc, kc, ch);
    return true;
  }
  BEN_TRACE_LINE(740);
  if ((ctl.focused_field == ben::String("compose_subject"))) {
    ctl.compose_subject = ui__key_edit(ctl.compose_subject, kc, ch);
    return true;
  }
  BEN_TRACE_LINE(743);
  if ((ctl.focused_field == ben::String("compose_body"))) {
    ctl.compose_body = ui__key_edit(ctl.compose_body, kc, ch);
    return true;
  }
  BEN_TRACE_LINE(746);
  if ((ctl.focused_field == ben::String("event_title"))) {
    ctl.edit_event_title = ui__key_edit(ctl.edit_event_title, kc, ch);
    return true;
  }
  BEN_TRACE_LINE(749);
  if ((ctl.focused_field == ben::String("event_date"))) {
    ctl.edit_event_date = ui__key_edit(ctl.edit_event_date, kc, ch);
    return true;
  }
  BEN_TRACE_LINE(752);
  if ((ctl.focused_field == ben::String("event_time"))) {
    ctl.edit_event_time = ui__key_edit(ctl.edit_event_time, kc, ch);
    return true;
  }
  BEN_TRACE_LINE(755);
  if ((ctl.focused_field == ben::String("event_loc"))) {
    ctl.edit_event_loc = ui__key_edit(ctl.edit_event_loc, kc, ch);
    return true;
  }
  BEN_TRACE_LINE(758);
  if ((ctl.focused_field == ben::String("signin_email"))) {
    ctl.signin_email = ui__key_edit(ctl.signin_email, kc, ch);
    return true;
  }
  BEN_TRACE_LINE(761);
  return false;
}

int64_t controller__run_core_selftest() {
  BEN_TRACE_FN("controller__run_core_selftest", "src/controller.ben", 763);
  BEN_TRACE_LINE(764);
  auto ok_all = true;
  BEN_TRACE_LINE(767);
  auto xml = ben::String("<clientConfig version=\"1.1\"><emailProvider id=\"example.org\"><incomingServer type=\"imap\"><hostname>imap.example.org</hostname><port>993</port><socketType>SSL</socketType><username>%EMAILLOCALPART%</username></incomingServer><outgoingServer type=\"smtp\"><hostname>smtp.example.org</hostname><port>587</port><socketType>STARTTLS</socketType><username>%EMAILADDRESS%</username></outgoingServer></emailProvider></clientConfig>");
  BEN_TRACE_LINE(768);
  auto ac = protocols__parse_autoconfig_xml(xml, ben::String("alice@example.org"));
  BEN_TRACE_LINE(769);
  auto mx = protocols__provider_for_mx(ben::String("aspmx.l.google.com"));
  BEN_TRACE_LINE(770);
  auto gm = protocols__discover_for_email(ben::String("bob@gmail.com"));
  BEN_TRACE_LINE(771);
  auto sasl = protocols__xoauth2_sasl(ben::String("bob@gmail.com"), ben::String("tok123"));
  BEN_TRACE_LINE(772);
  auto iq = protocols__imap_quote(ben::String("a\"b"));
  BEN_TRACE_LINE(773);
  auto puid = protocols__pop_uid_of(ben::String("UIDL-99"));
  BEN_TRACE_LINE(774);
  auto ews_u = protocols__ews_url_in(ben::String("<Autodiscover><Response><Account><Protocol><EwsUrl>https://mail.corp/EWS/Exchange.asmx</EwsUrl></Protocol></Account></Response></Autodiscover>"));
  BEN_TRACE_LINE(775);
  if ((((((((((((ac.ok && (ac.imap_host == ben::String("imap.example.org"))) && (ac.smtp_port == static_cast<int64_t>(587LL))) && (ac.username == ben::String("alice"))) && (mx == ben::String("gmail.com"))) && (gm.imap_host == ben::String("imap.gmail.com"))) && (!sasl.empty())) && (iq == ben::String("\"a\\\"b\""))) && (puid != static_cast<int64_t>(0LL))) && (ews_u == ben::String("https://mail.corp/EWS/Exchange.asmx"))) && protocols__cloud_mail_drop_needed(static_cast<int64_t>(25000000LL))) && (!protocols__cloud_mail_drop_needed(static_cast<int64_t>(1024LL))))) {
    ben::print(ben::String("CORE_PASS protocols"));
  } else {
    ben::print(ben::String("CORE_FAIL protocols"));
    ok_all = false;
  }
  BEN_TRACE_LINE(782);
  auto sm = security__smime_inspect([&]() { auto _v0 = ben::String("smime.p7s"); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }(), ben::String("multipart/signed"));
  BEN_TRACE_LINE(783);
  auto pg = security__pgp_inspect(ben::String("-----BEGIN PGP MESSAGE-----\nxyz"), {});
  BEN_TRACE_LINE(784);
  auto otp = security__extract_signin_code(ben::String("Your verification code"), ben::String("Enter 482910 to sign in."));
  BEN_TRACE_LINE(785);
  auto bm = security__bayes_new();
  BEN_TRACE_LINE(786);
  auto spam_msg = MailMessage{static_cast<int64_t>(1LL), ben::String("local/junk"), ben::String("Prize"), ben::String("promo@spam.test"), ben::String("me@x.org"), ben::String(""), ben::String("Claim your prize won"), ben::String("Click lottery winner prize free cash"), ben::String(""), static_cast<int64_t>(1LL), ben::String(""), false, false, static_cast<int64_t>(0LL), {}, ben::String("")};
  BEN_TRACE_LINE(787);
  auto ham_msg = MailMessage{static_cast<int64_t>(2LL), ben::String("local/inbox"), ben::String("Riley"), ben::String("riley@northwind.org"), ben::String("me@x.org"), ben::String(""), ben::String("Design review notes"), ben::String("Updated roadmap slides for tomorrow meeting"), ben::String(""), static_cast<int64_t>(2LL), ben::String(""), true, false, static_cast<int64_t>(0LL), {}, ben::String("")};
  BEN_TRACE_LINE(788);
  security__bayes_learn(bm, spam_msg, true);
  BEN_TRACE_LINE(789);
  security__bayes_learn(bm, ham_msg, false);
  BEN_TRACE_LINE(790);
  auto sc_spam = security__bayes_score_percent(bm, spam_msg);
  BEN_TRACE_LINE(791);
  auto sc_ham = security__bayes_score_percent(bm, ham_msg);
  BEN_TRACE_LINE(792);
  auto unsub = security__parse_list_unsubscribe(ben::String("List-Id: Weekly <news.example.org>\nList-Unsubscribe: <https://example.org/unsub>, <mailto:u@example.org>\nList-Unsubscribe-Post: List-Unsubscribe=One-Click\n\n"), ben::String("a@b.org"));
  BEN_TRACE_LINE(793);
  if ((((((sm.looks_signed && pg.looks_encrypted) && (otp == ben::String("482910"))) && (sc_spam > sc_ham)) && unsub.can_unsubscribe) && (unsub.one_click_url == ben::String("https://example.org/unsub")))) {
    ben::print(ben::String("CORE_PASS security"));
  } else {
    ben::print(ben::String("CORE_FAIL security"));
    ok_all = false;
  }
  BEN_TRACE_LINE(800);
  auto lang_py = composer__code_language_name(ben::String("py"));
  BEN_TRACE_LINE(801);
  auto lang_ts = composer__code_language_name(ben::String("ts"));
  BEN_TRACE_LINE(802);
  auto md_html = composer__markdown_to_html(ben::String("# Title\n\n```rust\nfn main() {}\n```"), false);
  BEN_TRACE_LINE(803);
  auto q_in = composer__change_quote_level(ben::String("hello"), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(804);
  auto q_out = composer__change_quote_level(q_in, (-static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(805);
  auto chk = composer__spell_checker_new();
  BEN_TRACE_LINE(806);
  auto issues = composer__spell_check_text(chk, ben::String("teh calender"));
  BEN_TRACE_LINE(807);
  auto adapted = composer__darkcolours_adapt(ben::String("<p style=\"color:#000000\">Hi</p>"));
  BEN_TRACE_LINE(808);
  auto restored = composer__darkcolours_restore(adapted);
  BEN_TRACE_LINE(809);
  auto wcag_l = composer__verify_theme_contrast(ui_theme__hearth_light_theme());
  BEN_TRACE_LINE(810);
  auto wcag_d = composer__verify_theme_contrast(ui_theme__hearth_dark_theme());
  BEN_TRACE_LINE(811);
  if ((((((((((((lang_py == ben::String("Python")) && (lang_ts == ben::String("TypeScript"))) && ben::contains_any(md_html, ben::String("<h1>Title</h1>"))) && ben::contains_any(md_html, ben::String("Rust"))) && (q_in == ben::String("> hello"))) && (q_out == ben::String("hello"))) && (__ben_field_or_len(issues) == static_cast<int64_t>(2LL))) && (!ben::contains_any(adapted, ben::String("#000000")))) && ben::contains_any(restored, ben::String("#000000"))) && wcag_l) && wcag_d)) {
    ben::print(ben::String("CORE_PASS composer"));
  } else {
    ben::print(ben::String("CORE_FAIL composer"));
    ok_all = false;
  }
  BEN_TRACE_LINE(818);
  auto db_t = data__sample_db();
  BEN_TRACE_LINE(819);
  auto n_rules = desktop__apply_mail_rules(db_t, desktop__default_mail_rules());
  BEN_TRACE_LINE(820);
  auto tb_js = ben::String("user_pref(\"mail.identity.id1.useremail\", \"alex@example.org\");\nuser_pref(\"mail.identity.id1.fullName\", \"Alex Kim\");\nuser_pref(\"mail.server.server1.hostname\", \"imap.example.org\");\n");
  BEN_TRACE_LINE(821);
  auto tb_hints = desktop__parse_thunderbird_prefs(tb_js);
  BEN_TRACE_LINE(822);
  auto lk = desktop__instance_lock_path();
  BEN_TRACE_LINE(823);
  auto kw = desktop__kwin_desktop_entry(ben::String("/usr/bin/almanac_ben"));
  BEN_TRACE_LINE(824);
  if (((((((n_rules >= static_cast<int64_t>(0LL)) && (__ben_field_or_len(tb_hints) == static_cast<int64_t>(1LL))) && (ben::get_idx<0>(tb_hints).email == ben::String("alex@example.org"))) && (ben::get_idx<0>(tb_hints).hostname == ben::String("imap.example.org"))) && ben::contains_any(lk, ben::String("almanac-ben.lock"))) && ben::contains_any(kw, ben::String("x-scheme-handler/mailto")))) {
    ben::print(ben::String("CORE_PASS desktop"));
  } else {
    ben::print(ben::String("CORE_FAIL desktop"));
    ok_all = false;
  }
  BEN_TRACE_LINE(830);
  if (ok_all) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(832);
  return static_cast<int64_t>(1LL);
}

