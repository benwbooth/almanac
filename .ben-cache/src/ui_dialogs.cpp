#include "ben_common.hpp"

El ui_dialogs__FormatPickers(const AlmanacController& ctl, const AlmanacTheme& th) {
  BEN_TRACE_FN("ui_dialogs__FormatPickers", "src/ui_dialogs.ben", 9);
  BEN_TRACE_LINE(10);
  auto md_bg = th.segment;
  BEN_TRACE_LINE(11);
  auto md_fg = th.fg;
  BEN_TRACE_LINE(12);
  if (ctl.compose_markdown) {
    md_bg = th.accent_fill;
    md_fg = th.accent_ink;
  }
  BEN_TRACE_LINE(15);
  return ui__Row(static_cast<int64_t>(6LL), static_cast<int64_t>(6LL), static_cast<int64_t>(34LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(8LL), true, th.card, ben::String(""), ben::make_arr_or_tup(ui__Button(ben::String("B"), static_cast<int64_t>(26LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(6LL), static_cast<int64_t>(12LL), true, false, true, true, th.segment, true, th.fg, ben::String("toast:dismiss")), ui__Button(ben::String("I"), static_cast<int64_t>(26LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(6LL), static_cast<int64_t>(12LL), true, false, true, true, th.segment, true, th.fg, ben::String("toast:dismiss")), ui__Button(ben::String("U"), static_cast<int64_t>(26LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(6LL), static_cast<int64_t>(12LL), true, false, true, true, th.segment, true, th.fg, ben::String("toast:dismiss")), ui__Button(ben::String("S"), static_cast<int64_t>(26LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(6LL), static_cast<int64_t>(12LL), true, false, true, true, th.segment, true, th.fg, ben::String("toast:dismiss")), ui__Button(ben::String("Sans Serif ▾"), static_cast<int64_t>(98LL), static_cast<int64_t>(24LL), static_cast<int64_t>(8LL), static_cast<int64_t>(6LL), static_cast<int64_t>(11LL), true, false, true, true, th.segment, true, th.fg, ben::String("toast:dismiss")), ui__Button(ben::String("14 ▾"), static_cast<int64_t>(48LL), static_cast<int64_t>(24LL), static_cast<int64_t>(6LL), static_cast<int64_t>(6LL), static_cast<int64_t>(11LL), true, false, true, true, th.segment, true, th.fg, ben::String("toast:dismiss")), ui__Button(ben::String("{}"), static_cast<int64_t>(28LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(6LL), static_cast<int64_t>(11LL), true, false, true, true, th.segment, true, th.fg, ben::String("compose:toggle_md")), ui__Spacer(static_cast<int64_t>(1LL)), ui__Button(ben::String("ABC"), static_cast<int64_t>(44LL), static_cast<int64_t>(24LL), static_cast<int64_t>(6LL), static_cast<int64_t>(12LL), static_cast<int64_t>(11LL), true, false, true, true, th.accent_fill, true, th.accent_ink, ben::String("toast:dismiss")), ui__Button(ben::String("Md"), static_cast<int64_t>(38LL), static_cast<int64_t>(24LL), static_cast<int64_t>(6LL), static_cast<int64_t>(12LL), static_cast<int64_t>(11LL), true, false, true, true, md_bg, true, md_fg, ben::String("compose:toggle_md"))));
}

El ui_dialogs___field_box(const ben::String& val, const ben::String& ph, const ben::String& field_key, bool focused, int64_t width, int64_t height, const AlmanacTheme& th) {
  BEN_TRACE_FN("ui_dialogs___field_box", "src/ui_dialogs.ben", 28);
  BEN_TRACE_LINE(29);
  auto bdr = th.border;
  BEN_TRACE_LINE(30);
  if (focused) {
    bdr = th.accent;
  }
  BEN_TRACE_LINE(32);
  auto txt = val;
  BEN_TRACE_LINE(33);
  auto fg = th.fg;
  BEN_TRACE_LINE(34);
  if (txt.empty()) {
    txt = ph;
    fg = th.tertiary;
  } else {
    if (focused) {
      txt = (ben::to_str(txt) + ben::String("|"));
    }
  }
  BEN_TRACE_LINE(39);
  return ui__Card(static_cast<int64_t>(6LL), static_cast<int64_t>(4LL), width, height, static_cast<int64_t>(0LL), static_cast<int64_t>(8LL), th.field, bdr, (ben::String("focus:") + ben::to_str(field_key)), [&]() { auto _v0 = ui__Label(txt, static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), (height - static_cast<int64_t>(12LL)), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), fg, (ben::String("focus:") + ben::to_str(field_key))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
}

El ui_dialogs__AddressBox(const ben::String& label, const ben::String& val, const ben::String& ph, const ben::String& field_key, bool focused, const AlmanacTheme& th, const ben::String& extra_btn, const ben::String& extra_act) {
  BEN_TRACE_FN("ui_dialogs__AddressBox", "src/ui_dialogs.ben", 43);
  BEN_TRACE_LINE(44);
  ben::Array<El> kids = ben::make_arr_or_tup(ui__Label(label, static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(64LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.secondary, ben::String("")), ui_dialogs___field_box(val, ph, field_key, focused, static_cast<int64_t>(460LL), static_cast<int64_t>(30LL), th));
  BEN_TRACE_LINE(48);
  if ((!extra_btn.empty())) {
    kids.push_back(ui__Spacer(static_cast<int64_t>(1LL)));
    kids.push_back(ui__Button(extra_btn, static_cast<int64_t>(44LL), static_cast<int64_t>(24LL), static_cast<int64_t>(4LL), static_cast<int64_t>(12LL), static_cast<int64_t>(11LL), true, false, true, true, th.segment, true, th.accent, extra_act));
  }
  BEN_TRACE_LINE(51);
  return ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), kids);
}

El ui_dialogs__AttachmentView(const ben::Array<ben::String>& files, const AlmanacTheme& th) {
  BEN_TRACE_FN("ui_dialogs__AttachmentView", "src/ui_dialogs.ben", 53);
  BEN_TRACE_LINE(54);
  if (files.empty()) {
    return ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), {});
  }
  BEN_TRACE_LINE(56);
  ben::Array<El> chips = [&]() { auto _v0 = ui__Label(ben::String("Attachments:"), static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(78LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.secondary, ben::String("")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }();
  BEN_TRACE_LINE(57);
  { auto __ben_iter = files;
  for (const auto& f : __ben_iter) {
    chips.push_back(ui__Button(f, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(8LL), static_cast<int64_t>(11LL), static_cast<int64_t>(11LL), true, false, true, true, th.accent_soft, true, th.accent, ben::String("")));
  } }
  BEN_TRACE_LINE(59);
  chips.push_back(ui__Spacer(static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(60);
  return ui__Row(static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), chips);
}

El ui_dialogs__RichEditor(const ben::String& body_txt, bool focused, bool is_md, const AlmanacTheme& th) {
  BEN_TRACE_FN("ui_dialogs__RichEditor", "src/ui_dialogs.ben", 62);
  BEN_TRACE_LINE(63);
  auto mode_lbl = ben::String("Rich Text");
  BEN_TRACE_LINE(64);
  if (is_md) {
    mode_lbl = ben::String("Markdown + Code Highlight");
  }
  BEN_TRACE_LINE(66);
  auto body_shown = body_txt;
  BEN_TRACE_LINE(67);
  auto body_fg = th.fg;
  BEN_TRACE_LINE(68);
  if (body_shown.empty()) {
    body_shown = ben::String("Write your message here…");
    body_fg = th.tertiary;
  } else {
    if (focused) {
      body_shown = (ben::to_str(body_shown) + ben::String("|"));
    }
  }
  BEN_TRACE_LINE(73);
  auto bdr = th.border;
  BEN_TRACE_LINE(74);
  if (focused) {
    bdr = th.accent;
  }
  BEN_TRACE_LINE(76);
  return ui__Card(static_cast<int64_t>(12LL), static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), static_cast<int64_t>(10LL), th.field, bdr, ben::String("focus:compose_body"), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(mode_lbl, static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.tertiary, ben::String("focus:compose_body")), ui__Spacer(static_cast<int64_t>(1LL)))), ui__WrapLabel(body_shown, static_cast<int64_t>(13LL), false, body_fg), ui__Spacer(static_cast<int64_t>(1LL))));
}

El ui_dialogs__ComposeSheet(const AlmanacController& ctl, const AlmanacTheme& th) {
  BEN_TRACE_FN("ui_dialogs__ComposeSheet", "src/ui_dialogs.ben", 85);
  BEN_TRACE_LINE(86);
  ben::Array<El> kids = ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(32LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Button(ben::String("Send"), static_cast<int64_t>(82LL), static_cast<int64_t>(28LL), static_cast<int64_t>(12LL), static_cast<int64_t>(14LL), static_cast<int64_t>(12LL), true, true, true, true, th.accent_fill, true, th.accent_ink, ben::String("compose:send")), ui__Label(ben::String("New Message"), static_cast<int64_t>(15LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(1LL), static_cast<int64_t>(1LL), th.fg, ben::String("")), ui__Button(ben::String("Save Draft"), static_cast<int64_t>(90LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(14LL), static_cast<int64_t>(12LL), true, false, true, true, th.segment, true, th.fg, ben::String("compose:save_draft")), ui__Button(ben::String("✕"), static_cast<int64_t>(28LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), static_cast<int64_t>(12LL), true, false, true, true, th.segment, true, th.fg, ben::String("sheet:close")))), ui__Divider(), ui_dialogs__AddressBox(ben::String("To:"), ctl.compose_to, ben::String("recipient@example.com"), ben::String("compose_to"), (ctl.focused_field == ben::String("compose_to")), th, ben::String("Cc"), ben::String("compose:toggle_cc")));
  BEN_TRACE_LINE(96);
  if ((ctl.compose_show_cc || (!ctl.compose_cc.empty()))) {
    kids.push_back(ui_dialogs__AddressBox(ben::String("Cc:"), ctl.compose_cc, ben::String("cc@example.com"), ben::String("compose_cc"), (ctl.focused_field == ben::String("compose_cc")), th, ben::String(""), ben::String("")));
  }
  BEN_TRACE_LINE(98);
  kids.push_back(ui_dialogs__AddressBox(ben::String("Subject:"), ctl.compose_subject, ben::String("Subject"), ben::String("compose_subject"), (ctl.focused_field == ben::String("compose_subject")), th, ben::String(""), ben::String("")));
  BEN_TRACE_LINE(99);
  if ((!ctl.compose_attachments.empty())) {
    kids.push_back(ui_dialogs__AttachmentView(ctl.compose_attachments, th));
  }
  BEN_TRACE_LINE(101);
  kids.push_back(ui_dialogs__FormatPickers(ctl, th));
  BEN_TRACE_LINE(102);
  kids.push_back(ui_dialogs__RichEditor(ctl.compose_body, (ctl.focused_field == ben::String("compose_body")), ctl.compose_markdown, th));
  BEN_TRACE_LINE(103);
  return ui__Card(static_cast<int64_t>(16LL), static_cast<int64_t>(8LL), static_cast<int64_t>(680LL), static_cast<int64_t>(470LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), th.glass_bg, th.glass_border, ben::String(""), kids);
}

El ui_dialogs___settings_tab(const ben::String& label, bool active, int64_t width, const ben::String& action, const AlmanacTheme& th) {
  BEN_TRACE_FN("ui_dialogs___settings_tab", "src/ui_dialogs.ben", 105);
  BEN_TRACE_LINE(106);
  auto bg = ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(107);
  auto fg = th.secondary;
  BEN_TRACE_LINE(108);
  if (active) {
    bg = th.segment_on;
    fg = th.fg;
  }
  BEN_TRACE_LINE(111);
  return ui__Button(label, width, static_cast<int64_t>(26LL), static_cast<int64_t>(8LL), static_cast<int64_t>(13LL), static_cast<int64_t>(12LL), true, active, true, true, bg, true, fg, action);
}

El ui_dialogs__SettingsDialog(const AlmanacController& ctl, const AlmanacTheme& th) {
  BEN_TRACE_FN("ui_dialogs__SettingsDialog", "src/ui_dialogs.ben", 113);
  BEN_TRACE_LINE(114);
  auto l_bg = th.segment;
  BEN_TRACE_LINE(115);
  auto l_fg = th.fg;
  BEN_TRACE_LINE(116);
  auto d_bg = th.segment;
  BEN_TRACE_LINE(117);
  auto d_fg = th.fg;
  BEN_TRACE_LINE(118);
  if (th.dark) {
    d_bg = th.accent_fill;
    d_fg = th.accent_ink;
  } else {
    l_bg = th.accent_fill;
    l_fg = th.accent_ink;
  }
  BEN_TRACE_LINE(124);
  ben::Array<El> tab_body;
  BEN_TRACE_LINE(125);
  if ((ctl.settings_tab == ben::String("viewing"))) {
    tab_body = ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Classic Mail Layout (list above reader)"), static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Switch(ben::String(""), ctl.classic_layout, static_cast<int64_t>(36LL), ben::String("layout:toggle")))), ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Compact Message List"), static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Switch(ben::String(""), ctl.db.settings.compact_list, static_cast<int64_t>(36LL), ben::String("setting:compact")))), ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Organize by Conversation"), static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Switch(ben::String(""), ctl.conversations, static_cast<int64_t>(36LL), ben::String("conv:toggle")))));
  } else {
    if ((ctl.settings_tab == ben::String("accounts"))) {
      tab_body = ben::make_arr_or_tup(ui__Label((ben::String("Configured Accounts (") + ben::to_str(__ben_field_or_len(ctl.db.accounts)) + ben::String(")")), static_cast<int64_t>(13LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__WrapLabel(ben::String("Accounts added in Settings › Accounts or via Almanac's account setup appear here."), static_cast<int64_t>(12LL), false, th.secondary), ui__Button(ben::String("Open Accounts & Import…"), static_cast<int64_t>(190LL), static_cast<int64_t>(30LL), static_cast<int64_t>(12LL), static_cast<int64_t>(15LL), static_cast<int64_t>(12LL), true, true, true, true, th.accent_fill, true, th.accent_ink, ben::String("sheet:open:sources")));
    } else {
      if ((ctl.settings_tab == ben::String("privacy"))) {
        tab_body = ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Load Remote Pictures in Mail"), static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Switch(ben::String(""), ctl.db.settings.load_remote, static_cast<int64_t>(36LL), ben::String("setting:remote")))), ui__WrapLabel(ben::String("S/MIME & OpenPGP encryption keys and Bayes junk filtering are configured per account."), static_cast<int64_t>(12LL), false, th.secondary));
      } else {
        tab_body = ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Appearance"), static_cast<int64_t>(13LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Button(ben::String("Light"), static_cast<int64_t>(70LL), static_cast<int64_t>(26LL), static_cast<int64_t>(8LL), static_cast<int64_t>(13LL), static_cast<int64_t>(12LL), true, (!th.dark), true, true, l_bg, true, l_fg, ben::String("theme:light")), ui__Button(ben::String("Dark"), static_cast<int64_t>(70LL), static_cast<int64_t>(26LL), static_cast<int64_t>(8LL), static_cast<int64_t>(13LL), static_cast<int64_t>(12LL), true, th.dark, true, true, d_bg, true, d_fg, ben::String("theme:dark")))), ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Classic Mail Layout (list above reader)"), static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Switch(ben::String(""), ctl.classic_layout, static_cast<int64_t>(36LL), ben::String("layout:toggle")))), ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Compact Message List"), static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Switch(ben::String(""), ctl.db.settings.compact_list, static_cast<int64_t>(36LL), ben::String("setting:compact")))), ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Load Remote Pictures in Mail"), static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Switch(ben::String(""), ctl.db.settings.load_remote, static_cast<int64_t>(36LL), ben::String("setting:remote")))), ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Organize by Conversation"), static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Switch(ben::String(""), ctl.conversations, static_cast<int64_t>(36LL), ben::String("conv:toggle")))));
      }
    }
  }
  BEN_TRACE_LINE(179);
  return ui__Card(static_cast<int64_t>(18LL), static_cast<int64_t>(12LL), static_cast<int64_t>(540LL), static_cast<int64_t>(420LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), th.glass_bg, th.glass_border, ben::String(""), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Settings"), static_cast<int64_t>(17LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Button(ben::String("Done"), static_cast<int64_t>(72LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(14LL), static_cast<int64_t>(12LL), true, true, true, true, th.accent_fill, true, th.accent_ink, ben::String("sheet:close")))), ui__Row(static_cast<int64_t>(4LL), static_cast<int64_t>(3LL), static_cast<int64_t>(32LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), true, th.segment, ben::String(""), ben::make_arr_or_tup(ui_dialogs___settings_tab(ben::String("General"), (ctl.settings_tab == ben::String("general")), static_cast<int64_t>(90LL), ben::String("settings:tab:general"), th), ui_dialogs___settings_tab(ben::String("Viewing"), (ctl.settings_tab == ben::String("viewing")), static_cast<int64_t>(90LL), ben::String("settings:tab:viewing"), th), ui_dialogs___settings_tab(ben::String("Accounts"), (ctl.settings_tab == ben::String("accounts")), static_cast<int64_t>(90LL), ben::String("settings:tab:accounts"), th), ui_dialogs___settings_tab(ben::String("Privacy"), (ctl.settings_tab == ben::String("privacy")), static_cast<int64_t>(90LL), ben::String("settings:tab:privacy"), th), ui__Spacer(static_cast<int64_t>(1LL)))), ui__Divider(), ui__Card(static_cast<int64_t>(14LL), static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), static_cast<int64_t>(10LL), th.card, th.border_soft, ben::String(""), tab_body), ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Button(ben::String("Accounts…"), static_cast<int64_t>(96LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(14LL), static_cast<int64_t>(12LL), true, false, true, true, th.segment, true, th.fg, ben::String("sheet:open:sources")), ui__Button(ben::String("Signatures…"), static_cast<int64_t>(104LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(14LL), static_cast<int64_t>(12LL), true, false, true, true, th.segment, true, th.fg, ben::String("sheet:open:signatures")), ui__Button(ben::String("Rules…"), static_cast<int64_t>(82LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(14LL), static_cast<int64_t>(12LL), true, false, true, true, th.segment, true, th.fg, ben::String("sheet:open:rules")), ui__Spacer(static_cast<int64_t>(1LL))))));
}

El ui_dialogs__SourcesDialog(const AlmanacController& ctl, const AlmanacTheme& th) {
  BEN_TRACE_FN("ui_dialogs__SourcesDialog", "src/ui_dialogs.ben", 201);
  BEN_TRACE_LINE(202);
  ben::Array<El> acct_rows;
  BEN_TRACE_LINE(203);
  { auto __ben_iter = ctl.db.accounts;
  for (const auto& a : __ben_iter) {
    acct_rows.push_back(ui__Card(static_cast<int64_t>(10LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(10LL), th.card, th.border_soft, ben::String(""), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(a.name, static_cast<int64_t>(13LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Label(a.email, static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.secondary, ben::String("")))), ui__Label((ben::to_str(a.messages) + ben::String(" messages · ") + ben::to_str(a.events) + ben::String(" events · ") + ben::to_str(a.contacts) + ben::String(" contacts (") + ben::to_str(a.last_sync) + ben::String(")")), static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.tertiary, ben::String("")))));
  } }
  BEN_TRACE_LINE(211);
  if (acct_rows.empty()) {
    acct_rows.push_back(ui__Label(ben::String("No live accounts configured yet."), static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.secondary, ben::String("")));
  }
  BEN_TRACE_LINE(214);
  return ui__Card(static_cast<int64_t>(18LL), static_cast<int64_t>(12LL), static_cast<int64_t>(520LL), static_cast<int64_t>(380LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), th.glass_bg, th.glass_border, ben::String(""), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Accounts & Import Sources"), static_cast<int64_t>(16LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Button(ben::String("Add Account…"), static_cast<int64_t>(116LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(14LL), static_cast<int64_t>(12LL), true, true, true, true, th.accent_fill, true, th.accent_ink, ben::String("add:google")), ui__Button(ben::String("Close"), static_cast<int64_t>(72LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(14LL), static_cast<int64_t>(12LL), true, false, true, true, th.segment, true, th.fg, ben::String("sheet:close")))), ui__Divider(), ui__Column(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, acct_rows)));
}

El ui_dialogs__SignInSetup(const AlmanacController& ctl, const AlmanacTheme& th) {
  BEN_TRACE_FN("ui_dialogs__SignInSetup", "src/ui_dialogs.ben", 224);
  BEN_TRACE_LINE(225);
  return ui__Card(static_cast<int64_t>(18LL), static_cast<int64_t>(12LL), static_cast<int64_t>(460LL), static_cast<int64_t>(300LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), th.glass_bg, th.glass_border, ben::String(""), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label((ben::String("Sign in to ") + ben::to_str(ctl.signin_provider)), static_cast<int64_t>(16LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Button(ben::String("✕"), static_cast<int64_t>(26LL), static_cast<int64_t>(26LL), static_cast<int64_t>(0LL), static_cast<int64_t>(13LL), static_cast<int64_t>(12LL), true, false, true, true, th.segment, true, th.fg, ben::String("sheet:close")))), ui__WrapLabel(ben::String("Enter your email address. IMAP, SMTP, CalDAV and CardDAV settings are looked up automatically via ISPDB/autoconfig."), static_cast<int64_t>(12LL), false, th.secondary), ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Email:"), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(60LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.secondary, ben::String("")), ui_dialogs___field_box(ctl.signin_email, ben::String("you@example.com"), ben::String("signin_email"), (ctl.focused_field == ben::String("signin_email")), static_cast<int64_t>(340LL), static_cast<int64_t>(30LL), th))), ui__Spacer(static_cast<int64_t>(1LL)), ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(32LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Button(ben::String("Use Sample Data"), static_cast<int64_t>(138LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(14LL), static_cast<int64_t>(12LL), true, false, true, true, th.segment, true, th.fg, ben::String("welcome:sample")), ui__Spacer(static_cast<int64_t>(1LL)), ui__Button(ben::String("Continue"), static_cast<int64_t>(96LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(14LL), static_cast<int64_t>(12LL), true, true, true, true, th.accent_fill, true, th.accent_ink, ben::String("signin:discover"))))));
}

El ui_dialogs__GoogleWizard(const AlmanacController& ctl, const AlmanacTheme& th) {
  BEN_TRACE_FN("ui_dialogs__GoogleWizard", "src/ui_dialogs.ben", 243);
  BEN_TRACE_LINE(244);
  return ui__Card(static_cast<int64_t>(18LL), static_cast<int64_t>(12LL), static_cast<int64_t>(480LL), static_cast<int64_t>(320LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), th.glass_bg, th.glass_border, ben::String(""), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Button(ben::String("G"), static_cast<int64_t>(28LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(8LL), static_cast<int64_t>(13LL), true, false, true, true, ui__rgb(static_cast<int64_t>(52LL), static_cast<int64_t>(128LL), static_cast<int64_t>(246LL)), true, ui__rgb(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL)), ben::String("")), ui__Label(ben::String("Google Account Setup"), static_cast<int64_t>(16LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Button(ben::String("✕"), static_cast<int64_t>(26LL), static_cast<int64_t>(26LL), static_cast<int64_t>(0LL), static_cast<int64_t>(13LL), static_cast<int64_t>(12LL), true, false, true, true, th.segment, true, th.fg, ben::String("sheet:close")))), ui__Card(static_cast<int64_t>(12LL), static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(10LL), th.accent_soft, th.accent, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Set it all up in the browser (easiest)"), static_cast<int64_t>(13LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__WrapLabel(ben::String("Almanac opens Google's own sign-in page for Gmail, Google Calendar and Contacts using OAuth 2.0 PKCE."), static_cast<int64_t>(12LL), false, th.secondary))), ui__Spacer(static_cast<int64_t>(1LL)), ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(32LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Button(ben::String("Try Sample Data"), static_cast<int64_t>(132LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(14LL), static_cast<int64_t>(12LL), true, false, true, true, th.segment, true, th.fg, ben::String("welcome:sample")), ui__Spacer(static_cast<int64_t>(1LL)), ui__Button(ben::String("Close"), static_cast<int64_t>(80LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(14LL), static_cast<int64_t>(12LL), true, true, true, true, th.accent_fill, true, th.accent_ink, ben::String("sheet:close"))))));
}

El ui_dialogs__SimpleInfoSheet(const ben::String& title, const ben::String& body, const AlmanacTheme& th) {
  BEN_TRACE_FN("ui_dialogs__SimpleInfoSheet", "src/ui_dialogs.ben", 262);
  BEN_TRACE_LINE(263);
  return ui__Card(static_cast<int64_t>(18LL), static_cast<int64_t>(12LL), static_cast<int64_t>(440LL), static_cast<int64_t>(230LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), th.glass_bg, th.glass_border, ben::String(""), ben::make_arr_or_tup(ui__Label(title, static_cast<int64_t>(16LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__WrapLabel(body, static_cast<int64_t>(13LL), false, th.secondary), ui__Spacer(static_cast<int64_t>(1LL)), ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(32LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Spacer(static_cast<int64_t>(1LL)), ui__Button(ben::String("Close"), static_cast<int64_t>(80LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(14LL), static_cast<int64_t>(12LL), true, true, true, true, th.accent_fill, true, th.accent_ink, ben::String("sheet:close"))))));
}

El ui_dialogs___menu_item(const ben::String& label, bool checked, const ben::String& action, const AlmanacTheme& th) {
  BEN_TRACE_FN("ui_dialogs___menu_item", "src/ui_dialogs.ben", 273);
  BEN_TRACE_LINE(274);
  auto txt = (ben::String("  ") + ben::to_str(label));
  BEN_TRACE_LINE(275);
  if (checked) {
    txt = (ben::String("✓ ") + ben::to_str(label));
  }
  BEN_TRACE_LINE(277);
  return ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(6LL), static_cast<int64_t>(26LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(7LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, action, [&]() { auto _v0 = ui__Label(txt, static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.fg, action); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
}

El ui_dialogs__AppMenu(const AlmanacController& ctl, int64_t win_w) {
  BEN_TRACE_FN("ui_dialogs__AppMenu", "src/ui_dialogs.ben", 281);
  BEN_TRACE_LINE(282);
  (void)(win_w);
  BEN_TRACE_LINE(283);
  auto th = ui_theme__theme_for_mode(ctl.appearance);
  BEN_TRACE_LINE(284);
  auto sb_lbl = ben::String("Show Sidebar");
  BEN_TRACE_LINE(285);
  if (ctl.sidebar_shown) {
    sb_lbl = ben::String("Hide Sidebar");
  }
  BEN_TRACE_LINE(287);
  auto dark_chk = (ctl.appearance == ben::String("dark"));
  BEN_TRACE_LINE(288);
  auto m_bg = ui__rgba(static_cast<int64_t>(248LL), static_cast<int64_t>(249LL), static_cast<int64_t>(252LL), static_cast<int64_t>(252LL));
  BEN_TRACE_LINE(289);
  auto m_bdr = ui__rgba(static_cast<int64_t>(195LL), static_cast<int64_t>(198LL), static_cast<int64_t>(208LL), static_cast<int64_t>(245LL));
  BEN_TRACE_LINE(290);
  if (th.dark) {
    m_bg = ui__rgba(static_cast<int64_t>(32LL), static_cast<int64_t>(34LL), static_cast<int64_t>(40LL), static_cast<int64_t>(250LL));
    m_bdr = ui__rgba(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(64LL));
  }
  BEN_TRACE_LINE(293);
  auto panel = ui__Card(static_cast<int64_t>(8LL), static_cast<int64_t>(2LL), static_cast<int64_t>(232LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(12LL), m_bg, m_bdr, ben::String(""), ben::make_arr_or_tup(ui_dialogs___menu_item(ben::String("New Message"), false, ben::String("compose:open"), th), ui_dialogs___menu_item(ben::String("New Event"), false, ben::String("event:new"), th), ui_dialogs___menu_item(ben::String("New Contact"), false, ben::String("contact:new"), th), ui__Divider(), ui_dialogs___menu_item(ben::String("Mail"), (ctl.section == ben::String("mail")), ben::String("nav:mail"), th), ui_dialogs___menu_item(ben::String("Calendar"), (ctl.section == ben::String("calendar")), ben::String("nav:calendar"), th), ui_dialogs___menu_item(ben::String("Contacts"), (ctl.section == ben::String("contacts")), ben::String("nav:contacts"), th), ui_dialogs___menu_item(ben::String("Welcome Guide"), (ctl.section == ben::String("welcome")), ben::String("nav:welcome"), th), ui__Divider(), ui_dialogs___menu_item(sb_lbl, ctl.sidebar_shown, ben::String("sidebar:toggle"), th), ui_dialogs___menu_item(ben::String("Dark Appearance"), dark_chk, ben::String("theme:toggle"), th), ui_dialogs___menu_item(ben::String("Classic Mail Layout"), ctl.classic_layout, ben::String("layout:toggle"), th), ui__Divider(), ui_dialogs___menu_item(ben::String("Accounts & Import…"), false, ben::String("sheet:open:sources"), th), ui_dialogs___menu_item(ben::String("Settings…"), false, ben::String("sheet:open:settings"), th), ui_dialogs___menu_item(ben::String("Quit Almanac"), false, ben::String("window:close"), th)));
  BEN_TRACE_LINE(311);
  return ui__Popup(static_cast<int64_t>(10LL), static_cast<int64_t>(52LL), static_cast<int64_t>(232LL), ben::String("menu:close"), [&]() { auto _v0 = ben::move(panel); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
}

