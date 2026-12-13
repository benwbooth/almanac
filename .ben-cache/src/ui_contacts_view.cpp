#include "ben_common.hpp"

El ui_contacts_view__Avatar(const ben::String& initials_txt, int64_t r, int64_t g, int64_t b, int64_t sz) {
  BEN_TRACE_FN("ui_contacts_view__Avatar", "src/ui_contacts_view.ben", 8);
  BEN_TRACE_LINE(9);
  return ui__Button(initials_txt, sz, sz, static_cast<int64_t>(0LL), (sz / static_cast<int64_t>(2LL)), (sz / static_cast<int64_t>(3LL)), true, false, true, true, ui__rgb(r, g, b), true, ui__rgb(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL)), ben::String(""));
}

int64_t ui_contacts_view___group_count(const AlmanacController& ctl, const ben::String& grp_id) {
  BEN_TRACE_FN("ui_contacts_view___group_count", "src/ui_contacts_view.ben", 11);
  BEN_TRACE_LINE(12);
  if ((grp_id == ben::String("all"))) {
    return __ben_field_or_len(ctl.db.contacts);
  }
  BEN_TRACE_LINE(14);
  int64_t cnt = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(15);
  { auto __ben_iter = ctl.db.contacts;
  for (const auto& c : __ben_iter) {
    { auto __ben_iter = c.groups;
    for (const auto& g : __ben_iter) {
      if ((g == grp_id)) {
        cnt += static_cast<int64_t>(1LL);
        break;
      }
    } }
  } }
  BEN_TRACE_LINE(20);
  return cnt;
}

El ui_contacts_view___contacts_sidebar(const AlmanacController& ctl, const AlmanacTheme& th) {
  BEN_TRACE_FN("ui_contacts_view___contacts_sidebar", "src/ui_contacts_view.ben", 22);
  BEN_TRACE_LINE(23);
  ben::Array<El> kids = [&]() { auto _v0 = ui__Label(ben::String("Contacts"), static_cast<int64_t>(11LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.tertiary, ben::String("")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }();
  BEN_TRACE_LINE(26);
  auto all_sel = (ctl.selected_group == ben::String("all"));
  BEN_TRACE_LINE(27);
  auto all_bg = ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(28);
  if (all_sel) {
    all_bg = th.sidebar_selected;
  }
  BEN_TRACE_LINE(30);
  kids.push_back(ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(6LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(8LL), all_sel, all_bg, ben::String("group:select:all"), ben::make_arr_or_tup(ui__Icon(ben::String("view-pim-contacts-symbolic"), static_cast<int64_t>(16LL), static_cast<int64_t>(16LL), ui_contacts_view__if_sel_fg(all_sel, th), ben::String("group:select:all")), ui__Label(ben::String("All Contacts"), static_cast<int64_t>(13LL), all_sel, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.fg, ben::String("group:select:all")), ui__Label(ben::to_str(ui_contacts_view___group_count(ctl, ben::String("all"))), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(24LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), th.secondary, ben::String("group:select:all")))));
  BEN_TRACE_LINE(36);
  { auto __ben_iter = ctl.db.groups;
  for (const auto& grp : __ben_iter) {
    auto sel = (ctl.selected_group == grp.id);
    auto g_bg = ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
    if (sel) {
      g_bg = th.sidebar_selected;
    }
    auto act = (ben::String("group:select:") + ben::to_str(grp.id));
    kids.push_back(ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(6LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(8LL), sel, g_bg, act, ben::make_arr_or_tup(ui__Icon(ben::String("view-pim-contacts-symbolic"), static_cast<int64_t>(16LL), static_cast<int64_t>(16LL), ui_contacts_view__if_sel_fg(sel, th), act), ui__Label(grp.name, static_cast<int64_t>(13LL), sel, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.fg, act), ui__Label(ben::to_str(ui_contacts_view___group_count(ctl, grp.id)), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(24LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), th.secondary, act))));
  } }
  BEN_TRACE_LINE(48);
  kids.push_back(ui__Spacer(static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(49);
  kids.push_back(ui__Divider());
  BEN_TRACE_LINE(50);
  kids.push_back(ui__Button(ben::String("+ New Group"), static_cast<int64_t>(180LL), static_cast<int64_t>(28LL), static_cast<int64_t>(8LL), static_cast<int64_t>(8LL), static_cast<int64_t>(12LL), true, false, true, true, ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)), true, th.secondary, ben::String("sheet:open:smart_group")));
  BEN_TRACE_LINE(51);
  kids.push_back(ui__Button(ben::String("Find Duplicates…"), static_cast<int64_t>(180LL), static_cast<int64_t>(28LL), static_cast<int64_t>(8LL), static_cast<int64_t>(8LL), static_cast<int64_t>(12LL), true, false, true, true, ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)), true, th.secondary, ben::String("sheet:open:duplicates")));
  BEN_TRACE_LINE(52);
  return ui__Column(static_cast<int64_t>(3LL), static_cast<int64_t>(10LL), static_cast<int64_t>(204LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), true, th.sidebar, kids);
}

Color ui_contacts_view__if_sel_fg(bool sel, const AlmanacTheme& th) {
  BEN_TRACE_FN("ui_contacts_view__if_sel_fg", "src/ui_contacts_view.ben", 54);
  BEN_TRACE_LINE(55);
  if (sel) {
    return th.accent;
  }
  BEN_TRACE_LINE(57);
  return th.secondary;
}

El ui_contacts_view___contacts_list_pane(const AlmanacController& ctl, const ben::Array<Contact>& contacts, const AlmanacTheme& th, int64_t scroll_y) {
  BEN_TRACE_FN("ui_contacts_view___contacts_list_pane", "src/ui_contacts_view.ben", 59);
  BEN_TRACE_LINE(60);
  ben::Array<El> rows;
  BEN_TRACE_LINE(61);
  auto last_letter = ben::String("");
  BEN_TRACE_LINE(62);
  { auto __ben_iter = contacts;
  for (const auto& c : __ben_iter) {
    auto letter = ben::String("?");
    if ((!ben::RsValue::field_or_last(c).empty())) {
      letter = ben::ben_slice(ben::RsValue::field_or_last(c), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL)).to_upper();
    } else {
      if ((!ben::RsValue::field_or_first(c).empty())) {
        letter = ben::ben_slice(ben::RsValue::field_or_first(c), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL)).to_upper();
      }
    }
    if ((letter != last_letter)) {
      last_letter = letter;
      rows.push_back(ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(6LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), [&]() { auto _v0 = ui__Label(letter, static_cast<int64_t>(11LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.tertiary, ben::String("")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()));
    }
    auto sel = (c.id == ctl.selected_contact_id);
    auto rbg = th.window;
    auto rfg = th.fg;
    if (sel) {
      rbg = th.accent_fill;
      rfg = ui__rgb(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL));
    }
    auto act = (ben::String("contact:select:") + ben::to_str(c.id));
    rows.push_back(ui__Row(static_cast<int64_t>(6LL), static_cast<int64_t>(8LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(6LL), sel, rbg, act, ben::make_arr_or_tup(ui__Label((ben::to_str(ben::RsValue::field_or_first(c)) + ben::String(" ")), static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), rfg, act), ui__Label(ben::RsValue::field_or_last(c), static_cast<int64_t>(13LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), rfg, act))));
  } }
  BEN_TRACE_LINE(85);
  return ui__Column(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(250LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), true, th.window, ben::make_arr_or_tup(ui__Scroll(scroll_y, static_cast<int64_t>(4LL), static_cast<int64_t>(1LL), static_cast<int64_t>(1LL), rows), ui__Divider(), ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(6LL), static_cast<int64_t>(26LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), true, th.window, ben::String(""), [&]() { auto _v0 = ui__Label((ben::to_str(__ben_field_or_len(contacts)) + ben::String(" cards")), static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(1LL), th.tertiary, ben::String("")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }())));
}

El ui_contacts_view___contact_action_btn(const ben::String& label, const ben::String& icon, const ben::String& action, const AlmanacTheme& th) {
  BEN_TRACE_FN("ui_contacts_view___contact_action_btn", "src/ui_contacts_view.ben", 93);
  BEN_TRACE_LINE(94);
  return ui__Column(static_cast<int64_t>(3LL), static_cast<int64_t>(0LL), static_cast<int64_t>(58LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Button((ben::String("@icon:") + ben::to_str(icon)), static_cast<int64_t>(52LL), static_cast<int64_t>(34LL), static_cast<int64_t>(6LL), static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), true, false, true, true, th.card, true, th.accent, action), ui__Label(label, static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(52LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), th.accent, action)));
}

El ui_contacts_view___contact_detail_pane(const AlmanacController& ctl, const AlmanacTheme& th) {
  BEN_TRACE_FN("ui_contacts_view___contact_detail_pane", "src/ui_contacts_view.ben", 99);
  BEN_TRACE_LINE(100);
  auto co = controller__current_contact(ctl);
  BEN_TRACE_LINE(101);
  if (co.is_none()) {
    return ui__Column(static_cast<int64_t>(8LL), static_cast<int64_t>(40LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), true, th.window, ben::make_arr_or_tup(ui__Spacer(static_cast<int64_t>(1LL)), ui__Label(ben::String("No Contact Selected"), static_cast<int64_t>(18LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), th.secondary, ben::String("")), ui__Spacer(static_cast<int64_t>(1LL))));
  }
  BEN_TRACE_LINE(107);
  auto c = co.unwrap();
  BEN_TRACE_LINE(108);
  auto init = query__initials((ben::to_str(ben::RsValue::field_or_first(c)) + ben::String(" ") + ben::to_str(ben::RsValue::field_or_last(c))));
  BEN_TRACE_LINE(109);
  auto grp_txt = ben::String("None");
  BEN_TRACE_LINE(110);
  if ((!c.groups.empty())) {
    grp_txt = ben::str_join(c.groups, ben::String(", "));
  }
  BEN_TRACE_LINE(113);
  ben::Array<El> kids = ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(116LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui_contacts_view__Avatar(init, c.r, c.g, c.b, static_cast<int64_t>(72LL)), ui__Column(static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Label((ben::to_str(ben::RsValue::field_or_first(c)) + ben::String(" ") + ben::to_str(ben::RsValue::field_or_last(c))), static_cast<int64_t>(24LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Label(c.company, static_cast<int64_t>(14LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.secondary, ben::String("")), ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(56LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui_contacts_view___contact_action_btn(ben::String("message"), ben::String("mail-message-new-symbolic"), ben::String("contact:mail"), th), ui_contacts_view___contact_action_btn(ben::String("call"), ben::String("call-start-symbolic"), ben::String("toast:dismiss"), th), ui_contacts_view___contact_action_btn(ben::String("mail"), ben::String("mail-unread-symbolic"), ben::String("contact:mail"), th), ui_contacts_view___contact_action_btn(ben::String("share"), ben::String("mail-forward-symbolic"), ben::String("toast:dismiss"), th), ui__Spacer(static_cast<int64_t>(1LL)))))))), ui__Divider(), ui__Row(static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("mobile"), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(90LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), th.tertiary, ben::String("")), ui__Label(c.phone, static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.fg, ben::String("")))), ui__Row(static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("home"), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(90LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), th.tertiary, ben::String("")), ui__Label(c.email, static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.accent, ben::String("contact:mail")))));
  BEN_TRACE_LINE(138);
  if ((!c.address.empty())) {
    auto addr_flat = string__replace(c.address, ben::make_arr_or_tup(ben::String("\n"), ben::String(", ")));
    kids.push_back(ui__Row(static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("address"), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(90LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), th.tertiary, ben::String("")), ui__Label(addr_flat, static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.fg, ben::String("")))));
  }
  BEN_TRACE_LINE(144);
  if ((!c.birthday.empty())) {
    kids.push_back(ui__Row(static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("birthday"), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(90LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), th.tertiary, ben::String("")), ui__Label(c.birthday, static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.fg, ben::String("")))));
  }
  BEN_TRACE_LINE(149);
  kids.push_back(ui__Row(static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("groups"), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(90LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), th.tertiary, ben::String("")), ui__Label(grp_txt, static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.fg, ben::String("")))));
  BEN_TRACE_LINE(153);
  kids.push_back(ui__Spacer(static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(154);
  kids.push_back(ui__Divider());
  BEN_TRACE_LINE(155);
  kids.push_back(ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(34LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Button(ben::String("+"), static_cast<int64_t>(30LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), static_cast<int64_t>(15LL), true, false, true, true, th.card, true, th.fg, ben::String("contact:new")), ui__Button(ben::String("Make This My Card"), static_cast<int64_t>(148LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(14LL), static_cast<int64_t>(12LL), true, false, true, true, th.card, true, th.fg, ben::String("toast:dismiss")), ui__Spacer(static_cast<int64_t>(1LL)), ui__Button(ben::String("Edit"), static_cast<int64_t>(64LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(14LL), static_cast<int64_t>(12LL), true, false, true, true, th.card, true, th.fg, ben::String("toast:dismiss")))));
  BEN_TRACE_LINE(162);
  return ui__Column(static_cast<int64_t>(14LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), true, th.window, kids);
}

El ui_contacts_view__SmartGroupDialog(const AlmanacController& ctl, const AlmanacTheme& th) {
  BEN_TRACE_FN("ui_contacts_view__SmartGroupDialog", "src/ui_contacts_view.ben", 164);
  BEN_TRACE_LINE(165);
  (void)(ctl);
  BEN_TRACE_LINE(166);
  return ui__Card(static_cast<int64_t>(18LL), static_cast<int64_t>(12LL), static_cast<int64_t>(420LL), static_cast<int64_t>(230LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), th.glass_bg, th.glass_border, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("New Smart Group"), static_cast<int64_t>(16LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__WrapLabel(ben::String("Create a dynamic group matching contacts by company, domain, or tag."), static_cast<int64_t>(12LL), false, th.secondary), ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Name:"), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(60LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.secondary, ben::String("")), ui__Card(static_cast<int64_t>(6LL), static_cast<int64_t>(4LL), static_cast<int64_t>(300LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(8LL), th.field, th.border, ben::String(""), [&]() { auto _v0 = ui__Label(ben::String("Northwind Team"), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()))), ui__Spacer(static_cast<int64_t>(1LL)), ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(32LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Spacer(static_cast<int64_t>(1LL)), ui__Button(ben::String("Cancel"), static_cast<int64_t>(80LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(14LL), static_cast<int64_t>(12LL), true, false, true, true, th.segment, true, th.fg, ben::String("sheet:close")), ui__Button(ben::String("Create"), static_cast<int64_t>(80LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(14LL), static_cast<int64_t>(12LL), true, true, true, true, th.accent_fill, true, th.accent_ink, ben::String("sheet:close"))))));
}

El ui_contacts_view__DuplicatesDialog(const AlmanacController& ctl, const AlmanacTheme& th) {
  BEN_TRACE_FN("ui_contacts_view__DuplicatesDialog", "src/ui_contacts_view.ben", 183);
  BEN_TRACE_LINE(184);
  (void)(ctl);
  BEN_TRACE_LINE(185);
  return ui__Card(static_cast<int64_t>(18LL), static_cast<int64_t>(12LL), static_cast<int64_t>(420LL), static_cast<int64_t>(210LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), th.glass_bg, th.glass_border, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Find Duplicates"), static_cast<int64_t>(16LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__WrapLabel((ben::String("Checked ") + ben::to_str(__ben_field_or_len(ctl.db.contacts)) + ben::String(" contact cards. No duplicate names or email addresses found.")), static_cast<int64_t>(13LL), false, th.secondary), ui__Spacer(static_cast<int64_t>(1LL)), ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(32LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Spacer(static_cast<int64_t>(1LL)), ui__Button(ben::String("Done"), static_cast<int64_t>(80LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(14LL), static_cast<int64_t>(12LL), true, true, true, true, th.accent_fill, true, th.accent_ink, ben::String("sheet:close"))))));
}

El ui_contacts_view__ContactsView(const AlmanacController& ctl, const AlmanacTheme& th, int64_t scroll_y) {
  BEN_TRACE_FN("ui_contacts_view__ContactsView", "src/ui_contacts_view.ben", 195);
  BEN_TRACE_LINE(196);
  auto contacts = controller__visible_contacts(ctl);
  BEN_TRACE_LINE(197);
  ben::Array<El> row_kids;
  BEN_TRACE_LINE(198);
  if (ctl.sidebar_shown) {
    row_kids.push_back(ui_contacts_view___contacts_sidebar(ctl, th));
    row_kids.push_back(ui__Divider());
  }
  BEN_TRACE_LINE(201);
  row_kids.push_back(ui_contacts_view___contacts_list_pane(ctl, contacts, th, scroll_y));
  BEN_TRACE_LINE(202);
  row_kids.push_back(ui__Divider());
  BEN_TRACE_LINE(203);
  row_kids.push_back(ui_contacts_view___contact_detail_pane(ctl, th));
  BEN_TRACE_LINE(204);
  return ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), true, th.window, ben::String(""), row_kids);
}

