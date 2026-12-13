#include "ben_common.hpp"

El ui_mail_view___SidebarItem(const ben::String& label, const ben::String& icon, int64_t count, bool active, const ben::String& action, const AlmanacTheme& th, const Color& dot_color, bool has_dot, bool show_icon) {
  BEN_TRACE_FN("ui_mail_view___SidebarItem", "src/ui_mail_view.ben", 8);
  BEN_TRACE_LINE(9);
  auto bg = ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(10);
  auto has_bg = false;
  BEN_TRACE_LINE(11);
  if (active) {
    bg = th.sidebar_selected;
    has_bg = true;
  }
  BEN_TRACE_LINE(14);
  ben::Array<El> row_kids;
  BEN_TRACE_LINE(15);
  if (has_dot) {
    row_kids.push_back(ui__Button(ben::String(" "), static_cast<int64_t>(10LL), static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(5LL), static_cast<int64_t>(0LL), true, false, true, true, dot_color, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, action));
  } else {
    if (show_icon) {
      auto ico_fg = th.secondary;
      if (active) {
        ico_fg = th.accent;
      }
      row_kids.push_back(ui__Icon(icon, static_cast<int64_t>(16LL), static_cast<int64_t>(16LL), ico_fg, action));
    } else {
      row_kids.push_back(ui__Label(ben::String(" "), static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(16LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("")));
    }
  }
  BEN_TRACE_LINE(24);
  row_kids.push_back(ui__Label(label, static_cast<int64_t>(13LL), active, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.fg, action));
  BEN_TRACE_LINE(25);
  if ((count > static_cast<int64_t>(0LL))) {
    row_kids.push_back(ui__Label(ben::to_str(count), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(24LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), th.secondary, action));
  }
  BEN_TRACE_LINE(27);
  return ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(6LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(8LL), has_bg, bg, action, row_kids);
}

El ui_mail_view___SearchBox(const ben::String& query_txt, bool focused, const AlmanacTheme& th) {
  BEN_TRACE_FN("ui_mail_view___SearchBox", "src/ui_mail_view.ben", 29);
  BEN_TRACE_LINE(30);
  return ui__TextField(query_txt, ben::String("Search"), focused, static_cast<int64_t>(200LL), ben::String("focus:search"), ben::String(""), static_cast<int64_t>(0LL));
}

El ui_mail_view___mail_sidebar(const AlmanacController& ctl, const AlmanacTheme& th) {
  BEN_TRACE_FN("ui_mail_view___mail_sidebar", "src/ui_mail_view.ben", 32);
  BEN_TRACE_LINE(33);
  auto si = (ctl.active_sheet.empty() && ctl.open_menu.empty());
  BEN_TRACE_LINE(34);
  ben::Array<El> kids;
  BEN_TRACE_LINE(35);
  kids.push_back(ui__Label(ben::String("Favorites"), static_cast<int64_t>(11LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.tertiary, ben::String("")));
  BEN_TRACE_LINE(36);
  kids.push_back(ui_mail_view___SidebarItem(ben::String("Inbox"), ben::String("mail-unread-symbolic"), controller__folder_count(ctl, ben::String("local/inbox")), (ctl.selected_folder == ben::String("local/inbox")), ben::String("folder:local/inbox"), th, ui__rgb(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)), false, si));
  BEN_TRACE_LINE(37);
  kids.push_back(ui_mail_view___SidebarItem(ben::String("VIPs"), ben::String("draw-star-symbolic"), controller__folder_count(ctl, ben::String("smart:vip")), (ctl.selected_folder == ben::String("smart:vip")), ben::String("folder:smart:vip"), th, ui__rgb(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)), false, si));
  BEN_TRACE_LINE(38);
  kids.push_back(ui_mail_view___SidebarItem(ben::String("Flagged"), ben::String("flag-symbolic"), controller__folder_count(ctl, ben::String("smart:flagged")), (ctl.selected_folder == ben::String("smart:flagged")), ben::String("folder:smart:flagged"), th, ui__rgb(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)), false, si));
  BEN_TRACE_LINE(39);
  kids.push_back(ui_mail_view___SidebarItem(ben::String("Red"), ben::String("flag-symbolic"), controller__folder_count(ctl, ben::String("smart:flag_red")), (ctl.selected_folder == ben::String("smart:flag_red")), ben::String("folder:smart:flag_red"), th, ui__rgb(static_cast<int64_t>(255LL), static_cast<int64_t>(59LL), static_cast<int64_t>(48LL)), true, si));
  BEN_TRACE_LINE(40);
  kids.push_back(ui_mail_view___SidebarItem(ben::String("Blue"), ben::String("flag-symbolic"), controller__folder_count(ctl, ben::String("smart:flag_blue")), (ctl.selected_folder == ben::String("smart:flag_blue")), ben::String("folder:smart:flag_blue"), th, ui__rgb(static_cast<int64_t>(0LL), static_cast<int64_t>(122LL), static_cast<int64_t>(255LL)), true, si));
  BEN_TRACE_LINE(41);
  kids.push_back(ui_mail_view___SidebarItem(ben::String("Drafts"), ben::String("document-edit-symbolic"), controller__folder_count(ctl, ben::String("local/drafts")), (ctl.selected_folder == ben::String("local/drafts")), ben::String("folder:local/drafts"), th, ui__rgb(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)), false, si));
  BEN_TRACE_LINE(42);
  kids.push_back(ui_mail_view___SidebarItem(ben::String("Sent"), ben::String("mail-send-symbolic"), controller__folder_count(ctl, ben::String("local/sent")), (ctl.selected_folder == ben::String("local/sent")), ben::String("folder:local/sent"), th, ui__rgb(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)), false, si));
  BEN_TRACE_LINE(43);
  kids.push_back(ui_mail_view___SidebarItem(ben::String("Junk"), ben::String("mail-mark-junk-symbolic"), controller__folder_count(ctl, ben::String("local/junk")), (ctl.selected_folder == ben::String("local/junk")), ben::String("folder:local/junk"), th, ui__rgb(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)), false, si));
  BEN_TRACE_LINE(44);
  kids.push_back(ui_mail_view___SidebarItem(ben::String("Trash"), ben::String("edit-delete-symbolic"), controller__folder_count(ctl, ben::String("local/trash")), (ctl.selected_folder == ben::String("local/trash")), ben::String("folder:local/trash"), th, ui__rgb(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)), false, si));
  BEN_TRACE_LINE(45);
  kids.push_back(ui_mail_view___SidebarItem(ben::String("Archive"), ben::String("archive-insert-symbolic"), controller__folder_count(ctl, ben::String("local/archive")), (ctl.selected_folder == ben::String("local/archive")), ben::String("folder:local/archive"), th, ui__rgb(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)), false, si));
  BEN_TRACE_LINE(47);
  kids.push_back(ui__Row(static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Smart Mailboxes"), static_cast<int64_t>(11LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.tertiary, ben::String("")), ui__Button(ben::String("+"), static_cast<int64_t>(20LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(10LL), static_cast<int64_t>(13LL), true, false, true, true, ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)), true, th.secondary, ben::String("sheet:open:smart_mailbox")))));
  BEN_TRACE_LINE(52);
  kids.push_back(ui__Label(ben::String("On My Computer"), static_cast<int64_t>(11LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.tertiary, ben::String("")));
  BEN_TRACE_LINE(53);
  { auto __ben_iter = ctl.db.folders;
  for (const auto& f : __ben_iter) {
    auto ico = ben::String("mail-unread-symbolic");
    if ((f.kind == ben::String("drafts"))) {
      ico = ben::String("document-edit-symbolic");
    } else {
      if ((f.kind == ben::String("sent"))) {
        ico = ben::String("mail-send-symbolic");
      } else {
        if ((f.kind == ben::String("junk"))) {
          ico = ben::String("mail-mark-junk-symbolic");
        } else {
          if ((f.kind == ben::String("trash"))) {
            ico = ben::String("edit-delete-symbolic");
          } else {
            if ((f.kind == ben::String("archive"))) {
              ico = ben::String("archive-insert-symbolic");
            }
          }
        }
      }
    }
    kids.push_back(ui_mail_view___SidebarItem(f.name, ico, controller__folder_count(ctl, f.id), (ctl.selected_folder == f.id), (ben::String("folder:") + ben::to_str(f.id)), th, ui__rgb(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)), false, si));
  } }
  BEN_TRACE_LINE(67);
  return ui__Column(static_cast<int64_t>(3LL), static_cast<int64_t>(10LL), static_cast<int64_t>(204LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), true, th.sidebar, kids);
}

El ui_mail_view___msg_list_row(const MailMessage& m, bool selected, bool compact, const AlmanacTheme& th, bool show_icons) {
  BEN_TRACE_FN("ui_mail_view___msg_list_row", "src/ui_mail_view.ben", 69);
  BEN_TRACE_LINE(70);
  auto act = (ben::String("msg:select:") + ben::to_str(m.id));
  BEN_TRACE_LINE(71);
  auto row_bg = th.window;
  BEN_TRACE_LINE(72);
  auto sender_fg = th.fg;
  BEN_TRACE_LINE(73);
  auto subj_fg = th.fg;
  BEN_TRACE_LINE(74);
  auto body_fg = th.secondary;
  BEN_TRACE_LINE(75);
  auto meta_fg = th.tertiary;
  BEN_TRACE_LINE(76);
  if (selected) {
    row_bg = th.accent_fill;
    sender_fg = ui__rgb(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL));
    subj_fg = ui__rgb(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL));
    body_fg = ui__rgba(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(225LL));
    meta_fg = ui__rgba(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(220LL));
  }
  BEN_TRACE_LINE(83);
  auto dot_el = ui__Spacer(static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(84);
  if ((!m.is_read)) {
    auto dot_col = th.accent_fill;
    if (selected) {
      dot_col = ui__rgb(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL));
    }
    dot_el = ui__Button(ben::String(" "), static_cast<int64_t>(8LL), static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, false, true, true, dot_col, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, act);
  } else {
    dot_el = ui__Label(ben::String(" "), static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(8LL), static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, act);
  }
  BEN_TRACE_LINE(92);
  ben::Array<El> top_kids = ben::make_arr_or_tup(ben::move(dot_el), ui__Label(m.from_name, static_cast<int64_t>(13LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(17LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), sender_fg, act));
  BEN_TRACE_LINE(96);
  if ((show_icons && (!m.attachments.empty()))) {
    top_kids.push_back(ui__Icon(ben::String("mail-attachment-symbolic"), static_cast<int64_t>(13LL), static_cast<int64_t>(13LL), meta_fg, act));
  }
  BEN_TRACE_LINE(98);
  if ((show_icons && m.flagged)) {
    auto f_col = th.orange;
    if (selected) {
      f_col = ui__rgb(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL));
    }
    top_kids.push_back(ui__Icon(ben::String("flag-symbolic"), static_cast<int64_t>(13LL), static_cast<int64_t>(13LL), f_col, act));
  }
  BEN_TRACE_LINE(103);
  top_kids.push_back(ui__Label(m.date_label, static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(58LL), static_cast<int64_t>(15LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), meta_fg, act));
  BEN_TRACE_LINE(105);
  auto snip = query__body_snippet(m.body, static_cast<int64_t>(76LL));
  BEN_TRACE_LINE(106);
  ben::Array<El> col_kids = ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), top_kids), ui__Label(m.subject, static_cast<int64_t>(12LL), (!m.is_read), false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), subj_fg, act));
  BEN_TRACE_LINE(110);
  if ((!compact)) {
    col_kids.push_back(ui__Label(snip, static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(15LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), body_fg, act));
  }
  BEN_TRACE_LINE(113);
  auto h = static_cast<int64_t>(74LL);
  BEN_TRACE_LINE(114);
  if (compact) {
    h = static_cast<int64_t>(52LL);
  }
  BEN_TRACE_LINE(116);
  auto card_bdr = th.border_soft;
  BEN_TRACE_LINE(117);
  if (selected) {
    card_bdr = th.accent_fill;
  }
  BEN_TRACE_LINE(119);
  return ui__Card(static_cast<int64_t>(10LL), static_cast<int64_t>(3LL), static_cast<int64_t>(0LL), h, static_cast<int64_t>(0LL), static_cast<int64_t>(8LL), row_bg, card_bdr, act, col_kids);
}

El ui_mail_view___refresh_btn(bool show_ico, const AlmanacTheme& th) {
  BEN_TRACE_FN("ui_mail_view___refresh_btn", "src/ui_mail_view.ben", 121);
  BEN_TRACE_LINE(122);
  if (show_ico) {
    return ui__Icon(ben::String("view-refresh-symbolic"), static_cast<int64_t>(18LL), static_cast<int64_t>(18LL), th.secondary, ben::String("mail:refresh"));
  }
  BEN_TRACE_LINE(124);
  return ui__Label(ben::String("↻"), static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(18LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.secondary, ben::String("mail:refresh"));
}

El ui_mail_view___mail_list_pane(const AlmanacController& ctl, const ben::Array<MailMessage>& msgs, const AlmanacTheme& th, int64_t scroll_y) {
  BEN_TRACE_FN("ui_mail_view___mail_list_pane", "src/ui_mail_view.ben", 126);
  BEN_TRACE_LINE(127);
  auto conv_lbl = ben::String("Conversations: Off");
  BEN_TRACE_LINE(128);
  if (ctl.conversations) {
    conv_lbl = ben::String("Conversations: On");
  }
  BEN_TRACE_LINE(130);
  auto si = ctl.active_sheet.empty();
  BEN_TRACE_LINE(131);
  auto hdr = ui__Row(static_cast<int64_t>(6LL), static_cast<int64_t>(8LL), static_cast<int64_t>(34LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), true, th.window, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Sorted by Date ▾"), static_cast<int64_t>(12LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.secondary, ben::String("")), ui_mail_view___refresh_btn(si, th), ui__Button(conv_lbl, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(8LL), static_cast<int64_t>(11LL), static_cast<int64_t>(11LL), true, false, true, true, th.accent_soft, true, th.accent, ben::String("conv:toggle"))));
  BEN_TRACE_LINE(137);
  ben::Array<El> rows_el;
  BEN_TRACE_LINE(138);
  { auto __ben_iter = msgs;
  for (const auto& m : __ben_iter) {
    rows_el.push_back(ui_mail_view___msg_list_row(m, (m.id == ctl.selected_msg_id), ctl.db.settings.compact_list, th, si));
  } }
  BEN_TRACE_LINE(141);
  if (rows_el.empty()) {
    rows_el.push_back(ui__Column(static_cast<int64_t>(8LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Label(ben::String("No Messages"), static_cast<int64_t>(15LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), th.secondary, ben::String("")), ui__Label(ben::String("This mailbox is empty or filtered."), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), th.tertiary, ben::String("")))));
  }
  BEN_TRACE_LINE(147);
  auto list_w = static_cast<int64_t>(310LL);
  BEN_TRACE_LINE(148);
  if (ctl.classic_layout) {
    list_w = static_cast<int64_t>(900LL);
  }
  BEN_TRACE_LINE(150);
  return ui__Column(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), list_w, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), true, th.window, ben::make_arr_or_tup(ben::move(hdr), ui__Divider(), ui__Scroll(scroll_y, static_cast<int64_t>(6LL), static_cast<int64_t>(4LL), static_cast<int64_t>(1LL), rows_el)));
}

El ui_mail_view__render_message_page(const MailMessage& m, const AlmanacTheme& th, int64_t scroll_y, bool show_popout, bool show_icons) {
  BEN_TRACE_FN("ui_mail_view__render_message_page", "src/ui_mail_view.ben", 156);
  BEN_TRACE_LINE(157);
  auto init = query__initials(m.from_name);
  BEN_TRACE_LINE(158);
  auto av_col = ui__rgb(static_cast<int64_t>(100LL), static_cast<int64_t>(130LL), static_cast<int64_t>(220LL));
  BEN_TRACE_LINE(160);
  ben::Array<El> act_btns;
  BEN_TRACE_LINE(161);
  if (show_icons) {
    act_btns = ben::make_arr_or_tup(ui__Button(ben::String("@icon:mail-reply-sender-symbolic"), static_cast<int64_t>(30LL), static_cast<int64_t>(28LL), static_cast<int64_t>(4LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), true, false, true, true, th.card, true, th.fg, ben::String("msg:reply")), ui__Button(ben::String("@icon:mail-reply-all-symbolic"), static_cast<int64_t>(30LL), static_cast<int64_t>(28LL), static_cast<int64_t>(4LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), true, false, true, true, th.card, true, th.fg, ben::String("msg:reply_all")), ui__Button(ben::String("@icon:mail-forward-symbolic"), static_cast<int64_t>(30LL), static_cast<int64_t>(28LL), static_cast<int64_t>(4LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), true, false, true, true, th.card, true, th.fg, ben::String("msg:forward")), ui__Button(ben::String("@icon:edit-delete-symbolic"), static_cast<int64_t>(30LL), static_cast<int64_t>(28LL), static_cast<int64_t>(4LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), true, false, true, true, th.card, true, th.fg, ben::String("msg:trash")));
  }
  BEN_TRACE_LINE(168);
  if (show_popout) {
    act_btns.push_back(ui__Button(ben::String("Pop Out"), static_cast<int64_t>(64LL), static_cast<int64_t>(28LL), static_cast<int64_t>(8LL), static_cast<int64_t>(14LL), static_cast<int64_t>(11LL), true, false, true, true, th.card, true, th.secondary, (ben::String("msg:open_win:") + ben::to_str(m.id))));
  }
  BEN_TRACE_LINE(171);
  auto hdr_card = ui__Row(static_cast<int64_t>(12LL), static_cast<int64_t>(0LL), static_cast<int64_t>(52LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Button(init, static_cast<int64_t>(42LL), static_cast<int64_t>(42LL), static_cast<int64_t>(0LL), static_cast<int64_t>(21LL), static_cast<int64_t>(15LL), true, false, true, true, av_col, true, ui__rgb(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL)), ben::String("")), ui__Column(static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Label(m.from_name, static_cast<int64_t>(14LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Label(m.date_label, static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.secondary, ben::String("")), ui__Label((ben::String("To: ") + ben::to_str(m.to)), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.secondary, ben::String("")))), ui__Row(static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), act_btns)));
  BEN_TRACE_LINE(181);
  ben::Array<El> body_kids = ben::make_arr_or_tup(ui__Label(m.subject, static_cast<int64_t>(20LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ben::move(hdr_card), ui__Divider());
  BEN_TRACE_LINE(187);
  if ((!m.invite.empty())) {
    auto parts = ben::str_split(m.invite, ben::String("|"));
    auto ev_name = ben::String("Meeting Invitation");
    auto ev_meta = ben::String("");
    if ((__ben_field_or_len(parts) >= static_cast<int64_t>(3LL))) {
      ev_name = ben::get_idx<0>(parts);
      ev_meta = (ben::to_str(ben::get_idx<1>(parts)) + ben::String(" · ") + ben::to_str(ben::get_idx<2>(parts)));
    }
    body_kids.push_back(ui__Card(static_cast<int64_t>(12LL), static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(12LL), th.accent_soft, th.accent, ben::String(""), [&]() { auto _v0 = ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(34LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Icon(ben::String("view-pim-calendar-symbolic"), static_cast<int64_t>(20LL), static_cast<int64_t>(20LL), th.accent, ben::String("")), ui__Column(static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Label(ev_name, static_cast<int64_t>(14LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Label(ev_meta, static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.secondary, ben::String("")))), ui__Button(ben::String("Accept"), static_cast<int64_t>(72LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(14LL), static_cast<int64_t>(12LL), true, true, true, true, th.accent_fill, true, th.accent_ink, ben::String("nav:calendar")), ui__Button(ben::String("Maybe"), static_cast<int64_t>(68LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(14LL), static_cast<int64_t>(12LL), true, false, true, true, th.card, true, th.fg, ben::String("toast:dismiss")), ui__Button(ben::String("Decline"), static_cast<int64_t>(68LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(14LL), static_cast<int64_t>(12LL), true, false, true, true, th.card, true, th.red, ben::String("toast:dismiss")))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()));
  }
  BEN_TRACE_LINE(207);
  if (((!m.html.empty()) && ben::contains_any(m.subject, ben::String("Garden Club")))) {
    body_kids.push_back(ui__Card(static_cast<int64_t>(18LL), static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(12LL), ui__rgb(static_cast<int64_t>(28LL), static_cast<int64_t>(34LL), static_cast<int64_t>(72LL)), th.border, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Garden Club · Spring"), static_cast<int64_t>(24LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(32LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ui__rgb(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL)), ben::String("")), ui__Label(ben::String("Plant swap, workshops and a tomato contest."), static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ui__rgb(static_cast<int64_t>(220LL), static_cast<int64_t>(225LL), static_cast<int64_t>(245LL)), ben::String("")), ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Card(static_cast<int64_t>(12LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), static_cast<int64_t>(8LL), th.card, th.border_soft, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Plant swap"), static_cast<int64_t>(13LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__WrapLabel(ben::String("Saturday 10-2 at the community hall. Bring cuttings and seeds."), static_cast<int64_t>(12LL), false, th.secondary))), ui__Card(static_cast<int64_t>(12LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), static_cast<int64_t>(8LL), th.card, th.border_soft, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Workshops"), static_cast<int64_t>(13LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__WrapLabel(ben::String("Composting basics and spring pruning, every Tuesday evening."), static_cast<int64_t>(12LL), false, th.secondary))))), ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(34LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Button(ben::String("Sign up"), static_cast<int64_t>(96LL), static_cast<int64_t>(30LL), static_cast<int64_t>(14LL), static_cast<int64_t>(15LL), static_cast<int64_t>(12LL), true, false, true, true, ui__rgb(static_cast<int64_t>(232LL), static_cast<int64_t>(69LL), static_cast<int64_t>(60LL)), true, ui__rgb(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL)), ben::String("toast:dismiss")), ui__Spacer(static_cast<int64_t>(1LL)))))));
  } else {
    { auto __ben_iter = ben::str_split(m.body, ben::String("\n"));
    for (const auto& para : __ben_iter) {
      if (para.trim().empty()) {
        body_kids.push_back(ui__Label(ben::String(" "), static_cast<int64_t>(8LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")));
      } else {
        body_kids.push_back(ui__WrapLabel(para, static_cast<int64_t>(14LL), false, th.fg));
      }
    } }
  }
  BEN_TRACE_LINE(233);
  if ((!m.attachments.empty())) {
    body_kids.push_back(ui__Label((ben::String("Attachments (") + ben::to_str(__ben_field_or_len(m.attachments)) + ben::String(")")), static_cast<int64_t>(12LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.secondary, ben::String("")));
    ben::Array<El> att_row;
    { auto __ben_iter = m.attachments;
    for (const auto& a : __ben_iter) {
      ben::Array<El> chip_kids;
      if (show_icons) {
        chip_kids.push_back(ui__Icon(ben::String("mail-attachment-symbolic"), static_cast<int64_t>(14LL), static_cast<int64_t>(14LL), th.accent, ben::String("")));
      }
      chip_kids.push_back(ui__Label(a, static_cast<int64_t>(12LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")));
      att_row.push_back(ui__Card(static_cast<int64_t>(8LL), static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(34LL), static_cast<int64_t>(0LL), static_cast<int64_t>(8LL), th.card, th.border_soft, ben::String(""), [&]() { auto _v0 = ui__Row(static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), chip_kids); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()));
    } }
    att_row.push_back(ui__Spacer(static_cast<int64_t>(1LL)));
    body_kids.push_back(ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(38LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), att_row));
  }
  BEN_TRACE_LINE(247);
  return ui__Scroll(scroll_y, static_cast<int64_t>(22LL), static_cast<int64_t>(14LL), static_cast<int64_t>(1LL), body_kids);
}

El ui_mail_view__MessagePage(const MailMessage& m, const AlmanacTheme& th, int64_t scroll_y, bool show_popout) {
  BEN_TRACE_FN("ui_mail_view__MessagePage", "src/ui_mail_view.ben", 249);
  BEN_TRACE_LINE(250);
  return ui_mail_view__render_message_page(m, th, scroll_y, show_popout, true);
}

El ui_mail_view__MessageWindow(const AlmanacController& ctl, const AlmanacTheme& th) {
  BEN_TRACE_FN("ui_mail_view__MessageWindow", "src/ui_mail_view.ben", 252);
  BEN_TRACE_LINE(253);
  ben::Option<MailMessage> target_msg = ben::None;
  BEN_TRACE_LINE(254);
  { auto __ben_iter = ctl.db.messages;
  for (const auto& m : __ben_iter) {
    if ((m.id == ctl.detached_msg_id)) {
      target_msg = ben::some(m);
      break;
    }
  } }
  BEN_TRACE_LINE(258);
  if (target_msg.is_none()) {
    target_msg = controller__current_message(ctl);
  }
  BEN_TRACE_LINE(260);
  ben::Array<El> inner = ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Message Window"), static_cast<int64_t>(15LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Button(ben::String("Close"), static_cast<int64_t>(72LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(14LL), static_cast<int64_t>(12LL), true, false, true, true, th.segment, true, th.fg, ben::String("sheet:close")))), ui__Divider());
  BEN_TRACE_LINE(267);
  if (target_msg.is_some()) {
    inner.push_back(ui_mail_view__render_message_page(target_msg.unwrap(), th, static_cast<int64_t>(0LL), false, true));
  }
  BEN_TRACE_LINE(269);
  return ui__Card(static_cast<int64_t>(16LL), static_cast<int64_t>(10LL), static_cast<int64_t>(680LL), static_cast<int64_t>(500LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), th.glass_bg, th.glass_border, ben::String(""), inner);
}

El ui_mail_view__MailView(const AlmanacController& ctl, const AlmanacTheme& th, int64_t scroll_y) {
  BEN_TRACE_FN("ui_mail_view__MailView", "src/ui_mail_view.ben", 271);
  BEN_TRACE_LINE(272);
  auto msgs = controller__visible_messages(ctl);
  BEN_TRACE_LINE(273);
  ben::Array<El> row_kids;
  BEN_TRACE_LINE(274);
  if (ctl.sidebar_shown) {
    row_kids.push_back(ui_mail_view___mail_sidebar(ctl, th));
    row_kids.push_back(ui__Divider());
  }
  BEN_TRACE_LINE(277);
  row_kids.push_back(ui_mail_view___mail_list_pane(ctl, msgs, th, scroll_y));
  BEN_TRACE_LINE(278);
  if ((!ctl.classic_layout)) {
    row_kids.push_back(ui__Divider());
    auto cur = controller__current_message(ctl);
    if (cur.is_some()) {
      row_kids.push_back(ui__Column(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), true, th.window, [&]() { auto _v0 = ui_mail_view__render_message_page(cur.unwrap(), th, static_cast<int64_t>(0LL), true, ctl.active_sheet.empty()); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()));
    } else {
      row_kids.push_back(ui__Column(static_cast<int64_t>(8LL), static_cast<int64_t>(40LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), true, th.window, ben::make_arr_or_tup(ui__Spacer(static_cast<int64_t>(1LL)), ui__Label(ben::String("No Message Selected"), static_cast<int64_t>(18LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), th.secondary, ben::String("")), ui__Label(ben::String("Select a conversation from the list or press Compose."), static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), th.tertiary, ben::String("")), ui__Spacer(static_cast<int64_t>(1LL)))));
    }
  }
  BEN_TRACE_LINE(292);
  return ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), true, th.window, ben::String(""), row_kids);
}

