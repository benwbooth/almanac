#include "ben_common.hpp"

ben::String data__data_dir() {
  BEN_TRACE_FN("data__data_dir", "src/data.ben", 127);
  BEN_TRACE_LINE(128);
  auto base = ben::or_else(dirs__data_dir(), ben::String("/tmp"));
  BEN_TRACE_LINE(129);
  return (ben::to_str(base) + ben::String("/almanac"));
}

bool data__is_digit(int64_t c) {
  BEN_TRACE_FN("data__is_digit", "src/data.ben", 131);
  BEN_TRACE_LINE(132);
  return ((c >= static_cast<int64_t>(48LL)) && (c <= static_cast<int64_t>(57LL)));
}

int64_t data__parse_2digits(const ben::String& s, int64_t off) {
  BEN_TRACE_FN("data__parse_2digits", "src/data.ben", 134);
  BEN_TRACE_LINE(135);
  if (((off + static_cast<int64_t>(2LL)) > __ben_field_or_len(s))) {
    return (-static_cast<int64_t>(1LL));
  }
  BEN_TRACE_LINE(137);
  auto c0 = ben::str_byte_at(s, off);
  BEN_TRACE_LINE(138);
  auto c1 = ben::str_byte_at(s, (off + static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(139);
  if (((!data__is_digit(c0)) || (!data__is_digit(c1)))) {
    return (-static_cast<int64_t>(1LL));
  }
  BEN_TRACE_LINE(141);
  return (((c0 - static_cast<int64_t>(48LL)) * static_cast<int64_t>(10LL)) + (c1 - static_cast<int64_t>(48LL)));
}

int64_t data__parse_4digits(const ben::String& s, int64_t off) {
  BEN_TRACE_FN("data__parse_4digits", "src/data.ben", 143);
  BEN_TRACE_LINE(144);
  if (((off + static_cast<int64_t>(4LL)) > __ben_field_or_len(s))) {
    return (-static_cast<int64_t>(1LL));
  }
  BEN_TRACE_LINE(146);
  int64_t v = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(147);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(148);
  while ((i < static_cast<int64_t>(4LL))) {
    auto c = ben::str_byte_at(s, (off + i));
    if ((!data__is_digit(c))) {
      return (-static_cast<int64_t>(1LL));
    }
    v = ((v * static_cast<int64_t>(10LL)) + (c - static_cast<int64_t>(48LL)));
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(154);
  return v;
}

bool data__is_leap_year(int64_t y) {
  BEN_TRACE_FN("data__is_leap_year", "src/data.ben", 156);
  BEN_TRACE_LINE(157);
  return ((((y % static_cast<int64_t>(4LL)) == static_cast<int64_t>(0LL)) && ((y % static_cast<int64_t>(100LL)) != static_cast<int64_t>(0LL))) || ((y % static_cast<int64_t>(400LL)) == static_cast<int64_t>(0LL)));
}

int64_t data__days_in_month(int64_t y, int64_t m) {
  BEN_TRACE_FN("data__days_in_month", "src/data.ben", 159);
  BEN_TRACE_LINE(160);
  if ((m == static_cast<int64_t>(2LL))) {
    if (data__is_leap_year(y)) {
      return static_cast<int64_t>(29LL);
    }
    return static_cast<int64_t>(28LL);
  }
  BEN_TRACE_LINE(164);
  if (((((m == static_cast<int64_t>(4LL)) || (m == static_cast<int64_t>(6LL))) || (m == static_cast<int64_t>(9LL))) || (m == static_cast<int64_t>(11LL)))) {
    return static_cast<int64_t>(30LL);
  }
  BEN_TRACE_LINE(166);
  if (((m >= static_cast<int64_t>(1LL)) && (m <= static_cast<int64_t>(12LL)))) {
    return static_cast<int64_t>(31LL);
  }
  BEN_TRACE_LINE(168);
  return static_cast<int64_t>(0LL);
}

ben::String data__pad2(int64_t n) {
  BEN_TRACE_FN("data__pad2", "src/data.ben", 170);
  BEN_TRACE_LINE(171);
  if ((n < static_cast<int64_t>(10LL))) {
    return (ben::String("0") + ben::to_str(n));
  }
  BEN_TRACE_LINE(173);
  return ben::to_str(n);
}

ben::String data__pad4(int64_t n) {
  BEN_TRACE_FN("data__pad4", "src/data.ben", 175);
  BEN_TRACE_LINE(176);
  if ((n < static_cast<int64_t>(10LL))) {
    return (ben::String("000") + ben::to_str(n));
  }
  BEN_TRACE_LINE(178);
  if ((n < static_cast<int64_t>(100LL))) {
    return (ben::String("00") + ben::to_str(n));
  }
  BEN_TRACE_LINE(180);
  if ((n < static_cast<int64_t>(1000LL))) {
    return (ben::String("0") + ben::to_str(n));
  }
  BEN_TRACE_LINE(182);
  return ben::to_str(n);
}

DateParts data__parse_dt(const ben::String& s) {
  BEN_TRACE_FN("data__parse_dt", "src/data.ben", 185);
  BEN_TRACE_LINE(186);
  auto t = s.trim();
  BEN_TRACE_LINE(187);
  auto n = __ben_field_or_len(t);
  BEN_TRACE_LINE(188);
  if ((((n != static_cast<int64_t>(10LL)) && (n != static_cast<int64_t>(16LL))) && (n != static_cast<int64_t>(19LL)))) {
    return DateParts{false, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false};
  }
  BEN_TRACE_LINE(190);
  if (((ben::str_byte_at(t, static_cast<int64_t>(4LL)) != static_cast<int64_t>(45LL)) || (ben::str_byte_at(t, static_cast<int64_t>(7LL)) != static_cast<int64_t>(45LL)))) {
    return DateParts{false, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false};
  }
  BEN_TRACE_LINE(192);
  auto y = data__parse_4digits(t, static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(193);
  auto m = data__parse_2digits(t, static_cast<int64_t>(5LL));
  BEN_TRACE_LINE(194);
  auto d = data__parse_2digits(t, static_cast<int64_t>(8LL));
  BEN_TRACE_LINE(195);
  if (((((y < static_cast<int64_t>(1900LL)) || (y > static_cast<int64_t>(2999LL))) || (m < static_cast<int64_t>(1LL))) || (m > static_cast<int64_t>(12LL)))) {
    return DateParts{false, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false};
  }
  BEN_TRACE_LINE(197);
  auto dim = data__days_in_month(y, m);
  BEN_TRACE_LINE(198);
  if (((d < static_cast<int64_t>(1LL)) || (d > dim))) {
    return DateParts{false, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false};
  }
  BEN_TRACE_LINE(200);
  if ((n == static_cast<int64_t>(10LL))) {
    return DateParts{true, y, m, d, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false};
  }
  BEN_TRACE_LINE(202);
  auto sep = ben::str_byte_at(t, static_cast<int64_t>(10LL));
  BEN_TRACE_LINE(203);
  if ((((sep != static_cast<int64_t>(84LL)) && (sep != static_cast<int64_t>(32LL))) || (ben::str_byte_at(t, static_cast<int64_t>(13LL)) != static_cast<int64_t>(58LL)))) {
    return DateParts{false, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false};
  }
  BEN_TRACE_LINE(205);
  auto hh = data__parse_2digits(t, static_cast<int64_t>(11LL));
  BEN_TRACE_LINE(206);
  auto mm = data__parse_2digits(t, static_cast<int64_t>(14LL));
  BEN_TRACE_LINE(207);
  if (((((hh < static_cast<int64_t>(0LL)) || (hh > static_cast<int64_t>(23LL))) || (mm < static_cast<int64_t>(0LL))) || (mm > static_cast<int64_t>(59LL)))) {
    return DateParts{false, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false};
  }
  BEN_TRACE_LINE(209);
  if ((n == static_cast<int64_t>(19LL))) {
    if ((ben::str_byte_at(t, static_cast<int64_t>(16LL)) != static_cast<int64_t>(58LL))) {
      return DateParts{false, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false};
    }
    auto ss = data__parse_2digits(t, static_cast<int64_t>(17LL));
    if (((ss < static_cast<int64_t>(0LL)) || (ss > static_cast<int64_t>(59LL)))) {
      return DateParts{false, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false};
    }
  }
  BEN_TRACE_LINE(215);
  return DateParts{true, ben::move(y), ben::move(m), ben::move(d), ben::move(hh), ben::move(mm), true};
}

int64_t data__days_from_civil(int64_t y_in, int64_t m_in, int64_t d) {
  BEN_TRACE_FN("data__days_from_civil", "src/data.ben", 218);
  BEN_TRACE_LINE(219);
  auto y = y_in;
  BEN_TRACE_LINE(220);
  if ((m_in <= static_cast<int64_t>(2LL))) {
    y -= static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(222);
  auto era = (y / static_cast<int64_t>(400LL));
  BEN_TRACE_LINE(223);
  if ((y < static_cast<int64_t>(0LL))) {
    era = ((y - static_cast<int64_t>(399LL)) / static_cast<int64_t>(400LL));
  }
  BEN_TRACE_LINE(225);
  auto yoe = (y - (era * static_cast<int64_t>(400LL)));
  BEN_TRACE_LINE(226);
  auto mp = (m_in + static_cast<int64_t>(9LL));
  BEN_TRACE_LINE(227);
  if ((m_in > static_cast<int64_t>(2LL))) {
    mp = (m_in - static_cast<int64_t>(3LL));
  }
  BEN_TRACE_LINE(229);
  auto doy = (((((static_cast<int64_t>(153LL) * mp) + static_cast<int64_t>(2LL)) / static_cast<int64_t>(5LL)) + d) - static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(230);
  auto doe = ((((yoe * static_cast<int64_t>(365LL)) + (yoe / static_cast<int64_t>(4LL))) - (yoe / static_cast<int64_t>(100LL))) + doy);
  BEN_TRACE_LINE(231);
  return (((era * static_cast<int64_t>(146097LL)) + doe) - static_cast<int64_t>(719468LL));
}

DateParts data__civil_from_days(int64_t z_in) {
  BEN_TRACE_FN("data__civil_from_days", "src/data.ben", 234);
  BEN_TRACE_LINE(235);
  auto z = (z_in + static_cast<int64_t>(719468LL));
  BEN_TRACE_LINE(236);
  auto era = (z / static_cast<int64_t>(146097LL));
  BEN_TRACE_LINE(237);
  if ((z < static_cast<int64_t>(0LL))) {
    era = ((z - static_cast<int64_t>(146096LL)) / static_cast<int64_t>(146097LL));
  }
  BEN_TRACE_LINE(239);
  auto doe = (z - (era * static_cast<int64_t>(146097LL)));
  BEN_TRACE_LINE(240);
  auto yoe = ((((doe - (doe / static_cast<int64_t>(1460LL))) + (doe / static_cast<int64_t>(36524LL))) - (doe / static_cast<int64_t>(146096LL))) / static_cast<int64_t>(365LL));
  BEN_TRACE_LINE(241);
  auto y = (yoe + (era * static_cast<int64_t>(400LL)));
  BEN_TRACE_LINE(242);
  auto doy = (doe - (((static_cast<int64_t>(365LL) * yoe) + (yoe / static_cast<int64_t>(4LL))) - (yoe / static_cast<int64_t>(100LL))));
  BEN_TRACE_LINE(243);
  auto mp = (((static_cast<int64_t>(5LL) * doy) + static_cast<int64_t>(2LL)) / static_cast<int64_t>(153LL));
  BEN_TRACE_LINE(244);
  auto d = ((doy - (((static_cast<int64_t>(153LL) * mp) + static_cast<int64_t>(2LL)) / static_cast<int64_t>(5LL))) + static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(245);
  auto m = (mp - static_cast<int64_t>(9LL));
  BEN_TRACE_LINE(246);
  if ((mp < static_cast<int64_t>(10LL))) {
    m = (mp + static_cast<int64_t>(3LL));
  }
  BEN_TRACE_LINE(248);
  if ((m <= static_cast<int64_t>(2LL))) {
    y += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(250);
  return DateParts{true, ben::move(y), ben::move(m), ben::move(d), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false};
}

int64_t data__weekday_mon0(int64_t y, int64_t m, int64_t d) {
  BEN_TRACE_FN("data__weekday_mon0", "src/data.ben", 253);
  BEN_TRACE_LINE(254);
  auto days = data__days_from_civil(y, m, d);
  BEN_TRACE_LINE(255);
  auto wd = ((days + static_cast<int64_t>(3LL)) % static_cast<int64_t>(7LL));
  BEN_TRACE_LINE(256);
  if ((wd < static_cast<int64_t>(0LL))) {
    wd += static_cast<int64_t>(7LL);
  }
  BEN_TRACE_LINE(258);
  return wd;
}

ben::String data__fmt_date(int64_t y, int64_t m, int64_t d) {
  BEN_TRACE_FN("data__fmt_date", "src/data.ben", 260);
  BEN_TRACE_LINE(261);
  return (ben::to_str(data__pad4(y)) + ben::String("-") + ben::to_str(data__pad2(m)) + ben::String("-") + ben::to_str(data__pad2(d)));
}

ben::String data__fmt_dt(int64_t y, int64_t m, int64_t d, int64_t hh, int64_t mm) {
  BEN_TRACE_FN("data__fmt_dt", "src/data.ben", 263);
  BEN_TRACE_LINE(264);
  return (ben::to_str(data__pad4(y)) + ben::String("-") + ben::to_str(data__pad2(m)) + ben::String("-") + ben::to_str(data__pad2(d)) + ben::String("T") + ben::to_str(data__pad2(hh)) + ben::String(":") + ben::to_str(data__pad2(mm)));
}

ben::String data__month_name(int64_t m) {
  BEN_TRACE_FN("data__month_name", "src/data.ben", 266);
  BEN_TRACE_LINE(267);
  auto names = ben::make_arr_or_tup(ben::String("January"), ben::String("February"), ben::String("March"), ben::String("April"), ben::String("May"), ben::String("June"), ben::String("July"), ben::String("August"), ben::String("September"), ben::String("October"), ben::String("November"), ben::String("December"));
  BEN_TRACE_LINE(268);
  if (((m >= static_cast<int64_t>(1LL)) && (m <= static_cast<int64_t>(12LL)))) {
    return names[(m - static_cast<int64_t>(1LL))];
  }
  BEN_TRACE_LINE(270);
  return ben::String("Month");
}

ben::String data__day_short_name(int64_t wd) {
  BEN_TRACE_FN("data__day_short_name", "src/data.ben", 272);
  BEN_TRACE_LINE(273);
  auto names = ben::make_arr_or_tup(ben::String("Mon"), ben::String("Tue"), ben::String("Wed"), ben::String("Thu"), ben::String("Fri"), ben::String("Sat"), ben::String("Sun"));
  BEN_TRACE_LINE(274);
  if (((wd >= static_cast<int64_t>(0LL)) && (wd < static_cast<int64_t>(7LL)))) {
    return names[wd];
  }
  BEN_TRACE_LINE(276);
  return ben::String("Day");
}

int64_t data__dt_minutes(const DateParts& dp) {
  BEN_TRACE_FN("data__dt_minutes", "src/data.ben", 278);
  BEN_TRACE_LINE(279);
  return (((data__days_from_civil(dp.year, dp.month, dp.day) * static_cast<int64_t>(1440LL)) + (dp.hour * static_cast<int64_t>(60LL))) + dp.minute);
}

ben::Array<AccountProvider> data__default_providers() {
  BEN_TRACE_FN("data__default_providers", "src/data.ben", 281);
  BEN_TRACE_LINE(282);
  ben::Array<AccountProvider> p;
  BEN_TRACE_LINE(283);
  p.push_back(AccountProvider{ben::String("settings"), ben::String("AC"), ben::String("Open Settings › Accounts"), ben::String("Set up your accounts once there, for every app: they show up here by themselves"), ben::String("system"), static_cast<int64_t>(88LL), static_cast<int64_t>(86LL), static_cast<int64_t>(214LL)});
  BEN_TRACE_LINE(284);
  p.push_back(AccountProvider{ben::String("icloud"), ben::String("iC"), ben::String("iCloud"), ben::String("Mail, calendars and contacts"), ben::String("password"), static_cast<int64_t>(38LL), static_cast<int64_t>(132LL), static_cast<int64_t>(255LL)});
  BEN_TRACE_LINE(285);
  p.push_back(AccountProvider{ben::String("google"), ben::String("G"), ben::String("Google"), ben::String("Gmail, Google Calendar and Contacts — sign in on Google's own page"), ben::String("oauth"), static_cast<int64_t>(52LL), static_cast<int64_t>(128LL), static_cast<int64_t>(246LL)});
  BEN_TRACE_LINE(286);
  p.push_back(AccountProvider{ben::String("outlook"), ben::String("M"), ben::String("Outlook.com"), ben::String("Outlook, Hotmail, Live and Microsoft 365 — sign in on Outlook.com's own page"), ben::String("oauth"), static_cast<int64_t>(0LL), static_cast<int64_t>(114LL), static_cast<int64_t>(198LL)});
  BEN_TRACE_LINE(287);
  p.push_back(AccountProvider{ben::String("exchange"), ben::String("Ex"), ben::String("Microsoft Exchange"), ben::String("A work or school Exchange server"), ben::String("ews"), static_cast<int64_t>(12LL), static_cast<int64_t>(102LL), static_cast<int64_t>(180LL)});
  BEN_TRACE_LINE(288);
  p.push_back(AccountProvider{ben::String("yahoo"), ben::String("Y!"), ben::String("Yahoo"), ben::String("Yahoo Mail, calendars and contacts — sign in on Yahoo's own page"), ben::String("oauth"), static_cast<int64_t>(114LL), static_cast<int64_t>(14LL), static_cast<int64_t>(218LL)});
  BEN_TRACE_LINE(289);
  p.push_back(AccountProvider{ben::String("aol"), ben::String("Aol"), ben::String("AOL"), ben::String("AOL Mail, calendars and contacts — sign in on AOL's own page"), ben::String("oauth"), static_cast<int64_t>(36LL), static_cast<int64_t>(36LL), static_cast<int64_t>(40LL)});
  BEN_TRACE_LINE(290);
  return p;
}

AlmanacSettings data__default_settings() {
  BEN_TRACE_FN("data__default_settings", "src/data.ben", 292);
  BEN_TRACE_LINE(293);
  return AlmanacSettings{ben::String("light"), ben::String("modern"), static_cast<int64_t>(0LL), false, true, false, true, ben::String("Best,\nMe")};
}

AlmanacDb data__empty_db() {
  BEN_TRACE_FN("data__empty_db", "src/data.ben", 304);
  BEN_TRACE_LINE(305);
  return AlmanacDb{false, static_cast<int64_t>(1LL), {}, {}, {}, {}, {}, {}, {}, data__default_settings()};
}

MailMessage data___new_msg(int64_t id, const ben::String& folder, const ben::String& from_n, const ben::String& fe, const ben::String& to_s, const ben::String& cc_s, const ben::String& subj, const ben::String& body, const ben::String& html, int64_t ts, const ben::String& dl, bool is_read, bool flagged, int64_t fc, const ben::Array<ben::String>& atts, const ben::String& inv) {
  BEN_TRACE_FN("data___new_msg", "src/data.ben", 318);
  BEN_TRACE_LINE(319);
  return MailMessage{id, folder, from_n, fe, to_s, cc_s, subj, body, html, ts, dl, is_read, flagged, fc, atts, inv};
}

DateParts data__today_date_parts() {
  BEN_TRACE_FN("data__today_date_parts", "src/data.ben", 338);
  BEN_TRACE_LINE(339);
  auto secs = ben::time_unix_secs();
  BEN_TRACE_LINE(340);
  auto days = (secs / static_cast<int64_t>(86400LL));
  BEN_TRACE_LINE(341);
  return data__civil_from_days(days);
}

AlmanacDb data__sample_db() {
  BEN_TRACE_FN("data__sample_db", "src/data.ben", 343);
  BEN_TRACE_LINE(344);
  ben::Array<MailAccount> accounts = [&]() { auto _v0 = MailAccount{ben::String("local"), ben::String("On My Computer"), ben::String("me@example.com"), ben::String("local"), ben::String("local"), static_cast<int64_t>(14LL), static_cast<int64_t>(11LL), static_cast<int64_t>(12LL), ben::String("Just now"), ben::String("")}; ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }();
  BEN_TRACE_LINE(359);
  ben::Array<MailFolder> folders = ben::make_arr_or_tup(MailFolder{ben::String("local/inbox"), ben::String("local"), ben::String("Inbox"), ben::String("inbox")}, MailFolder{ben::String("local/drafts"), ben::String("local"), ben::String("Drafts"), ben::String("drafts")}, MailFolder{ben::String("local/sent"), ben::String("local"), ben::String("Sent"), ben::String("sent")}, MailFolder{ben::String("local/junk"), ben::String("local"), ben::String("Junk"), ben::String("junk")}, MailFolder{ben::String("local/trash"), ben::String("local"), ben::String("Trash"), ben::String("trash")}, MailFolder{ben::String("local/archive"), ben::String("local"), ben::String("Archive"), ben::String("archive")});
  BEN_TRACE_LINE(368);
  auto now_s = ben::time_unix_secs();
  BEN_TRACE_LINE(369);
  ben::Array<MailMessage> messages;
  BEN_TRACE_LINE(370);
  messages.push_back(data___new_msg(static_cast<int64_t>(1LL), ben::String("local/inbox"), ben::String("Sam Lee"), ben::String("sam@example.net"), ben::String("me@example.com"), ben::String(""), ben::String("Re: Weekend hike?"), ben::String("Also, I can bring snacks and the trail map. Do you still have the big thermos?\n\nSam"), ben::String(""), (now_s - static_cast<int64_t>(1500LL)), ben::String("7:24 AM"), false, false, static_cast<int64_t>(0LL), {}, ben::String("")));
  BEN_TRACE_LINE(371);
  messages.push_back(data___new_msg(static_cast<int64_t>(2LL), ben::String("local/inbox"), ben::String("Riley Park"), ben::String("riley@example.org"), ben::String("Me <me@example.com>, Alex Kim <alex@example.org>, Jordan Diaz <jordan@example.com>"), ben::String("Taylor Brooks <taylor@example.com>, Casey Rivera <casey@example.org>"), ben::String("Project kickoff on Thursday"), ben::String("Hi,\n\nJust a reminder that the project kickoff is on Thursday at 10:00 in the large meeting room. Please bring your notes from last week and any questions you have about the timeline.\n\nI've attached the agenda in the shared folder.\n\nSee you there,\nRiley"), ben::String(""), (now_s - static_cast<int64_t>(3600LL)), ben::String("6:42 AM"), false, true, static_cast<int64_t>(0LL), [&]() { auto _v0 = ben::String("Agenda.pdf"); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }(), ben::String("")));
  BEN_TRACE_LINE(372);
  messages.push_back(data___new_msg(static_cast<int64_t>(3LL), ben::String("local/inbox"), ben::String("Taylor Brooks"), ben::String("taylor@example.com"), ben::String("me@example.com"), ben::String(""), ben::String("Invitation: Offsite planning"), ben::String("Let's plan the team offsite. Please accept if you can make it.\n\nTaylor"), ben::String(""), (now_s - static_cast<int64_t>(7200LL)), ben::String("5:49 AM"), true, false, static_cast<int64_t>(0LL), {}, ben::String("Offsite planning|Room 4|Fri 3:00 PM")));
  BEN_TRACE_LINE(373);
  messages.push_back(data___new_msg(static_cast<int64_t>(4LL), ben::String("local/inbox"), ben::String("Library Notices"), ben::String("notices@library.example"), ben::String("me@example.com"), ben::String(""), ben::String("Your reserved book is ready"), ben::String("Hello,\n\nThe item you reserved is now available for pickup at the front desk. It will be held for 7 days.\n\nThank you."), ben::String(""), (now_s - static_cast<int64_t>(21600LL)), ben::String("1:07 AM"), true, false, static_cast<int64_t>(0LL), {}, ben::String("")));
  BEN_TRACE_LINE(374);
  messages.push_back(data___new_msg(static_cast<int64_t>(5LL), ben::String("local/inbox"), ben::String("Garden Club"), ben::String("news@garden.example"), ben::String("me@example.com"), ben::String(""), ben::String("Spring newsletter: plant swap and workshops"), ben::String("Garden Club · Spring\n\nPlant swap Saturday 10-2 at the community hall. Workshops every Tuesday evening.\n\nComposting basics and spring pruning, every Tuesday evening."), ben::String("Garden Club · Spring"), (now_s - static_cast<int64_t>(32400LL)), ben::String("Yesterday"), true, false, static_cast<int64_t>(0LL), {}, ben::String("")));
  BEN_TRACE_LINE(375);
  messages.push_back(data___new_msg(static_cast<int64_t>(6LL), ben::String("local/inbox"), ben::String("Jordan Diaz"), ben::String("jordan@example.com"), ben::String("me@example.com"), ben::String(""), ben::String("Re: Draft budget"), ben::String("Thanks for sending this over. I made a few changes to the travel section and left comments on the second page. Overall it looks good to me.\n\n> Here's the first draft of the budget.\n\nJordan"), ben::String(""), (now_s - static_cast<int64_t>(72000LL)), ben::String("Yesterday"), true, true, static_cast<int64_t>(4LL), {}, ben::String("")));
  BEN_TRACE_LINE(376);
  messages.push_back(data___new_msg(static_cast<int64_t>(7LL), ben::String("local/inbox"), ben::String("Alex Kim"), ben::String("alex@example.org"), ben::String("me@example.com"), ben::String(""), ben::String("Photos from the trip"), ben::String("Finally sorted through all the photos! I put the best ones in an album. The sunset ones came out really well.\n\nAlex"), ben::String(""), (now_s - static_cast<int64_t>(97200LL)), ben::String("Yesterday"), true, false, static_cast<int64_t>(0LL), ben::make_arr_or_tup(ben::String("Sunset.jpg"), ben::String("Lake.jpg"), ben::String("Trail.jpg")), ben::String("")));
  BEN_TRACE_LINE(377);
  messages.push_back(data___new_msg(static_cast<int64_t>(8LL), ben::String("local/inbox"), ben::String("Morgan Wu"), ben::String("morgan@example.net"), ben::String("me@example.com"), ben::String(""), ben::String("Lunch next week"), ben::String("Are you free for lunch on Tuesday or Wednesday next week? There's a new noodle place near the office I've been wanting to try."), ben::String(""), (now_s - static_cast<int64_t>(180000LL)), ben::String("Thursday"), true, false, static_cast<int64_t>(0LL), {}, ben::String("")));
  BEN_TRACE_LINE(378);
  messages.push_back(data___new_msg(static_cast<int64_t>(9LL), ben::String("local/inbox"), ben::String("Taylor Brooks"), ben::String("taylor@example.com"), ben::String("me@example.com"), ben::String(""), ben::String("Quarterly report numbers"), ben::String("Hi team,\n\nThe quarterly numbers are in. Sales were up 8% compared to last quarter, mostly thanks to the spring campaign. Full details in the report.\n\nBest,\nTaylor"), ben::String(""), (now_s - static_cast<int64_t>(270000LL)), ben::String("Wednesday"), true, false, static_cast<int64_t>(0LL), [&]() { auto _v0 = ben::String("Q3 Report.xlsx"); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }(), ben::String("")));
  BEN_TRACE_LINE(379);
  messages.push_back(data___new_msg(static_cast<int64_t>(10LL), ben::String("local/inbox"), ben::String("Casey Rivera"), ben::String("casey@example.org"), ben::String("me@example.com"), ben::String(""), ben::String("Book club: next pick"), ben::String("Our next book club pick is a short mystery novel. Meeting is in three weeks at my place. Snacks welcome!"), ben::String(""), (now_s - static_cast<int64_t>(468000LL)), ben::String("Monday"), true, false, static_cast<int64_t>(0LL), {}, ben::String("")));
  BEN_TRACE_LINE(380);
  messages.push_back(data___new_msg(static_cast<int64_t>(11LL), ben::String("local/junk"), ben::String("Prize Desk"), ben::String("winner@spam.example"), ben::String("me@example.com"), ben::String(""), ben::String("You may have won!!!"), ben::String("Click here to claim your prize. This is definitely not junk."), ben::String(""), (now_s - static_cast<int64_t>(108000LL)), ben::String("Yesterday"), false, false, static_cast<int64_t>(0LL), {}, ben::String("")));
  BEN_TRACE_LINE(381);
  messages.push_back(data___new_msg(static_cast<int64_t>(12LL), ben::String("local/drafts"), ben::String("Me"), ben::String("me@example.com"), ben::String("morgan@example.net"), ben::String(""), ben::String("Notes for the meeting"), ben::String("Points to bring up:\n- timeline\n- budget\n- who owns the launch checklist"), ben::String(""), (now_s - static_cast<int64_t>(28800LL)), ben::String("Yesterday"), true, false, static_cast<int64_t>(0LL), {}, ben::String("")));
  BEN_TRACE_LINE(382);
  messages.push_back(data___new_msg(static_cast<int64_t>(13LL), ben::String("local/sent"), ben::String("Me"), ben::String("me@example.com"), ben::String("morgan@example.net"), ben::String(""), ben::String("Re: Lunch next week"), ben::String("Wednesday works for me! See you at 12:30."), ben::String(""), (now_s - static_cast<int64_t>(172800LL)), ben::String("Thursday"), true, false, static_cast<int64_t>(0LL), {}, ben::String("")));
  BEN_TRACE_LINE(383);
  messages.push_back(data___new_msg(static_cast<int64_t>(14LL), ben::String("local/archive"), ben::String("Drew Patel"), ben::String("drew@example.com"), ben::String("me@example.com"), ben::String(""), ben::String("Old newsletter"), ben::String("This month's newsletter: updates from the garden club and the spring plant swap."), ben::String(""), (now_s - static_cast<int64_t>(1440000LL)), ben::String("Last month"), true, false, static_cast<int64_t>(0LL), {}, ben::String("")));
  BEN_TRACE_LINE(385);
  ben::Array<CalendarInfo> calendars = ben::make_arr_or_tup(CalendarInfo{ben::String("home"), ben::String("Home"), ben::String("#2f7cf6"), true, static_cast<int64_t>(47LL), static_cast<int64_t>(124LL), static_cast<int64_t>(246LL)}, CalendarInfo{ben::String("work"), ben::String("Work"), ben::String("#e8453c"), true, static_cast<int64_t>(232LL), static_cast<int64_t>(69LL), static_cast<int64_t>(60LL)}, CalendarInfo{ben::String("family"), ben::String("Family"), ben::String("#34a853"), true, static_cast<int64_t>(52LL), static_cast<int64_t>(168LL), static_cast<int64_t>(83LL)}, CalendarInfo{ben::String("birthdays"), ben::String("Birthdays"), ben::String("#9b59d0"), true, static_cast<int64_t>(155LL), static_cast<int64_t>(89LL), static_cast<int64_t>(208LL)});
  BEN_TRACE_LINE(393);
  auto td = data__today_date_parts();
  BEN_TRACE_LINE(394);
  auto td_days = data__days_from_civil(td.year, td.month, td.day);
  BEN_TRACE_LINE(395);
  auto wd = data__weekday_mon0(td.year, td.month, td.day);
  BEN_TRACE_LINE(396);
  auto mon = data__civil_from_days((td_days - wd));
  BEN_TRACE_LINE(397);
  auto tue = data__civil_from_days(((td_days - wd) + static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(398);
  auto thu = data__civil_from_days(((td_days - wd) + static_cast<int64_t>(3LL)));
  BEN_TRACE_LINE(399);
  auto sat = data__civil_from_days(((td_days - wd) + static_cast<int64_t>(5LL)));
  BEN_TRACE_LINE(400);
  auto tmrw = data__civil_from_days((td_days + static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(401);
  auto d_plus2 = data__civil_from_days((td_days + static_cast<int64_t>(2LL)));
  BEN_TRACE_LINE(402);
  auto d_minus6 = data__civil_from_days((td_days - static_cast<int64_t>(6LL)));
  BEN_TRACE_LINE(403);
  auto m_first = DateParts{true, td.year, td.month, static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false};
  BEN_TRACE_LINE(404);
  auto m_second = DateParts{true, td.year, td.month, static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false};
  BEN_TRACE_LINE(406);
  ben::Array<CalendarEvent> events = ben::make_arr_or_tup(CalendarEvent{static_cast<int64_t>(101LL), ben::String("work"), ben::String("Team stand-up"), ben::String("2026-01-05T09:30"), ben::String("2026-01-05T09:45"), false, ben::String("Room 2"), ben::String(""), ben::String("FREQ=WEEKLY;BYDAY=MO,TU,WE,TH,FR"), ben::String(""), ben::String("#e8453c"), false}, CalendarEvent{static_cast<int64_t>(102LL), ben::String("work"), ben::String("Project kickoff"), data__fmt_dt(thu.year, thu.month, thu.day, static_cast<int64_t>(10LL), static_cast<int64_t>(0LL)), data__fmt_dt(thu.year, thu.month, thu.day, static_cast<int64_t>(11LL), static_cast<int64_t>(30LL)), false, ben::String("Large meeting room"), ben::String("Bring last week's notes"), ben::String(""), ben::String(""), ben::String("#e8453c"), false}, CalendarEvent{static_cast<int64_t>(103LL), ben::String("work"), ben::String("Design review"), data__fmt_dt(tmrw.year, tmrw.month, tmrw.day, static_cast<int64_t>(14LL), static_cast<int64_t>(0LL)), data__fmt_dt(tmrw.year, tmrw.month, tmrw.day, static_cast<int64_t>(15LL), static_cast<int64_t>(0LL)), false, ben::String("Video call"), ben::String("Review new list layout before shipping"), ben::String(""), ben::String("https://example.zoom.us/j/81234567890"), ben::String("#e8453c"), false}, CalendarEvent{static_cast<int64_t>(104LL), ben::String("home"), ben::String("Dentist"), data__fmt_dt(d_plus2.year, d_plus2.month, d_plus2.day, static_cast<int64_t>(8LL), static_cast<int64_t>(15LL)), data__fmt_dt(d_plus2.year, d_plus2.month, d_plus2.day, static_cast<int64_t>(9LL), static_cast<int64_t>(0LL)), false, ben::String("Main St Clinic"), ben::String(""), ben::String(""), ben::String(""), ben::String("#2f7cf6"), false}, CalendarEvent{static_cast<int64_t>(105LL), ben::String("home"), ben::String("Yoga"), data__fmt_dt(tue.year, tue.month, tue.day, static_cast<int64_t>(18LL), static_cast<int64_t>(0LL)), data__fmt_dt(tue.year, tue.month, tue.day, static_cast<int64_t>(19LL), static_cast<int64_t>(0LL)), false, ben::String("Studio"), ben::String(""), ben::String("FREQ=WEEKLY"), ben::String(""), ben::String("#2f7cf6"), false}, CalendarEvent{static_cast<int64_t>(106LL), ben::String("family"), ben::String("Lake hike"), data__fmt_dt(sat.year, sat.month, sat.day, static_cast<int64_t>(8LL), static_cast<int64_t>(0LL)), data__fmt_dt(sat.year, sat.month, sat.day, static_cast<int64_t>(12LL), static_cast<int64_t>(0LL)), false, ben::String("Lake loop trail"), ben::String(""), ben::String(""), ben::String(""), ben::String("#34a853"), false}, CalendarEvent{static_cast<int64_t>(107LL), ben::String("family"), ben::String("Dinner with family"), data__fmt_dt(sat.year, sat.month, sat.day, static_cast<int64_t>(18LL), static_cast<int64_t>(30LL)), data__fmt_dt(sat.year, sat.month, sat.day, static_cast<int64_t>(21LL), static_cast<int64_t>(0LL)), false, ben::String(""), ben::String(""), ben::String(""), ben::String(""), ben::String("#34a853"), false}, CalendarEvent{static_cast<int64_t>(108LL), ben::String("work"), ben::String("Quarterly planning"), data__fmt_dt(d_minus6.year, d_minus6.month, d_minus6.day, static_cast<int64_t>(13LL), static_cast<int64_t>(0LL)), data__fmt_dt(d_minus6.year, d_minus6.month, d_minus6.day, static_cast<int64_t>(16LL), static_cast<int64_t>(0LL)), false, ben::String("Board room"), ben::String(""), ben::String(""), ben::String(""), ben::String("#e8453c"), false}, CalendarEvent{static_cast<int64_t>(109LL), ben::String("home"), ben::String("Pay rent"), data__fmt_dt(m_first.year, m_first.month, m_first.day, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)), data__fmt_dt(m_second.year, m_second.month, m_second.day, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)), true, ben::String(""), ben::String(""), ben::String("FREQ=MONTHLY"), ben::String(""), ben::String("#2f7cf6"), false});
  BEN_TRACE_LINE(534);
  (void)(ben::move(mon));
  BEN_TRACE_LINE(536);
  ben::Array<ContactGroup> groups = ben::make_arr_or_tup(ContactGroup{ben::String("friends"), ben::String("Friends")}, ContactGroup{ben::String("coworkers"), ben::String("Coworkers")}, ContactGroup{ben::String("family"), ben::String("Family")});
  BEN_TRACE_LINE(542);
  ben::Array<Contact> contacts = ben::make_arr_or_tup(Contact{static_cast<int64_t>(201LL), ben::String("Taylor"), ben::String("Brooks"), ben::String("Northwind Ltd"), ben::String("taylor@example.com"), ben::String("+1 555 0108"), ben::String("12 Example Street\nSpringfield"), ben::String(""), ben::String(""), [&]() { auto _v0 = ben::String("coworkers"); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }(), static_cast<int64_t>(120LL), static_cast<int64_t>(120LL), static_cast<int64_t>(224LL)}, Contact{static_cast<int64_t>(202LL), ben::String("Jordan"), ben::String("Diaz"), ben::String("Northwind Ltd"), ben::String("jordan@example.com"), ben::String("+1 555 0104"), ben::String("12 Example Street\nSpringfield"), ben::String(""), ben::String(""), [&]() { auto _v0 = ben::String("coworkers"); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }(), static_cast<int64_t>(52LL), static_cast<int64_t>(128LL), static_cast<int64_t>(246LL)}, Contact{static_cast<int64_t>(203LL), ben::String("Quinn"), ben::String("Foster"), ben::String("Foster Bakery"), ben::String("quinn@example.com"), ben::String("+1 555 0112"), ben::String("12 Example Street\nSpringfield"), ben::String(""), ben::String(""), [&]() { auto _v0 = ben::String("friends"); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }(), static_cast<int64_t>(232LL), static_cast<int64_t>(112LL), static_cast<int64_t>(60LL)}, Contact{static_cast<int64_t>(204LL), ben::String("Alex"), ben::String("Kim"), ben::String(""), ben::String("alex@example.org"), ben::String("+1 555 0101"), ben::String(""), ben::String("1990-04-12"), ben::String(""), [&]() { auto _v0 = ben::String("friends"); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }(), static_cast<int64_t>(52LL), static_cast<int64_t>(168LL), static_cast<int64_t>(83LL)}, Contact{static_cast<int64_t>(205LL), ben::String("Jamie"), ben::String("Lee"), ben::String(""), ben::String("jamie@example.net"), ben::String("+1 555 0109"), ben::String(""), ben::String(""), ben::String(""), [&]() { auto _v0 = ben::String("family"); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }(), static_cast<int64_t>(155LL), static_cast<int64_t>(89LL), static_cast<int64_t>(208LL)}, Contact{static_cast<int64_t>(206LL), ben::String("Robin"), ben::String("Lee"), ben::String(""), ben::String("robin@example.net"), ben::String("+1 555 0110"), ben::String(""), ben::String(""), ben::String(""), [&]() { auto _v0 = ben::String("family"); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }(), static_cast<int64_t>(218LL), static_cast<int64_t>(68LL), static_cast<int64_t>(83LL)}, Contact{static_cast<int64_t>(207LL), ben::String("Sam"), ben::String("Lee"), ben::String(""), ben::String("sam@example.net"), ben::String("+1 555 0107"), ben::String(""), ben::String("1991-12-16"), ben::String(""), [&]() { auto _v0 = ben::String("friends"); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }(), static_cast<int64_t>(47LL), static_cast<int64_t>(124LL), static_cast<int64_t>(246LL)}, Contact{static_cast<int64_t>(208LL), ben::String("Avery"), ben::String("Nguyen"), ben::String("City Library"), ben::String("avery@library.example"), ben::String("+1 555 0111"), ben::String("12 Example Street\nSpringfield"), ben::String(""), ben::String(""), {}, static_cast<int64_t>(88LL), static_cast<int64_t>(86LL), static_cast<int64_t>(214LL)}, Contact{static_cast<int64_t>(209LL), ben::String("Riley"), ben::String("Park"), ben::String("Northwind Ltd"), ben::String("riley@example.org"), ben::String("+1 555 0106"), ben::String("12 Example Street\nSpringfield"), ben::String("1987-09-30"), ben::String(""), [&]() { auto _v0 = ben::String("coworkers"); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }(), static_cast<int64_t>(36LL), static_cast<int64_t>(168LL), static_cast<int64_t>(140LL)}, Contact{static_cast<int64_t>(210LL), ben::String("Drew"), ben::String("Patel"), ben::String("Garden Club"), ben::String("drew@example.com"), ben::String("+1 555 0103"), ben::String("12 Example Street\nSpringfield"), ben::String(""), ben::String(""), {}, static_cast<int64_t>(196LL), static_cast<int64_t>(132LL), static_cast<int64_t>(40LL)}, Contact{static_cast<int64_t>(211LL), ben::String("Casey"), ben::String("Rivera"), ben::String("Book Club"), ben::String("casey@example.org"), ben::String("+1 555 0102"), ben::String("12 Example Street\nSpringfield"), ben::String(""), ben::String(""), [&]() { auto _v0 = ben::String("friends"); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }(), static_cast<int64_t>(114LL), static_cast<int64_t>(14LL), static_cast<int64_t>(218LL)}, Contact{static_cast<int64_t>(212LL), ben::String("Morgan"), ben::String("Wu"), ben::String("Northwind Ltd"), ben::String("morgan@example.net"), ben::String("+1 555 0105"), ben::String("12 Example Street\nSpringfield"), ben::String(""), ben::String(""), [&]() { auto _v0 = ben::String("coworkers"); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }(), static_cast<int64_t>(0LL), static_cast<int64_t>(114LL), static_cast<int64_t>(198LL)});
  BEN_TRACE_LINE(557);
  return AlmanacDb{true, static_cast<int64_t>(300LL), ben::move(accounts), ben::move(folders), ben::move(messages), ben::move(calendars), ben::move(events), ben::move(groups), ben::move(contacts), data__default_settings()};
}

bool data___cal_visible(const ben::Array<CalendarInfo>& cals, const ben::String& cal_id) {
  BEN_TRACE_FN("data___cal_visible", "src/data.ben", 570);
  BEN_TRACE_LINE(571);
  { auto __ben_iter = cals;
  for (const auto& c : __ben_iter) {
    if ((c.id == cal_id)) {
      return c.visible;
    }
  } }
  BEN_TRACE_LINE(574);
  return true;
}

bool data___rrule_matches_day(const CalendarEvent& ev, const DateParts& dp) {
  BEN_TRACE_FN("data___rrule_matches_day", "src/data.ben", 576);
  BEN_TRACE_LINE(577);
  if (ev.rrule.empty()) {
    return false;
  }
  BEN_TRACE_LINE(579);
  auto sp = data__parse_dt(ev.start);
  BEN_TRACE_LINE(580);
  if ((!sp.ok)) {
    return false;
  }
  BEN_TRACE_LINE(582);
  auto d_ev = data__days_from_civil(sp.year, sp.month, sp.day);
  BEN_TRACE_LINE(583);
  auto d_cur = data__days_from_civil(dp.year, dp.month, dp.day);
  BEN_TRACE_LINE(584);
  if ((d_cur < d_ev)) {
    return false;
  }
  BEN_TRACE_LINE(586);
  if (ben::contains_any(ev.rrule, ben::String("FREQ=DAILY"))) {
    return true;
  }
  BEN_TRACE_LINE(588);
  if (ben::contains_any(ev.rrule, ben::String("BYDAY="))) {
    auto wd = data__weekday_mon0(dp.year, dp.month, dp.day);
    auto codes = ben::make_arr_or_tup(ben::String("MO"), ben::String("TU"), ben::String("WE"), ben::String("TH"), ben::String("FR"), ben::String("SA"), ben::String("SU"));
    return ben::contains_any(ev.rrule, codes[wd]);
  }
  BEN_TRACE_LINE(592);
  if (ben::contains_any(ev.rrule, ben::String("FREQ=WEEKLY"))) {
    return (((d_cur - d_ev) % static_cast<int64_t>(7LL)) == static_cast<int64_t>(0LL));
  }
  BEN_TRACE_LINE(594);
  if (ben::contains_any(ev.rrule, ben::String("FREQ=MONTHLY"))) {
    return (dp.day == sp.day);
  }
  BEN_TRACE_LINE(596);
  if (ben::contains_any(ev.rrule, ben::String("FREQ=YEARLY"))) {
    return ((dp.month == sp.month) && (dp.day == sp.day));
  }
  BEN_TRACE_LINE(598);
  return false;
}

ben::Array<CalendarEvent> data__expand_events(const AlmanacDb& db, const ben::String& from_s, const ben::String& to_s) {
  BEN_TRACE_FN("data__expand_events", "src/data.ben", 601);
  BEN_TRACE_LINE(602);
  auto fp = data__parse_dt(from_s);
  BEN_TRACE_LINE(603);
  auto tp = data__parse_dt(to_s);
  BEN_TRACE_LINE(604);
  if (((!fp.ok) || (!tp.ok))) {
    return {};
  }
  BEN_TRACE_LINE(606);
  auto f_min = data__dt_minutes(fp);
  BEN_TRACE_LINE(607);
  auto t_min = data__dt_minutes(tp);
  BEN_TRACE_LINE(608);
  auto f_day = data__days_from_civil(fp.year, fp.month, fp.day);
  BEN_TRACE_LINE(609);
  auto t_day = data__days_from_civil(tp.year, tp.month, tp.day);
  BEN_TRACE_LINE(610);
  ben::Array<CalendarEvent> out;
  BEN_TRACE_LINE(611);
  { auto __ben_iter = db.events;
  for (const auto& ev : __ben_iter) {
    if ((!data___cal_visible(db.calendars, ev.calendar))) {
      continue;
    }
    auto sp = data__parse_dt(ev.start);
    auto ep = data__parse_dt(ev.end_dt);
    if (((!sp.ok) || (!ep.ok))) {
      continue;
    }
    auto dur_min = (data__dt_minutes(ep) - data__dt_minutes(sp));
    if (ev.rrule.empty()) {
      auto s_min = data__dt_minutes(sp);
      auto e_min = data__dt_minutes(ep);
      if (((e_min > f_min) && (s_min < t_min))) {
        out.push_back(ev);
      }
    } else {
      auto d = (f_day - static_cast<int64_t>(1LL));
      int64_t guard = static_cast<int64_t>(0LL);
      while (((d <= t_day) && (guard < static_cast<int64_t>(400LL)))) {
        auto dp = data__civil_from_days(d);
        if (data___rrule_matches_day(ev, dp)) {
          auto occ_start = data__fmt_dt(dp.year, dp.month, dp.day, sp.hour, sp.minute);
          auto occ_s_min = (((d * static_cast<int64_t>(1440LL)) + (sp.hour * static_cast<int64_t>(60LL))) + sp.minute);
          auto occ_e_min = (occ_s_min + dur_min);
          if (((occ_e_min > f_min) && (occ_s_min < t_min))) {
            auto e_day = (occ_e_min / static_cast<int64_t>(1440LL));
            auto e_rem = (occ_e_min % static_cast<int64_t>(1440LL));
            if ((e_rem < static_cast<int64_t>(0LL))) {
              e_rem += static_cast<int64_t>(1440LL);
            }
            auto edp = data__civil_from_days(e_day);
            auto occ_end = data__fmt_dt(edp.year, edp.month, edp.day, (e_rem / static_cast<int64_t>(60LL)), (e_rem % static_cast<int64_t>(60LL)));
            out.push_back(CalendarEvent{ev.id, ev.calendar, ev.title, occ_start, occ_end, ev.all_day, ev.location, ben::String(""), ev.rrule, ev.url, ev.color, ev.read_only});
          }
        }
        d += static_cast<int64_t>(1LL);
        guard += static_cast<int64_t>(1LL);
      }
    }
  } }
  BEN_TRACE_LINE(656);
  return out;
}

ben::String data__events_to_json(const AlmanacDb& db, const ben::String& from_s, const ben::String& to_s, const ben::String& data_file) {
  BEN_TRACE_FN("data__events_to_json", "src/data.ben", 659);
  BEN_TRACE_LINE(660);
  ben::Array<ben::String> cal_items;
  BEN_TRACE_LINE(661);
  { auto __ben_iter = db.calendars;
  for (const auto& c : __ben_iter) {
    cal_items.push_back(json__obj(ben::make_arr_or_tup(json__kv(ben::String("id"), c.id), json__kv(ben::String("name"), c.name), json__kv(ben::String("color"), c.color), json__kv_bool(ben::String("visible"), c.visible))));
  } }
  BEN_TRACE_LINE(668);
  auto occs = data__expand_events(db, from_s, to_s);
  BEN_TRACE_LINE(669);
  ben::Array<ben::String> ev_items;
  BEN_TRACE_LINE(670);
  { auto __ben_iter = occs;
  for (const auto& e : __ben_iter) {
    ev_items.push_back(json__obj(ben::make_arr_or_tup(json__kv_int(ben::String("id"), e.id), json__kv(ben::String("title"), e.title), json__kv(ben::String("start"), e.start), json__kv(ben::String("end"), e.end_dt), json__kv_bool(ben::String("allDay"), e.all_day), json__kv(ben::String("location"), e.location), json__kv(ben::String("calendar"), e.calendar), json__kv(ben::String("color"), e.color), json__kv_bool(ben::String("repeats"), (!e.rrule.empty())), json__kv(ben::String("occurrence"), e.start), json__kv_bool(ben::String("virtual"), false), json__kv_bool(ben::String("readOnly"), e.read_only), json__kv(ben::String("url"), e.url))));
  } }
  BEN_TRACE_LINE(686);
  return json__obj(ben::make_arr_or_tup(json__kv(ben::String("dataFile"), data_file), json__kv(ben::String("from"), from_s), json__kv(ben::String("to"), to_s), (ben::String("\"calendars\":") + ben::to_str(json__arr(cal_items))), (ben::String("\"events\":") + ben::to_str(json__arr(ev_items)))));
}

AlmanacDb data__load_saved_db() {
  BEN_TRACE_FN("data__load_saved_db", "src/data.ben", 695);
  BEN_TRACE_LINE(696);
  auto p = (ben::to_str(data__data_dir()) + ben::String("/data.json"));
  BEN_TRACE_LINE(697);
  if ((!fs__path_exists(p))) {
    return data__empty_db();
  }
  BEN_TRACE_LINE(699);
  auto raw = ben::or_else(fs__read_text(p), ben::String(""));
  BEN_TRACE_LINE(700);
  if (raw.trim().empty()) {
    return data__empty_db();
  }
  BEN_TRACE_LINE(703);
  auto db = data__empty_db();
  BEN_TRACE_LINE(704);
  auto cfg = json__parse(raw);
  BEN_TRACE_LINE(705);
  auto app_s = ben::or_else(Json__as_str(Json__get(cfg, ben::String("appearance"))), ben::String(""));
  BEN_TRACE_LINE(706);
  if (((app_s == ben::String("dark")) || (app_s == ben::String("light")))) {
    db.settings.appearance = ben::move(app_s);
  }
  BEN_TRACE_LINE(708);
  return db;
}

void data__save_settings_json(const AlmanacSettings& s) {
  BEN_TRACE_FN("data__save_settings_json", "src/data.ben", 710);
  BEN_TRACE_LINE(711);
  auto dir = data__data_dir();
  BEN_TRACE_LINE(712);
  (void)(fs__mkdir_p(dir));
  BEN_TRACE_LINE(713);
  auto body = json__obj(ben::make_arr_or_tup(json__kv(ben::String("appearance"), s.appearance), json__kv(ben::String("layout_mode"), s.layout_mode), json__kv_int(ben::String("week_start"), s.week_start), json__kv_bool(ben::String("compact_list"), s.compact_list), json__kv_bool(ben::String("conversations"), s.conversations), json__kv_bool(ben::String("load_remote"), s.load_remote), json__kv_bool(ben::String("smart_folders"), s.smart_folders)));
  BEN_TRACE_LINE(722);
  (void)(fs__write_text((ben::to_str(dir) + ben::String("/settings.json")), body));
  BEN_TRACE_LINE(723);
  ben::Unit{};
}

