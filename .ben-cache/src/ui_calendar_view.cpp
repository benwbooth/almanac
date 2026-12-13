#include "ben_common.hpp"

Color ui_calendar_view___cal_color_rgb(const ben::String& cal_id) {
  BEN_TRACE_FN("ui_calendar_view___cal_color_rgb", "src/ui_calendar_view.ben", 7);
  BEN_TRACE_LINE(8);
  if ((cal_id == ben::String("work"))) {
    return ui__rgb(static_cast<int64_t>(232LL), static_cast<int64_t>(69LL), static_cast<int64_t>(60LL));
  }
  BEN_TRACE_LINE(10);
  if ((cal_id == ben::String("family"))) {
    return ui__rgb(static_cast<int64_t>(52LL), static_cast<int64_t>(168LL), static_cast<int64_t>(83LL));
  }
  BEN_TRACE_LINE(12);
  if ((cal_id == ben::String("birthdays"))) {
    return ui__rgb(static_cast<int64_t>(155LL), static_cast<int64_t>(89LL), static_cast<int64_t>(208LL));
  }
  BEN_TRACE_LINE(14);
  return ui__rgb(static_cast<int64_t>(47LL), static_cast<int64_t>(124LL), static_cast<int64_t>(246LL));
}

Color ui_calendar_view___cal_soft_bg(const ben::String& cal_id, bool dark) {
  BEN_TRACE_FN("ui_calendar_view___cal_soft_bg", "src/ui_calendar_view.ben", 16);
  BEN_TRACE_LINE(17);
  if (dark) {
    if ((cal_id == ben::String("work"))) {
      return ui__rgba(static_cast<int64_t>(232LL), static_cast<int64_t>(69LL), static_cast<int64_t>(60LL), static_cast<int64_t>(65LL));
    }
    if ((cal_id == ben::String("family"))) {
      return ui__rgba(static_cast<int64_t>(52LL), static_cast<int64_t>(168LL), static_cast<int64_t>(83LL), static_cast<int64_t>(65LL));
    }
    if ((cal_id == ben::String("birthdays"))) {
      return ui__rgba(static_cast<int64_t>(155LL), static_cast<int64_t>(89LL), static_cast<int64_t>(208LL), static_cast<int64_t>(65LL));
    }
    return ui__rgba(static_cast<int64_t>(47LL), static_cast<int64_t>(124LL), static_cast<int64_t>(246LL), static_cast<int64_t>(65LL));
  }
  BEN_TRACE_LINE(25);
  if ((cal_id == ben::String("work"))) {
    return ui__rgb(static_cast<int64_t>(251LL), static_cast<int64_t>(226LL), static_cast<int64_t>(225LL));
  }
  BEN_TRACE_LINE(27);
  if ((cal_id == ben::String("family"))) {
    return ui__rgb(static_cast<int64_t>(221LL), static_cast<int64_t>(243LL), static_cast<int64_t>(227LL));
  }
  BEN_TRACE_LINE(29);
  if ((cal_id == ben::String("birthdays"))) {
    return ui__rgb(static_cast<int64_t>(239LL), static_cast<int64_t>(227LL), static_cast<int64_t>(248LL));
  }
  BEN_TRACE_LINE(31);
  return ui__rgb(static_cast<int64_t>(221LL), static_cast<int64_t>(235LL), static_cast<int64_t>(254LL));
}

El ui_calendar_view__MiniMonth(const AlmanacController& ctl, const AlmanacTheme& th) {
  BEN_TRACE_FN("ui_calendar_view__MiniMonth", "src/ui_calendar_view.ben", 33);
  BEN_TRACE_LINE(34);
  auto dim = data__days_in_month(ctl.cal_year, ctl.cal_month);
  BEN_TRACE_LINE(35);
  auto first_wd = data__weekday_mon0(ctl.cal_year, ctl.cal_month, static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(36);
  ben::Array<El> rows = ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label((ben::to_str(data__month_name(ctl.cal_month)) + ben::String(" ") + ben::to_str(ctl.cal_year)), static_cast<int64_t>(12LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Button(ben::String("‹"), static_cast<int64_t>(20LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(10LL), static_cast<int64_t>(13LL), true, false, true, true, ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)), true, th.secondary, ben::String("cal:prev")), ui__Button(ben::String("›"), static_cast<int64_t>(20LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(10LL), static_cast<int64_t>(13LL), true, false, true, true, ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)), true, th.secondary, ben::String("cal:next")))), ui__Row(static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("M"), static_cast<int64_t>(10LL), true, false, static_cast<int64_t>(24LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), th.tertiary, ben::String("")), ui__Label(ben::String("T"), static_cast<int64_t>(10LL), true, false, static_cast<int64_t>(24LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), th.tertiary, ben::String("")), ui__Label(ben::String("W"), static_cast<int64_t>(10LL), true, false, static_cast<int64_t>(24LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), th.tertiary, ben::String("")), ui__Label(ben::String("T"), static_cast<int64_t>(10LL), true, false, static_cast<int64_t>(24LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), th.tertiary, ben::String("")), ui__Label(ben::String("F"), static_cast<int64_t>(10LL), true, false, static_cast<int64_t>(24LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), th.tertiary, ben::String("")), ui__Label(ben::String("S"), static_cast<int64_t>(10LL), true, false, static_cast<int64_t>(24LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), th.tertiary, ben::String("")), ui__Label(ben::String("S"), static_cast<int64_t>(10LL), true, false, static_cast<int64_t>(24LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), th.tertiary, ben::String("")))));
  BEN_TRACE_LINE(53);
  auto cell = ((static_cast<int64_t>(0LL) - first_wd) + static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(54);
  int64_t w = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(55);
  while (((w < static_cast<int64_t>(6LL)) && (cell <= dim))) {
    ben::Array<El> wk_kids;
    int64_t d = static_cast<int64_t>(0LL);
    while ((d < static_cast<int64_t>(7LL))) {
      if (((cell < static_cast<int64_t>(1LL)) || (cell > dim))) {
        wk_kids.push_back(ui__Label(ben::String(" "), static_cast<int64_t>(10LL), false, false, static_cast<int64_t>(24LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("")));
      } else {
        auto sel = (cell == ctl.cal_day);
        auto d_iso = data__fmt_date(ctl.cal_year, ctl.cal_month, cell);
        auto bg = ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
        auto fg = th.fg;
        if (sel) {
          bg = th.red;
          fg = ui__rgb(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL));
        }
        wk_kids.push_back(ui__Button(ben::to_str(cell), static_cast<int64_t>(24LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(11LL), static_cast<int64_t>(11LL), true, false, true, true, bg, true, fg, (ben::String("cal:pick_day:") + ben::to_str(d_iso))));
      }
      cell += static_cast<int64_t>(1LL);
      d += static_cast<int64_t>(1LL);
    }
    rows.push_back(ui__Row(static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), wk_kids));
    w += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(75);
  return ui__Column(static_cast<int64_t>(2LL), static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, rows);
}

El ui_calendar_view___cal_sidebar(const AlmanacController& ctl, const AlmanacTheme& th) {
  BEN_TRACE_FN("ui_calendar_view___cal_sidebar", "src/ui_calendar_view.ben", 77);
  BEN_TRACE_LINE(78);
  ben::Array<El> kids = [&]() { auto _v0 = ui__Label(ben::String("On My Computer"), static_cast<int64_t>(11LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.tertiary, ben::String("")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }();
  BEN_TRACE_LINE(81);
  { auto __ben_iter = ctl.db.calendars;
  for (const auto& c : __ben_iter) {
    kids.push_back(ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(4LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, (ben::String("cal:toggle:") + ben::to_str(c.id)), ben::make_arr_or_tup(ui__Checkbox(ben::String(""), c.visible, static_cast<int64_t>(22LL), (ben::String("cal:toggle:") + ben::to_str(c.id))), ui__Button(ben::String(" "), static_cast<int64_t>(10LL), static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(5LL), static_cast<int64_t>(0LL), true, false, true, true, ui_calendar_view___cal_color_rgb(c.id), false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, (ben::String("cal:toggle:") + ben::to_str(c.id))), ui__Label(c.name, static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.fg, (ben::String("cal:toggle:") + ben::to_str(c.id))))));
  } }
  BEN_TRACE_LINE(87);
  kids.push_back(ui__Button(ben::String("+ Add Calendar"), static_cast<int64_t>(180LL), static_cast<int64_t>(28LL), static_cast<int64_t>(8LL), static_cast<int64_t>(8LL), static_cast<int64_t>(12LL), true, false, true, true, ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)), true, th.secondary, ben::String("event:new")));
  BEN_TRACE_LINE(88);
  kids.push_back(ui__Spacer(static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(89);
  kids.push_back(ui__Divider());
  BEN_TRACE_LINE(90);
  kids.push_back(ui_calendar_view__MiniMonth(ctl, th));
  BEN_TRACE_LINE(91);
  return ui__Column(static_cast<int64_t>(6LL), static_cast<int64_t>(10LL), static_cast<int64_t>(204LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), true, th.sidebar, kids);
}

El ui_calendar_view___event_pill(const CalendarEvent& ev, const AlmanacTheme& th) {
  BEN_TRACE_FN("ui_calendar_view___event_pill", "src/ui_calendar_view.ben", 93);
  BEN_TRACE_LINE(94);
  auto col = ui_calendar_view___cal_color_rgb(ev.calendar);
  BEN_TRACE_LINE(95);
  auto bg = ui_calendar_view___cal_soft_bg(ev.calendar, th.dark);
  BEN_TRACE_LINE(96);
  auto t_str = ben::String("");
  BEN_TRACE_LINE(97);
  if (ev.all_day) {
    t_str = ben::String("All day");
  } else {
    if ((__ben_field_or_len(ev.start) >= static_cast<int64_t>(16LL))) {
      t_str = ben::ben_slice(ev.start, static_cast<int64_t>(11LL), static_cast<int64_t>(16LL));
    }
  }
  BEN_TRACE_LINE(101);
  return ui__Card(static_cast<int64_t>(6LL), static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(6LL), bg, col, (ben::String("event:select:") + ben::to_str(ev.id)), ben::make_arr_or_tup(ui__Label(ev.title, static_cast<int64_t>(11LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(15LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), col, (ben::String("event:select:") + ben::to_str(ev.id))), ui__Label((ben::to_str(t_str) + ben::String(" ") + ben::to_str(ev.location)), static_cast<int64_t>(10LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.secondary, (ben::String("event:select:") + ben::to_str(ev.id)))));
}

El ui_calendar_view__CalTimeGrid(const AlmanacController& ctl, const AlmanacTheme& th, int64_t scroll_y) {
  BEN_TRACE_FN("ui_calendar_view__CalTimeGrid", "src/ui_calendar_view.ben", 106);
  BEN_TRACE_LINE(107);
  auto cur_days = data__days_from_civil(ctl.cal_year, ctl.cal_month, ctl.cal_day);
  BEN_TRACE_LINE(108);
  auto wd = data__weekday_mon0(ctl.cal_year, ctl.cal_month, ctl.cal_day);
  BEN_TRACE_LINE(109);
  auto mon_days = (cur_days - wd);
  BEN_TRACE_LINE(110);
  auto num_days = static_cast<int64_t>(7LL);
  BEN_TRACE_LINE(111);
  auto start_day = ben::move(mon_days);
  BEN_TRACE_LINE(112);
  if ((ctl.cal_mode == ben::String("day"))) {
    num_days = static_cast<int64_t>(1LL);
    start_day = ben::move(cur_days);
  }
  BEN_TRACE_LINE(116);
  auto from_dp = data__civil_from_days(start_day);
  BEN_TRACE_LINE(117);
  auto to_dp = data__civil_from_days((start_day + num_days));
  BEN_TRACE_LINE(118);
  auto from_s = data__fmt_date(from_dp.year, from_dp.month, from_dp.day);
  BEN_TRACE_LINE(119);
  auto to_s = data__fmt_date(to_dp.year, to_dp.month, to_dp.day);
  BEN_TRACE_LINE(120);
  auto occs = data__expand_events(ctl.db, from_s, to_s);
  BEN_TRACE_LINE(122);
  ben::Array<El> day_hdrs = [&]() { auto _v0 = ui__Label(ben::String(" "), static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(52LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }();
  BEN_TRACE_LINE(123);
  int64_t d_i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(124);
  while ((d_i < num_days)) {
    auto dp = data__civil_from_days((start_day + d_i));
    auto dn = data__day_short_name(data__weekday_mon0(dp.year, dp.month, dp.day));
    auto is_sel = ((dp.day == ctl.cal_day) && (dp.month == ctl.cal_month));
    auto badge_bg = ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
    auto badge_fg = th.fg;
    if (is_sel) {
      badge_bg = th.red;
      badge_fg = ui__rgb(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL));
    }
    day_hdrs.push_back(ui__Row(static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Spacer(static_cast<int64_t>(1LL)), ui__Label(dn, static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.secondary, ben::String("")), ui__Button(ben::to_str(dp.day), static_cast<int64_t>(24LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(12LL), static_cast<int64_t>(12LL), true, false, true, true, badge_bg, true, badge_fg, (ben::String("cal:pick_day:") + ben::to_str(data__fmt_date(dp.year, dp.month, dp.day)))), ui__Spacer(static_cast<int64_t>(1LL)))));
    d_i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(142);
  ben::Array<El> allday_cols = [&]() { auto _v0 = ui__Label(ben::String("all-day"), static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(52LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), th.tertiary, ben::String("")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }();
  BEN_TRACE_LINE(143);
  d_i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(144);
  while ((d_i < num_days)) {
    auto dp = data__civil_from_days((start_day + d_i));
    auto d_iso = data__fmt_date(dp.year, dp.month, dp.day);
    ben::Array<El> cell_evs;
    { auto __ben_iter = occs;
    for (const auto& ev : __ben_iter) {
      if ((ev.all_day && ben::str_starts_with(ev.start, d_iso))) {
        cell_evs.push_back(ui_calendar_view___event_pill(ev, th));
      }
    } }
    if (cell_evs.empty()) {
      cell_evs.push_back(ui__Label(ben::String(" "), static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("")));
    }
    allday_cols.push_back(ui__Column(static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, cell_evs));
    d_i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(157);
  ben::Array<El> hour_rows;
  BEN_TRACE_LINE(158);
  int64_t hr = static_cast<int64_t>(8LL);
  BEN_TRACE_LINE(159);
  while ((hr <= static_cast<int64_t>(20LL))) {
    auto lbl_s = (ben::to_str(hr) + ben::String(" AM"));
    if ((hr == static_cast<int64_t>(12LL))) {
      lbl_s = ben::String("Noon");
    } else {
      if ((hr > static_cast<int64_t>(12LL))) {
        lbl_s = (ben::to_str((hr - static_cast<int64_t>(12LL))) + ben::String(" PM"));
      }
    }
    ben::Array<El> row_cells = [&]() { auto _v0 = ui__Label(lbl_s, static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(52LL), static_cast<int64_t>(42LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), th.tertiary, ben::String("")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }();
    auto hr_pfx = data__pad2(hr);
    d_i = static_cast<int64_t>(0LL);
    while ((d_i < num_days)) {
      auto dp = data__civil_from_days((start_day + d_i));
      auto d_iso = data__fmt_date(dp.year, dp.month, dp.day);
      auto match_pfx = (ben::to_str(d_iso) + ben::String("T") + ben::to_str(hr_pfx) + ben::String(":"));
      ben::Array<El> ev_cards;
      { auto __ben_iter = occs;
      for (const auto& ev : __ben_iter) {
        if (((!ev.all_day) && ben::str_starts_with(ev.start, match_pfx))) {
          ev_cards.push_back(ui_calendar_view___event_pill(ev, th));
        }
      } }
      if (ev_cards.empty()) {
        ev_cards.push_back(ui__Label(ben::String(" "), static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(38LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("")));
      }
      row_cells.push_back(ui__Column(static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ev_cards));
      d_i += static_cast<int64_t>(1LL);
    }
    hour_rows.push_back(ui__Row(static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), static_cast<int64_t>(46LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), row_cells));
    hour_rows.push_back(ui__Divider());
    hr += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(184);
  return ui__Column(static_cast<int64_t>(4LL), static_cast<int64_t>(12LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), true, th.window, ben::make_arr_or_tup(ui__Label((ben::to_str(data__month_name(ctl.cal_month)) + ben::String(" ") + ben::to_str(ctl.cal_year)), static_cast<int64_t>(22LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Row(static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), day_hdrs), ui__Row(static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), allday_cols), ui__Divider(), ui__Scroll(scroll_y, static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), hour_rows)));
}

El ui_calendar_view__CalMonthGrid(const AlmanacController& ctl, const AlmanacTheme& th) {
  BEN_TRACE_FN("ui_calendar_view__CalMonthGrid", "src/ui_calendar_view.ben", 192);
  BEN_TRACE_LINE(193);
  auto dim = data__days_in_month(ctl.cal_year, ctl.cal_month);
  BEN_TRACE_LINE(194);
  auto first_wd = data__weekday_mon0(ctl.cal_year, ctl.cal_month, static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(195);
  auto from_s = data__fmt_date(ctl.cal_year, ctl.cal_month, static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(196);
  auto to_s = data__fmt_date(ctl.cal_year, ctl.cal_month, dim);
  BEN_TRACE_LINE(197);
  auto occs = data__expand_events(ctl.db, from_s, (ben::to_str(to_s) + ben::String("T23:59")));
  BEN_TRACE_LINE(199);
  ben::Array<El> rows = ben::make_arr_or_tup(ui__Label((ben::to_str(data__month_name(ctl.cal_month)) + ben::String(" ") + ben::to_str(ctl.cal_year)), static_cast<int64_t>(22LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Row(static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Mon"), static_cast<int64_t>(12LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(1LL), th.secondary, ben::String("")), ui__Label(ben::String("Tue"), static_cast<int64_t>(12LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(1LL), th.secondary, ben::String("")), ui__Label(ben::String("Wed"), static_cast<int64_t>(12LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(1LL), th.secondary, ben::String("")), ui__Label(ben::String("Thu"), static_cast<int64_t>(12LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(1LL), th.secondary, ben::String("")), ui__Label(ben::String("Fri"), static_cast<int64_t>(12LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(1LL), th.secondary, ben::String("")), ui__Label(ben::String("Sat"), static_cast<int64_t>(12LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(1LL), th.secondary, ben::String("")), ui__Label(ben::String("Sun"), static_cast<int64_t>(12LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(1LL), th.secondary, ben::String("")))));
  BEN_TRACE_LINE(212);
  auto cell = ((static_cast<int64_t>(0LL) - first_wd) + static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(213);
  int64_t w = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(214);
  while ((w < static_cast<int64_t>(5LL))) {
    ben::Array<El> wk_cells;
    int64_t d = static_cast<int64_t>(0LL);
    while ((d < static_cast<int64_t>(7LL))) {
      if (((cell < static_cast<int64_t>(1LL)) || (cell > dim))) {
        wk_cells.push_back(ui__Card(static_cast<int64_t>(6LL), static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), static_cast<int64_t>(96LL), static_cast<int64_t>(1LL), static_cast<int64_t>(6LL), th.card, th.border_soft, ben::String(""), {}));
      } else {
        auto d_iso = data__fmt_date(ctl.cal_year, ctl.cal_month, cell);
        auto day_fg = th.fg;
        if ((cell == ctl.cal_day)) {
          day_fg = th.red;
        }
        ben::Array<El> cell_kids = [&]() { auto _v0 = ui__Label(ben::to_str(cell), static_cast<int64_t>(12LL), (cell == ctl.cal_day), false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), day_fg, (ben::String("cal:pick_day:") + ben::to_str(d_iso))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }();
        int64_t shown = static_cast<int64_t>(0LL);
        { auto __ben_iter = occs;
        for (const auto& ev : __ben_iter) {
          if ((ben::str_starts_with(ev.start, d_iso) && (shown < static_cast<int64_t>(2LL)))) {
            cell_kids.push_back(ui__Label(ev.title, static_cast<int64_t>(10LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ui_calendar_view___cal_color_rgb(ev.calendar), (ben::String("event:select:") + ben::to_str(ev.id))));
            shown += static_cast<int64_t>(1LL);
          }
        } }
        wk_cells.push_back(ui__Card(static_cast<int64_t>(6LL), static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), static_cast<int64_t>(96LL), static_cast<int64_t>(1LL), static_cast<int64_t>(6LL), th.window, th.border_soft, (ben::String("cal:pick_day:") + ben::to_str(d_iso)), cell_kids));
      }
      cell += static_cast<int64_t>(1LL);
      d += static_cast<int64_t>(1LL);
    }
    rows.push_back(ui__Row(static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), static_cast<int64_t>(98LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), wk_cells));
    w += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(239);
  return ui__Column(static_cast<int64_t>(6LL), static_cast<int64_t>(12LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), true, th.window, rows);
}

El ui_calendar_view__CalYearGrid(const AlmanacController& ctl, const AlmanacTheme& th) {
  BEN_TRACE_FN("ui_calendar_view__CalYearGrid", "src/ui_calendar_view.ben", 241);
  BEN_TRACE_LINE(242);
  ben::Array<El> grid_rows = [&]() { auto _v0 = ui__Label(ben::to_str(ctl.cal_year), static_cast<int64_t>(24LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(32LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }();
  BEN_TRACE_LINE(245);
  int64_t m = static_cast<int64_t>(1LL);
  BEN_TRACE_LINE(246);
  int64_t r = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(247);
  while ((r < static_cast<int64_t>(3LL))) {
    ben::Array<El> row_cards;
    int64_t c = static_cast<int64_t>(0LL);
    while ((c < static_cast<int64_t>(4LL))) {
      auto dim = data__days_in_month(ctl.cal_year, m);
      auto is_cur = (m == ctl.cal_month);
      auto mc_bg = th.card;
      auto mc_fg = th.fg;
      if (is_cur) {
        mc_bg = th.accent_soft;
        mc_fg = th.accent;
      }
      row_cards.push_back(ui__Card(static_cast<int64_t>(12LL), static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(130LL), static_cast<int64_t>(1LL), static_cast<int64_t>(10LL), mc_bg, th.border_soft, ben::String("cal:mode:month"), ben::make_arr_or_tup(ui__Label(data__month_name(m), static_cast<int64_t>(15LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), mc_fg, ben::String("cal:mode:month")), ui__Label((ben::to_str(dim) + ben::String(" days")), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.secondary, ben::String("cal:mode:month")))));
      m += static_cast<int64_t>(1LL);
      c += static_cast<int64_t>(1LL);
    }
    grid_rows.push_back(ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(136LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), row_cards));
    r += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(266);
  return ui__Column(static_cast<int64_t>(10LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), true, th.window, grid_rows);
}

El ui_calendar_view__EventDetails(const AlmanacController& ctl, const AlmanacTheme& th) {
  BEN_TRACE_FN("ui_calendar_view__EventDetails", "src/ui_calendar_view.ben", 268);
  BEN_TRACE_LINE(269);
  auto eo = controller__current_event(ctl);
  BEN_TRACE_LINE(270);
  ben::Array<El> kids;
  BEN_TRACE_LINE(271);
  if (eo.is_some()) {
    auto ev = eo.unwrap();
    kids.push_back(ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Button(ben::String(" "), static_cast<int64_t>(12LL), static_cast<int64_t>(12LL), static_cast<int64_t>(0LL), static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), true, false, true, true, ui_calendar_view___cal_color_rgb(ev.calendar), false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("")), ui__Label(ev.title, static_cast<int64_t>(17LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Button(ben::String("✕"), static_cast<int64_t>(26LL), static_cast<int64_t>(26LL), static_cast<int64_t>(0LL), static_cast<int64_t>(13LL), static_cast<int64_t>(12LL), true, false, true, true, th.segment, true, th.fg, ben::String("sheet:close")))));
    kids.push_back(ui__Label((ben::String("Starts: ") + ben::to_str(ev.start)), static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.secondary, ben::String("")));
    kids.push_back(ui__Label((ben::String("Ends:   ") + ben::to_str(ev.end_dt)), static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.secondary, ben::String("")));
    if ((!ev.location.empty())) {
      kids.push_back(ui__Label((ben::String("Location: ") + ben::to_str(ev.location)), static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")));
    }
    if ((!ev.rrule.empty())) {
      kids.push_back(ui__Label((ben::String("Repeats: ") + ben::to_str(ev.rrule)), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.accent, ben::String("")));
    }
    if ((!ev.notes.empty())) {
      kids.push_back(ui__WrapLabel(ev.notes, static_cast<int64_t>(12LL), false, th.secondary));
    }
    kids.push_back(ui__Spacer(static_cast<int64_t>(1LL)));
    kids.push_back(ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(32LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Spacer(static_cast<int64_t>(1LL)), ui__Button(ben::String("Edit Event"), static_cast<int64_t>(108LL), static_cast<int64_t>(28LL), static_cast<int64_t>(12LL), static_cast<int64_t>(14LL), static_cast<int64_t>(12LL), true, true, true, true, th.accent_fill, true, th.accent_ink, ben::String("event:edit_selected")))));
  }
  BEN_TRACE_LINE(291);
  return ui__Card(static_cast<int64_t>(18LL), static_cast<int64_t>(10LL), static_cast<int64_t>(440LL), static_cast<int64_t>(280LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), th.glass_bg, th.glass_border, ben::String(""), kids);
}

El ui_calendar_view___cal_field(const ben::String& val, const ben::String& ph, const ben::String& field_key, bool focused, int64_t width, const AlmanacTheme& th) {
  BEN_TRACE_FN("ui_calendar_view___cal_field", "src/ui_calendar_view.ben", 293);
  BEN_TRACE_LINE(294);
  auto bdr = th.border;
  BEN_TRACE_LINE(295);
  if (focused) {
    bdr = th.accent;
  }
  BEN_TRACE_LINE(297);
  auto txt = val;
  BEN_TRACE_LINE(298);
  auto fg = th.fg;
  BEN_TRACE_LINE(299);
  if (txt.empty()) {
    txt = ph;
    fg = th.tertiary;
  } else {
    if (focused) {
      txt = (ben::to_str(txt) + ben::String("|"));
    }
  }
  BEN_TRACE_LINE(304);
  return ui__Card(static_cast<int64_t>(6LL), static_cast<int64_t>(4LL), width, static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(8LL), th.field, bdr, (ben::String("focus:") + ben::to_str(field_key)), [&]() { auto _v0 = ui__Label(txt, static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), fg, (ben::String("focus:") + ben::to_str(field_key))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
}

El ui_calendar_view__EventEditor(const AlmanacController& ctl, const AlmanacTheme& th) {
  BEN_TRACE_FN("ui_calendar_view__EventEditor", "src/ui_calendar_view.ben", 308);
  BEN_TRACE_LINE(309);
  auto ed_title = ben::String("New Event");
  BEN_TRACE_LINE(310);
  if ((ctl.edit_event_id > static_cast<int64_t>(0LL))) {
    ed_title = ben::String("Edit Event");
  }
  BEN_TRACE_LINE(312);
  return ui__Card(static_cast<int64_t>(18LL), static_cast<int64_t>(10LL), static_cast<int64_t>(460LL), static_cast<int64_t>(340LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), th.glass_bg, th.glass_border, ben::String(""), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(ed_title, static_cast<int64_t>(16LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Button(ben::String("Cancel"), static_cast<int64_t>(72LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(14LL), static_cast<int64_t>(12LL), true, false, true, true, th.segment, true, th.fg, ben::String("sheet:close")), ui__Button(ben::String("Save"), static_cast<int64_t>(72LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(14LL), static_cast<int64_t>(12LL), true, true, true, true, th.accent_fill, true, th.accent_ink, ben::String("event:save")))), ui__Divider(), ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Title:"), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(68LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.secondary, ben::String("")), ui_calendar_view___cal_field(ctl.edit_event_title, ben::String("Event title"), ben::String("event_title"), (ctl.focused_field == ben::String("event_title")), static_cast<int64_t>(340LL), th))), ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Date:"), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(68LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.secondary, ben::String("")), ui_calendar_view___cal_field(ctl.edit_event_date, ben::String("YYYY-MM-DD"), ben::String("event_date"), (ctl.focused_field == ben::String("event_date")), static_cast<int64_t>(160LL), th), ui_calendar_view___cal_field(ctl.edit_event_time, ben::String("HH:MM"), ben::String("event_time"), (ctl.focused_field == ben::String("event_time")), static_cast<int64_t>(90LL), th))), ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Location:"), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(68LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.secondary, ben::String("")), ui_calendar_view___cal_field(ctl.edit_event_loc, ben::String("Room or video link"), ben::String("event_loc"), (ctl.focused_field == ben::String("event_loc")), static_cast<int64_t>(340LL), th))), ui__Checkbox(ben::String("All-day event"), ctl.edit_event_all_day, static_cast<int64_t>(0LL), ben::String("event:all_day_toggle")), ui__Spacer(static_cast<int64_t>(1LL))));
}

El ui_calendar_view__CalendarView(const AlmanacController& ctl, const AlmanacTheme& th, int64_t scroll_y) {
  BEN_TRACE_FN("ui_calendar_view__CalendarView", "src/ui_calendar_view.ben", 336);
  BEN_TRACE_LINE(337);
  ben::Array<El> row_kids;
  BEN_TRACE_LINE(338);
  if (ctl.sidebar_shown) {
    row_kids.push_back(ui_calendar_view___cal_sidebar(ctl, th));
    row_kids.push_back(ui__Divider());
  }
  BEN_TRACE_LINE(341);
  if ((ctl.cal_mode == ben::String("month"))) {
    row_kids.push_back(ui_calendar_view__CalMonthGrid(ctl, th));
  } else {
    if ((ctl.cal_mode == ben::String("year"))) {
      row_kids.push_back(ui_calendar_view__CalYearGrid(ctl, th));
    } else {
      row_kids.push_back(ui_calendar_view__CalTimeGrid(ctl, th, scroll_y));
    }
  }
  BEN_TRACE_LINE(347);
  return ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), true, th.window, ben::String(""), row_kids);
}

