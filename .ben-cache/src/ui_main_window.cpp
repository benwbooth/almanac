#include "ben_common.hpp"

El ui_main_window___window_chrome(const AlmanacTheme& th) {
  BEN_TRACE_FN("ui_main_window___window_chrome", "src/ui_main_window.ben", 12);
  BEN_TRACE_LINE(13);
  return ui__Row(static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(78LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Icon(ben::String("window-minimize-symbolic|go-down-symbolic"), static_cast<int64_t>(22LL), static_cast<int64_t>(22LL), th.secondary, ben::String("window:minimize")), ui__Icon(ben::String("window-maximize-symbolic|go-up-symbolic"), static_cast<int64_t>(22LL), static_cast<int64_t>(22LL), th.secondary, ben::String("window:maximize")), ui__Icon(ben::String("window-close-symbolic|window-close"), static_cast<int64_t>(22LL), static_cast<int64_t>(22LL), th.secondary, ben::String("window:close"))));
}

El ui_main_window___section_switcher(const AlmanacController& ctl, const AlmanacTheme& th) {
  BEN_TRACE_FN("ui_main_window___section_switcher", "src/ui_main_window.ben", 19);
  BEN_TRACE_LINE(20);
  auto is_m = (ctl.section == ben::String("mail"));
  BEN_TRACE_LINE(21);
  auto is_c = (ctl.section == ben::String("calendar"));
  BEN_TRACE_LINE(22);
  auto is_p = (ctl.section == ben::String("contacts"));
  BEN_TRACE_LINE(24);
  auto m_bg = ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(25);
  auto m_fg = th.secondary;
  BEN_TRACE_LINE(26);
  if (is_m) {
    m_bg = th.segment_on;
    m_fg = th.accent;
  }
  BEN_TRACE_LINE(30);
  auto c_bg = ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(31);
  auto c_fg = th.secondary;
  BEN_TRACE_LINE(32);
  if (is_c) {
    c_bg = th.segment_on;
    c_fg = th.accent;
  }
  BEN_TRACE_LINE(36);
  auto p_bg = ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(37);
  auto p_fg = th.secondary;
  BEN_TRACE_LINE(38);
  if (is_p) {
    p_bg = th.segment_on;
    p_fg = th.accent;
  }
  BEN_TRACE_LINE(42);
  auto m_lbl = ben::String("Mail");
  BEN_TRACE_LINE(43);
  if (is_m) {
    m_lbl = ben::String("Mail");
  }
  BEN_TRACE_LINE(45);
  auto c_lbl = ben::String("Calendar");
  BEN_TRACE_LINE(46);
  if ((!is_c)) {
    c_lbl = ben::String("Cal");
  }
  BEN_TRACE_LINE(48);
  auto p_lbl = ben::String("Contacts");
  BEN_TRACE_LINE(49);
  if ((!is_p)) {
    p_lbl = ben::String("People");
  }
  BEN_TRACE_LINE(52);
  return ui__Row(static_cast<int64_t>(2LL), static_cast<int64_t>(3LL), static_cast<int64_t>(32LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), true, th.segment, ben::String(""), ben::make_arr_or_tup(ui__Button(m_lbl, static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(12LL), static_cast<int64_t>(13LL), static_cast<int64_t>(12LL), true, is_m, true, true, m_bg, true, m_fg, ben::String("nav:mail")), ui__Button(c_lbl, static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(12LL), static_cast<int64_t>(13LL), static_cast<int64_t>(12LL), true, is_c, true, true, c_bg, true, c_fg, ben::String("nav:calendar")), ui__Button(p_lbl, static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(12LL), static_cast<int64_t>(13LL), static_cast<int64_t>(12LL), true, is_p, true, true, p_bg, true, p_fg, ben::String("nav:contacts"))));
}

El ui_main_window___seg_tab(const ben::String& label, bool active, int64_t width, const ben::String& action, const AlmanacTheme& th) {
  BEN_TRACE_FN("ui_main_window___seg_tab", "src/ui_main_window.ben", 58);
  BEN_TRACE_LINE(59);
  auto bg = ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(60);
  auto fg = th.secondary;
  BEN_TRACE_LINE(61);
  if (active) {
    bg = th.segment_on;
    fg = th.fg;
  }
  BEN_TRACE_LINE(64);
  return ui__Button(label, width, static_cast<int64_t>(24LL), static_cast<int64_t>(8LL), static_cast<int64_t>(12LL), static_cast<int64_t>(12LL), true, active, true, true, bg, true, fg, action);
}

El ui_main_window___search_pill(const AlmanacController& ctl, const AlmanacTheme& th) {
  BEN_TRACE_FN("ui_main_window___search_pill", "src/ui_main_window.ben", 66);
  BEN_TRACE_LINE(67);
  auto focused = (ctl.focused_field == ben::String("search"));
  BEN_TRACE_LINE(68);
  auto bdr = th.border;
  BEN_TRACE_LINE(69);
  if (focused) {
    bdr = th.accent;
  }
  BEN_TRACE_LINE(71);
  auto txt = ctl.search_query;
  BEN_TRACE_LINE(72);
  auto fg = th.fg;
  BEN_TRACE_LINE(73);
  if (txt.empty()) {
    txt = ben::String("Search");
    fg = th.tertiary;
  } else {
    if (focused) {
      txt = (ben::to_str(txt) + ben::String("|"));
    }
  }
  BEN_TRACE_LINE(78);
  return ui__Card(static_cast<int64_t>(6LL), static_cast<int64_t>(6LL), static_cast<int64_t>(165LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(10LL), th.field_idle, bdr, ben::String("focus:search"), [&]() { auto _v0 = ui__Row(static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui_main_window___tb_icon(ben::String("edit-find-symbolic"), static_cast<int64_t>(14LL), th.tertiary, ben::String("focus:search"), ctl.active_sheet.empty()), ui__Label(txt, static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), fg, ben::String("focus:search")))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
}

El ui_main_window___tb_icon(const ben::String& name, int64_t sz, const Color& fg, const ben::String& act, bool show) {
  BEN_TRACE_FN("ui_main_window___tb_icon", "src/ui_main_window.ben", 85);
  BEN_TRACE_LINE(86);
  if (show) {
    return ui__Icon(name, sz, sz, fg, act);
  }
  BEN_TRACE_LINE(88);
  return ui__Label(ben::String(" "), static_cast<int64_t>(13LL), false, false, sz, sz, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, act);
}

El ui_main_window___toolbar(const AlmanacController& ctl, const AlmanacTheme& th) {
  BEN_TRACE_FN("ui_main_window___toolbar", "src/ui_main_window.ben", 90);
  BEN_TRACE_LINE(91);
  auto si = ctl.active_sheet.empty();
  BEN_TRACE_LINE(92);
  ben::Array<El> kids = ben::make_arr_or_tup(ui_main_window___tb_icon(ben::String("application-menu-symbolic"), static_cast<int64_t>(26LL), th.fg, ben::String("menu:toggle_app"), si), ui_main_window___tb_icon(ben::String("sidebar-show-symbolic"), static_cast<int64_t>(26LL), th.secondary, ben::String("sidebar:toggle"), si), ui_main_window___section_switcher(ctl, th));
  BEN_TRACE_LINE(98);
  if ((ctl.section == ben::String("mail"))) {
    auto msgs = controller__visible_messages(ctl);
    int64_t unread_cnt = static_cast<int64_t>(0LL);
    { auto __ben_iter = msgs;
    for (const auto& m : __ben_iter) {
      if ((!m.is_read)) {
        unread_cnt += static_cast<int64_t>(1LL);
      }
    } }
    kids.push_back(ui__Column(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(170LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Label(ben::String("Inbox"), static_cast<int64_t>(14LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("window:drag")), ui__Label((ben::to_str(__ben_field_or_len(msgs)) + ben::String(" conversations, ") + ben::to_str(unread_cnt) + ben::String(" unread")), static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.tertiary, ben::String("window:drag")))));
    kids.push_back(ui__Button(ben::String("@icon:mail-message-new-symbolic|document-edit-symbolic"), static_cast<int64_t>(30LL), static_cast<int64_t>(28LL), static_cast<int64_t>(6LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), true, false, true, true, th.segment_on, true, th.fg, ben::String("compose:open")));
    kids.push_back(ui__Spacer(static_cast<int64_t>(1LL)));
    kids.push_back(ui_main_window___tb_icon(ben::String("archive-insert-symbolic"), static_cast<int64_t>(24LL), th.secondary, ben::String("msg:archive"), si));
    kids.push_back(ui_main_window___tb_icon(ben::String("edit-delete-symbolic"), static_cast<int64_t>(24LL), th.secondary, ben::String("msg:trash"), si));
    kids.push_back(ui_main_window___tb_icon(ben::String("mail-mark-junk-symbolic"), static_cast<int64_t>(24LL), th.secondary, ben::String("msg:junk"), si));
    kids.push_back(ui_main_window___tb_icon(ben::String("mail-reply-sender-symbolic"), static_cast<int64_t>(24LL), th.secondary, ben::String("msg:reply"), si));
    kids.push_back(ui_main_window___tb_icon(ben::String("mail-reply-all-symbolic"), static_cast<int64_t>(24LL), th.secondary, ben::String("msg:reply_all"), si));
    kids.push_back(ui_main_window___tb_icon(ben::String("mail-forward-symbolic"), static_cast<int64_t>(24LL), th.secondary, ben::String("msg:forward"), si));
    kids.push_back(ui_main_window___tb_icon(ben::String("flag-symbolic"), static_cast<int64_t>(24LL), th.secondary, ben::String("msg:flag"), si));
    kids.push_back(ui_main_window___tb_icon(ben::String("mail-unread-symbolic"), static_cast<int64_t>(24LL), th.secondary, ben::String("msg:unread"), si));
  } else {
    if ((ctl.section == ben::String("calendar"))) {
      kids.push_back(ui__Button(ben::String("+"), static_cast<int64_t>(30LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), static_cast<int64_t>(16LL), true, false, true, true, th.segment_on, true, th.fg, ben::String("event:new")));
      kids.push_back(ui__Spacer(static_cast<int64_t>(1LL)));
      kids.push_back(ui__Row(static_cast<int64_t>(2LL), static_cast<int64_t>(3LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(15LL), true, th.segment, ben::String(""), ben::make_arr_or_tup(ui_main_window___seg_tab(ben::String("Day"), (ctl.cal_mode == ben::String("day")), static_cast<int64_t>(56LL), ben::String("cal:mode:day"), th), ui_main_window___seg_tab(ben::String("Week"), (ctl.cal_mode == ben::String("week")), static_cast<int64_t>(58LL), ben::String("cal:mode:week"), th), ui_main_window___seg_tab(ben::String("Month"), (ctl.cal_mode == ben::String("month")), static_cast<int64_t>(62LL), ben::String("cal:mode:month"), th), ui_main_window___seg_tab(ben::String("Year"), (ctl.cal_mode == ben::String("year")), static_cast<int64_t>(54LL), ben::String("cal:mode:year"), th))));
      kids.push_back(ui__Spacer(static_cast<int64_t>(1LL)));
      kids.push_back(ui__Button(ben::String("‹"), static_cast<int64_t>(26LL), static_cast<int64_t>(26LL), static_cast<int64_t>(0LL), static_cast<int64_t>(13LL), static_cast<int64_t>(14LL), true, false, true, true, th.segment, true, th.fg, ben::String("cal:prev")));
      kids.push_back(ui__Button(ben::String("Today"), static_cast<int64_t>(58LL), static_cast<int64_t>(26LL), static_cast<int64_t>(8LL), static_cast<int64_t>(13LL), static_cast<int64_t>(12LL), true, false, true, true, th.segment, true, th.fg, ben::String("cal:today")));
      kids.push_back(ui__Button(ben::String("›"), static_cast<int64_t>(26LL), static_cast<int64_t>(26LL), static_cast<int64_t>(0LL), static_cast<int64_t>(13LL), static_cast<int64_t>(14LL), true, false, true, true, th.segment, true, th.fg, ben::String("cal:next")));
    } else {
      if ((ctl.section == ben::String("contacts"))) {
        auto contacts = controller__visible_contacts(ctl);
        kids.push_back(ui__Column(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(170LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Label(ben::String("All Contacts"), static_cast<int64_t>(14LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("window:drag")), ui__Label((ben::to_str(__ben_field_or_len(contacts)) + ben::String(" cards")), static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.tertiary, ben::String("window:drag")))));
        kids.push_back(ui__Button(ben::String("+"), static_cast<int64_t>(30LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), static_cast<int64_t>(16LL), true, false, true, true, th.segment_on, true, th.fg, ben::String("contact:new")));
        kids.push_back(ui__Spacer(static_cast<int64_t>(1LL)));
      }
    }
  }
  BEN_TRACE_LINE(140);
  kids.push_back(ui_main_window___search_pill(ctl, th));
  BEN_TRACE_LINE(141);
  kids.push_back(ui_main_window___window_chrome(th));
  BEN_TRACE_LINE(143);
  return ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(10LL), static_cast<int64_t>(50LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), true, th.toolbar, ben::String("window:drag"), kids);
}

ben::Array<int64_t> ui_main_window___sheet_dims(const ben::String& name) {
  BEN_TRACE_FN("ui_main_window___sheet_dims", "src/ui_main_window.ben", 145);
  BEN_TRACE_LINE(146);
  if (((name == ben::String("compose")) || (name == ben::String("message_window")))) {
    return ben::make_arr_or_tup(static_cast<int64_t>(680LL), static_cast<int64_t>(480LL));
  }
  BEN_TRACE_LINE(148);
  if ((name == ben::String("settings"))) {
    return ben::make_arr_or_tup(static_cast<int64_t>(540LL), static_cast<int64_t>(420LL));
  }
  BEN_TRACE_LINE(150);
  if ((name == ben::String("sources"))) {
    return ben::make_arr_or_tup(static_cast<int64_t>(520LL), static_cast<int64_t>(380LL));
  }
  BEN_TRACE_LINE(152);
  if ((name == ben::String("event_editor"))) {
    return ben::make_arr_or_tup(static_cast<int64_t>(460LL), static_cast<int64_t>(340LL));
  }
  BEN_TRACE_LINE(154);
  if ((name == ben::String("google_wizard"))) {
    return ben::make_arr_or_tup(static_cast<int64_t>(480LL), static_cast<int64_t>(320LL));
  }
  BEN_TRACE_LINE(156);
  if ((name == ben::String("signin"))) {
    return ben::make_arr_or_tup(static_cast<int64_t>(460LL), static_cast<int64_t>(300LL));
  }
  BEN_TRACE_LINE(158);
  if ((name == ben::String("event_details"))) {
    return ben::make_arr_or_tup(static_cast<int64_t>(440LL), static_cast<int64_t>(280LL));
  }
  BEN_TRACE_LINE(160);
  return ben::make_arr_or_tup(static_cast<int64_t>(440LL), static_cast<int64_t>(230LL));
}

El ui_main_window___active_sheet(const AlmanacController& ctl, const AlmanacTheme& th) {
  BEN_TRACE_FN("ui_main_window___active_sheet", "src/ui_main_window.ben", 162);
  BEN_TRACE_LINE(163);
  auto s = ctl.active_sheet;
  BEN_TRACE_LINE(164);
  if ((s == ben::String("compose"))) {
    return ui_dialogs__ComposeSheet(ctl, th);
  }
  BEN_TRACE_LINE(166);
  if ((s == ben::String("message_window"))) {
    return ui_mail_view__MessageWindow(ctl, th);
  }
  BEN_TRACE_LINE(168);
  if ((s == ben::String("settings"))) {
    return ui_dialogs__SettingsDialog(ctl, th);
  }
  BEN_TRACE_LINE(170);
  if ((s == ben::String("sources"))) {
    return ui_dialogs__SourcesDialog(ctl, th);
  }
  BEN_TRACE_LINE(172);
  if ((s == ben::String("signin"))) {
    return ui_dialogs__SignInSetup(ctl, th);
  }
  BEN_TRACE_LINE(174);
  if ((s == ben::String("google_wizard"))) {
    return ui_dialogs__GoogleWizard(ctl, th);
  }
  BEN_TRACE_LINE(176);
  if ((s == ben::String("event_details"))) {
    return ui_calendar_view__EventDetails(ctl, th);
  }
  BEN_TRACE_LINE(178);
  if ((s == ben::String("event_editor"))) {
    return ui_calendar_view__EventEditor(ctl, th);
  }
  BEN_TRACE_LINE(180);
  if ((s == ben::String("smart_group"))) {
    return ui_contacts_view__SmartGroupDialog(ctl, th);
  }
  BEN_TRACE_LINE(182);
  if ((s == ben::String("duplicates"))) {
    return ui_contacts_view__DuplicatesDialog(ctl, th);
  }
  BEN_TRACE_LINE(184);
  if ((s == ben::String("signatures"))) {
    return ui_dialogs__SimpleInfoSheet(ben::String("Signatures"), (ben::String("Your default signature is appended automatically to outgoing messages:\n\n") + ben::to_str(ctl.db.settings.signature)), th);
  }
  BEN_TRACE_LINE(186);
  if ((s == ben::String("rules"))) {
    return ui_dialogs__SimpleInfoSheet(ben::String("Mail Rules"), ben::String("Configure automatic sorting, flagging and forwarding rules for incoming messages."), th);
  }
  BEN_TRACE_LINE(188);
  if ((s == ben::String("smart_mailbox"))) {
    return ui_dialogs__SimpleInfoSheet(ben::String("Smart Mailbox"), ben::String("Smart Mailboxes dynamically filter messages using Gmail-style queries such as is:flagged or has:attachment."), th);
  }
  BEN_TRACE_LINE(190);
  if ((s == ben::String("outbox"))) {
    return ui_dialogs__SimpleInfoSheet(ben::String("Outbox"), ben::String("No messages waiting to send."), th);
  }
  BEN_TRACE_LINE(192);
  if ((s == ben::String("passphrase"))) {
    return ui_dialogs__SimpleInfoSheet(ben::String("Passphrase"), ben::String("Enter your OpenPGP or S/MIME certificate passphrase."), th);
  }
  BEN_TRACE_LINE(194);
  if ((s == ben::String("activity"))) {
    return ui_dialogs__SimpleInfoSheet(ben::String("Activity"), ben::String("All synced accounts are idle."), th);
  }
  BEN_TRACE_LINE(196);
  return ui_dialogs__SimpleInfoSheet(ben::String("Cloud Storage"), ben::String("Mail Drop uploads attachments over 20 MB to configured cloud storage."), th);
}

UiTree ui_main_window__qml_almanac_window(const AlmanacController& ctl, int64_t win_w, int64_t win_h, int64_t scroll_y) {
  BEN_TRACE_FN("ui_main_window__qml_almanac_window", "src/ui_main_window.ben", 200);
  BEN_TRACE_LINE(201);
  auto th = ui_theme__theme_for_mode(ctl.appearance);
  BEN_TRACE_LINE(203);
  ben::Array<El> root_kids;
  BEN_TRACE_LINE(204);
  if ((ctl.section == ben::String("welcome"))) {
    root_kids.push_back(ui_welcome_view__qml_welcome_guide(ctl, th, scroll_y));
  } else {
    root_kids.push_back(ui_main_window___toolbar(ctl, th));
    root_kids.push_back(ui__Divider());
    if ((ctl.section == ben::String("calendar"))) {
      root_kids.push_back(ui_calendar_view__CalendarView(ctl, th, scroll_y));
    } else {
      if ((ctl.section == ben::String("contacts"))) {
        root_kids.push_back(ui_contacts_view__ContactsView(ctl, th, scroll_y));
      } else {
        root_kids.push_back(ui_mail_view__MailView(ctl, th, scroll_y));
      }
    }
  }
  BEN_TRACE_LINE(216);
  if ((!ctl.active_sheet.empty())) {
    auto dims = ui_main_window___sheet_dims(ctl.active_sheet);
    auto sx = ((win_w - ben::get_idx<0>(dims)) / static_cast<int64_t>(2LL));
    auto sy = ((win_h - ben::get_idx<1>(dims)) / static_cast<int64_t>(2LL));
    root_kids.push_back(ui__Popup(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), win_w, ben::String("sheet:close"), [&]() { auto _v0 = ui__Card(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), win_w, win_h, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(110LL)), ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)), ben::String("sheet:close"), {}); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()));
    root_kids.push_back(ui__Popup(sx, sy, ben::get_idx<0>(dims), ben::String("sheet:close"), [&]() { auto _v0 = ui_main_window___active_sheet(ctl, th); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()));
  } else {
    if ((ctl.open_menu == ben::String("app"))) {
      root_kids.push_back(ui_dialogs__AppMenu(ctl, win_w));
    } else {
      if ((!ctl.toast_msg.empty())) {
        auto t_bg = ui__rgba(static_cast<int64_t>(46LL), static_cast<int64_t>(48LL), static_cast<int64_t>(54LL), static_cast<int64_t>(235LL));
        auto t_bdr = th.glass_border;
        if (ctl.toast_error) {
          t_bg = ui__rgba(static_cast<int64_t>(140LL), static_cast<int64_t>(36LL), static_cast<int64_t>(34LL), static_cast<int64_t>(240LL));
          t_bdr = th.red;
        }
        root_kids.push_back(ui__Popup(((win_w / static_cast<int64_t>(2LL)) - static_cast<int64_t>(190LL)), (win_h - static_cast<int64_t>(54LL)), static_cast<int64_t>(380LL), ben::String("toast:dismiss"), [&]() { auto _v0 = ui__Card(static_cast<int64_t>(10LL), static_cast<int64_t>(6LL), static_cast<int64_t>(380LL), static_cast<int64_t>(36LL), static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), t_bg, t_bdr, ben::String("toast:dismiss"), [&]() { auto _v0 = ui__Label(ctl.toast_msg, static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), ui__rgb(static_cast<int64_t>(245LL), static_cast<int64_t>(245LL), static_cast<int64_t>(250LL)), ben::String("toast:dismiss")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()));
      }
    }
  }
  BEN_TRACE_LINE(238);
  auto root = ui__Column(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), true, th.window, root_kids);
  BEN_TRACE_LINE(239);
  return ui__build_themed(root, ui_theme__to_ui_theme(th), win_w, win_h);
}

