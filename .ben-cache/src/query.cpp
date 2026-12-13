#include "ben_common.hpp"

bool query__msg_matches_query(const MailMessage& m, const ben::String& raw_q) {
  BEN_TRACE_FN("query__msg_matches_query", "src/query.ben", 7);
  BEN_TRACE_LINE(8);
  auto q = raw_q.trim().to_lower();
  BEN_TRACE_LINE(9);
  if (q.empty()) {
    return true;
  }
  BEN_TRACE_LINE(11);
  auto tokens = ben::str_split(q, ben::String(" "));
  BEN_TRACE_LINE(12);
  { auto __ben_iter = tokens;
  for (const auto& tok : __ben_iter) {
    if (tok.empty()) {
      continue;
    }
    if ((tok == ben::String("is:unread"))) {
      if (m.is_read) {
        return false;
      }
    } else {
      if ((tok == ben::String("is:read"))) {
        if ((!m.is_read)) {
          return false;
        }
      } else {
        if (((tok == ben::String("is:flagged")) || (tok == ben::String("is:starred")))) {
          if ((!m.flagged)) {
            return false;
          }
        } else {
          if ((tok == ben::String("has:attachment"))) {
            if (m.attachments.empty()) {
              return false;
            }
          } else {
            if (ben::str_starts_with(tok, ben::String("from:"))) {
              auto needle = ben::ben_slice(tok, static_cast<int64_t>(5LL), static_cast<int64_t>(tok.size()));
              if (((!ben::contains_any(m.from_name.to_lower(), needle)) && (!ben::contains_any(m.from_email.to_lower(), needle)))) {
                return false;
              }
            } else {
              if (ben::str_starts_with(tok, ben::String("to:"))) {
                auto needle = ben::ben_slice(tok, static_cast<int64_t>(3LL), static_cast<int64_t>(tok.size()));
                if ((!ben::contains_any(m.to.to_lower(), needle))) {
                  return false;
                }
              } else {
                if (ben::str_starts_with(tok, ben::String("subject:"))) {
                  auto needle = ben::ben_slice(tok, static_cast<int64_t>(8LL), static_cast<int64_t>(tok.size()));
                  if ((!ben::contains_any(m.subject.to_lower(), needle))) {
                    return false;
                  }
                } else {
                  auto hay = (ben::to_str(m.from_name) + ben::String(" ") + ben::to_str(m.from_email) + ben::String(" ") + ben::to_str(m.subject) + ben::String(" ") + ben::to_str(m.body)).to_lower();
                  if ((!ben::contains_any(hay, tok))) {
                    return false;
                  }
                }
              }
            }
          }
        }
      }
    }
  } }
  BEN_TRACE_LINE(43);
  return true;
}

bool query__contact_matches_query(const Contact& c, const ben::String& raw_q) {
  BEN_TRACE_FN("query__contact_matches_query", "src/query.ben", 45);
  BEN_TRACE_LINE(46);
  auto q = raw_q.trim().to_lower();
  BEN_TRACE_LINE(47);
  if (q.empty()) {
    return true;
  }
  BEN_TRACE_LINE(49);
  auto hay = (ben::to_str(ben::RsValue::field_or_first(c)) + ben::String(" ") + ben::to_str(ben::RsValue::field_or_last(c)) + ben::String(" ") + ben::to_str(c.company) + ben::String(" ") + ben::to_str(c.email) + ben::String(" ") + ben::to_str(c.phone)).to_lower();
  BEN_TRACE_LINE(50);
  return ben::contains_any(hay, q);
}

bool query__event_matches_query(const CalendarEvent& e, const ben::String& raw_q) {
  BEN_TRACE_FN("query__event_matches_query", "src/query.ben", 52);
  BEN_TRACE_LINE(53);
  auto q = raw_q.trim().to_lower();
  BEN_TRACE_LINE(54);
  if (q.empty()) {
    return true;
  }
  BEN_TRACE_LINE(56);
  auto hay = (ben::to_str(e.title) + ben::String(" ") + ben::to_str(e.location) + ben::String(" ") + ben::to_str(e.notes)).to_lower();
  BEN_TRACE_LINE(57);
  return ben::contains_any(hay, q);
}

ben::String query__body_snippet(const ben::String& s, int64_t max_len) {
  BEN_TRACE_FN("query__body_snippet", "src/query.ben", 61);
  BEN_TRACE_LINE(62);
  auto clean = string__replace(s, ben::make_arr_or_tup(ben::String("\r\n"), ben::String(" ")));
  BEN_TRACE_LINE(63);
  clean = string__replace(clean, ben::make_arr_or_tup(ben::String("\n"), ben::String(" ")));
  BEN_TRACE_LINE(64);
  clean = string__replace(clean, ben::make_arr_or_tup(ben::String("  "), ben::String(" ")));
  BEN_TRACE_LINE(65);
  clean = clean.trim();
  BEN_TRACE_LINE(66);
  if (((__ben_field_or_len(clean) > max_len) && (max_len > static_cast<int64_t>(3LL)))) {
    return (ben::to_str(ben::ben_slice(clean, static_cast<int64_t>(0LL), (max_len - static_cast<int64_t>(1LL)))) + ben::String("…"));
  }
  BEN_TRACE_LINE(68);
  return clean;
}

ben::String query__initials(const ben::String& name) {
  BEN_TRACE_FN("query__initials", "src/query.ben", 70);
  BEN_TRACE_LINE(71);
  auto parts = ben::str_split(name.trim(), ben::String(" "));
  BEN_TRACE_LINE(72);
  auto out = ben::String("");
  BEN_TRACE_LINE(73);
  { auto __ben_iter = parts;
  for (const auto& p : __ben_iter) {
    auto t = p.trim();
    if ((!t.empty())) {
      out += ben::ben_slice(t, static_cast<int64_t>(0LL), static_cast<int64_t>(1LL)).to_upper();
      if ((__ben_field_or_len(out) >= static_cast<int64_t>(2LL))) {
        break;
      }
    }
  } }
  BEN_TRACE_LINE(79);
  if (out.empty()) {
    return ben::String("?");
  }
  BEN_TRACE_LINE(81);
  return out;
}

ben::String query__event_to_ics(const CalendarEvent& ev) {
  BEN_TRACE_FN("query__event_to_ics", "src/query.ben", 85);
  BEN_TRACE_LINE(86);
  auto s0 = string__replace(ev.start, ben::make_arr_or_tup(ben::String("-"), ben::String("")));
  BEN_TRACE_LINE(87);
  auto s_clean = string__replace(s0, ben::make_arr_or_tup(ben::String(":"), ben::String("")));
  BEN_TRACE_LINE(88);
  auto e0 = string__replace(ev.end_dt, ben::make_arr_or_tup(ben::String("-"), ben::String("")));
  BEN_TRACE_LINE(89);
  auto e_clean = string__replace(e0, ben::make_arr_or_tup(ben::String(":"), ben::String("")));
  BEN_TRACE_LINE(90);
  ben::Array<ben::String> lines = ben::make_arr_or_tup(ben::String("BEGIN:VCALENDAR"), ben::String("VERSION:2.0"), ben::String("PRODID:-//Almanac//BenLang//EN"), ben::String("BEGIN:VEVENT"), (ben::String("UID:almanac-") + ben::to_str(ev.id) + ben::String("@local")), (ben::String("DTSTART:") + ben::to_str(s_clean) + ben::String("00")), (ben::String("DTEND:") + ben::to_str(e_clean) + ben::String("00")), (ben::String("SUMMARY:") + ben::to_str(ev.title)));
  BEN_TRACE_LINE(100);
  if ((!ev.location.empty())) {
    lines.push_back((ben::String("LOCATION:") + ben::to_str(ev.location)));
  }
  BEN_TRACE_LINE(102);
  if ((!ev.rrule.empty())) {
    lines.push_back((ben::String("RRULE:") + ben::to_str(ev.rrule)));
  }
  BEN_TRACE_LINE(104);
  lines.push_back(ben::String("END:VEVENT"));
  BEN_TRACE_LINE(105);
  lines.push_back(ben::String("END:VCALENDAR"));
  BEN_TRACE_LINE(106);
  return ben::str_join(lines, ben::String("\r\n"));
}

ben::String query__contact_to_vcard(const Contact& c) {
  BEN_TRACE_FN("query__contact_to_vcard", "src/query.ben", 108);
  BEN_TRACE_LINE(109);
  ben::Array<ben::String> lines = ben::make_arr_or_tup(ben::String("BEGIN:VCARD"), ben::String("VERSION:3.0"), (ben::String("FN:") + ben::to_str(ben::RsValue::field_or_first(c)) + ben::String(" ") + ben::to_str(ben::RsValue::field_or_last(c))), (ben::String("N:") + ben::to_str(ben::RsValue::field_or_last(c)) + ben::String(";") + ben::to_str(ben::RsValue::field_or_first(c)) + ben::String(";;;")));
  BEN_TRACE_LINE(115);
  if ((!c.company.empty())) {
    lines.push_back((ben::String("ORG:") + ben::to_str(c.company)));
  }
  BEN_TRACE_LINE(117);
  if ((!c.email.empty())) {
    lines.push_back((ben::String("EMAIL;TYPE=HOME:") + ben::to_str(c.email)));
  }
  BEN_TRACE_LINE(119);
  if ((!c.phone.empty())) {
    lines.push_back((ben::String("TEL;TYPE=CELL:") + ben::to_str(c.phone)));
  }
  BEN_TRACE_LINE(121);
  lines.push_back(ben::String("END:VCARD"));
  BEN_TRACE_LINE(122);
  return ben::str_join(lines, ben::String("\r\n"));
}

ben::String query__extract_otp_code(const ben::String& text) {
  BEN_TRACE_FN("query__extract_otp_code", "src/query.ben", 126);
  BEN_TRACE_LINE(128);
  auto n = __ben_field_or_len(text);
  BEN_TRACE_LINE(129);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(130);
  int64_t run = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(131);
  int64_t start = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(132);
  while ((i < n)) {
    auto b = ben::str_byte_at(text, i);
    if (((b >= static_cast<int64_t>(48LL)) && (b <= static_cast<int64_t>(57LL)))) {
      if ((run == static_cast<int64_t>(0LL))) {
        start = i;
      }
      run += static_cast<int64_t>(1LL);
    } else {
      if ((run == static_cast<int64_t>(6LL))) {
        return ben::ben_slice(text, start, (start + static_cast<int64_t>(6LL)));
      }
      run = static_cast<int64_t>(0LL);
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(143);
  if ((run == static_cast<int64_t>(6LL))) {
    return ben::ben_slice(text, start, (start + static_cast<int64_t>(6LL)));
  }
  BEN_TRACE_LINE(145);
  return ben::String("");
}

int64_t query__junk_score_percent(const MailMessage& m) {
  BEN_TRACE_FN("query__junk_score_percent", "src/query.ben", 147);
  BEN_TRACE_LINE(148);
  auto low = (ben::to_str(m.subject) + ben::String(" ") + ben::to_str(m.body)).to_lower();
  BEN_TRACE_LINE(149);
  int64_t score = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(150);
  if ((ben::contains_any(low, ben::String("won!!!")) || ben::contains_any(low, ben::String("claim your prize")))) {
    score += static_cast<int64_t>(75LL);
  }
  BEN_TRACE_LINE(152);
  if (ben::contains_any(low, ben::String("click here"))) {
    score += static_cast<int64_t>(20LL);
  }
  BEN_TRACE_LINE(154);
  if (ben::contains_any(m.from_email, ben::String("spam."))) {
    score += static_cast<int64_t>(50LL);
  }
  BEN_TRACE_LINE(156);
  if ((score > static_cast<int64_t>(100LL))) {
    score = static_cast<int64_t>(100LL);
  }
  BEN_TRACE_LINE(158);
  return score;
}

