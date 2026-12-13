#include "ben_common.hpp"

bool desktop___text_match(const ben::String& hay, const RuleCondition& c) {
  BEN_TRACE_FN("desktop___text_match", "src/desktop.ben", 36);
  BEN_TRACE_LINE(37);
  auto h = hay.to_lower();
  BEN_TRACE_LINE(38);
  auto v = c.value.to_lower();
  BEN_TRACE_LINE(39);
  if ((c.op == ben::String("not_contains"))) {
    return (!ben::contains_any(h, v));
  }
  BEN_TRACE_LINE(41);
  if ((c.op == ben::String("is"))) {
    return (h.trim() == v.trim());
  }
  BEN_TRACE_LINE(43);
  if ((c.op == ben::String("begins"))) {
    return ben::str_starts_with(h, v);
  }
  BEN_TRACE_LINE(45);
  if ((c.op == ben::String("ends"))) {
    return ben::str_ends_with(h, v);
  }
  BEN_TRACE_LINE(47);
  return ben::contains_any(h, v);
}

bool desktop__message_matches_condition(const MailMessage& m, const RuleCondition& c) {
  BEN_TRACE_FN("desktop__message_matches_condition", "src/desktop.ben", 49);
  BEN_TRACE_LINE(50);
  if ((c.field == ben::String("from"))) {
    return desktop___text_match((ben::to_str(m.from_name) + ben::String(" ") + ben::to_str(m.from_email)), c);
  }
  BEN_TRACE_LINE(52);
  if ((c.field == ben::String("to"))) {
    return desktop___text_match(m.to, c);
  }
  BEN_TRACE_LINE(54);
  if ((c.field == ben::String("cc"))) {
    return desktop___text_match(m.cc, c);
  }
  BEN_TRACE_LINE(56);
  if ((c.field == ben::String("subject"))) {
    return desktop___text_match(m.subject, c);
  }
  BEN_TRACE_LINE(58);
  if ((c.field == ben::String("body"))) {
    return desktop___text_match(m.body, c);
  }
  BEN_TRACE_LINE(60);
  if ((c.field == ben::String("any"))) {
    return desktop___text_match((ben::to_str(m.from_name) + ben::String(" ") + ben::to_str(m.from_email) + ben::String(" ") + ben::to_str(m.to) + ben::String(" ") + ben::to_str(m.subject) + ben::String(" ") + ben::to_str(m.body)), c);
  }
  BEN_TRACE_LINE(62);
  if ((c.field == ben::String("unread"))) {
    return (!m.is_read);
  }
  BEN_TRACE_LINE(64);
  if ((c.field == ben::String("flagged"))) {
    return m.flagged;
  }
  BEN_TRACE_LINE(66);
  if ((c.field == ben::String("attachments"))) {
    return (!m.attachments.empty());
  }
  BEN_TRACE_LINE(68);
  return false;
}

bool desktop__rule_matches_message(const MailMessage& m, const ben::Array<RuleCondition>& conds, bool match_all) {
  BEN_TRACE_FN("desktop__rule_matches_message", "src/desktop.ben", 70);
  BEN_TRACE_LINE(71);
  if (conds.empty()) {
    return false;
  }
  BEN_TRACE_LINE(73);
  if (match_all) {
    { auto __ben_iter = conds;
    for (const auto& c : __ben_iter) {
      if ((!desktop__message_matches_condition(m, c))) {
        return false;
      }
    } }
    return true;
  }
  BEN_TRACE_LINE(78);
  { auto __ben_iter = conds;
  for (const auto& c : __ben_iter) {
    if (desktop__message_matches_condition(m, c)) {
      return true;
    }
  } }
  BEN_TRACE_LINE(81);
  return false;
}

int64_t desktop__apply_mail_rules(AlmanacDb& db, const ben::Array<MailRule>& rules) {
  BEN_TRACE_FN("desktop__apply_mail_rules", "src/desktop.ben", 83);
  BEN_TRACE_LINE(84);
  int64_t affected = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(85);
  { auto __ben_iter = rules;
  for (const auto& r : __ben_iter) {
    if ((!r.enabled)) {
      continue;
    }
    int64_t i = static_cast<int64_t>(0LL);
    while ((i < __ben_field_or_len(db.messages))) {
      auto m = db.messages[i];
      if (desktop__rule_matches_message(m, r.conditions, r.match_all)) {
        { auto __ben_iter = r.actions;
        for (const auto& act : __ben_iter) {
          if (((act.kind == ben::String("move")) && (!act.value.empty()))) {
            m.folder = act.value;
          } else {
            if ((act.kind == ben::String("flag"))) {
              m.flagged = true;
            } else {
              if ((act.kind == ben::String("read"))) {
                m.is_read = true;
              } else {
                if ((act.kind == ben::String("junk"))) {
                  m.folder = ben::String("local/junk");
                } else {
                  if ((act.kind == ben::String("delete"))) {
                    m.folder = ben::String("local/trash");
                  }
                }
              }
            }
          }
        } }
        db.messages.set(i, m);
        affected += static_cast<int64_t>(1LL);
      }
      i += static_cast<int64_t>(1LL);
    }
  } }
  BEN_TRACE_LINE(106);
  return affected;
}

ben::Array<MailRule> desktop__default_mail_rules() {
  BEN_TRACE_FN("desktop__default_mail_rules", "src/desktop.ben", 108);
  BEN_TRACE_LINE(109);
  return ben::make_arr_or_tup(MailRule{ben::String("rule-newsletters"), ben::String("Newsletters to Archive"), false, false, [&]() { auto _v0 = RuleCondition{ben::String("subject"), ben::String("contains"), ben::String("newsletter")}; ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }(), [&]() { auto _v0 = RuleAction{ben::String("move"), ben::String("local/archive")}; ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()}, MailRule{ben::String("rule-urgent"), ben::String("Flag Urgent Messages"), true, false, [&]() { auto _v0 = RuleCondition{ben::String("subject"), ben::String("contains"), ben::String("urgent")}; ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }(), [&]() { auto _v0 = RuleAction{ben::String("flag"), ben::String("")}; ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()});
}

ben::Array<ben::String> desktop__thunderbird_base_dirs() {
  BEN_TRACE_FN("desktop__thunderbird_base_dirs", "src/desktop.ben", 136);
  BEN_TRACE_LINE(137);
  auto h = env__get_env_or(ben::String("HOME"), ben::String("/tmp"));
  BEN_TRACE_LINE(138);
  return ben::make_arr_or_tup((ben::to_str(h) + ben::String("/.thunderbird")), (ben::to_str(h) + ben::String("/.var/app/org.mozilla.Thunderbird/.thunderbird")), (ben::to_str(h) + ben::String("/snap/thunderbird/common/.thunderbird")));
}

ben::String desktop__thunderbird_profile_path() {
  BEN_TRACE_FN("desktop__thunderbird_profile_path", "src/desktop.ben", 144);
  BEN_TRACE_LINE(145);
  { auto __ben_iter = desktop__thunderbird_base_dirs();
  for (const auto& base : __ben_iter) {
    auto ini = (ben::to_str(base) + ben::String("/profiles.ini"));
    if (fs__path_exists(ini)) {
      auto txt = ben::or_else(fs__read_text(ini), ben::String(""));
      { auto __ben_iter = ben::RsValue::field_or_lines(txt);
      for (const auto& line : __ben_iter) {
        auto t = line.trim();
        if (ben::str_starts_with(t, ben::String("Path="))) {
          auto rel = ben::ben_slice(t, static_cast<int64_t>(5LL), static_cast<int64_t>(t.size())).trim();
          if (ben::str_starts_with(rel, ben::String("/"))) {
            if (fs__path_exists(rel)) {
              return rel;
            }
          } else {
            auto cand = (ben::to_str(base) + ben::String("/") + ben::to_str(rel));
            if (fs__path_exists(cand)) {
              return cand;
            }
          }
        }
      } }
    }
  } }
  BEN_TRACE_LINE(160);
  return ben::String("");
}

ben::String desktop__mailspring_config_dir() {
  BEN_TRACE_FN("desktop__mailspring_config_dir", "src/desktop.ben", 162);
  BEN_TRACE_LINE(163);
  auto h = env__get_env_or(ben::String("HOME"), ben::String("/tmp"));
  BEN_TRACE_LINE(164);
  auto cands = ben::make_arr_or_tup((ben::to_str(h) + ben::String("/.config/Mailspring")), (ben::to_str(h) + ben::String("/.var/app/com.getmailspring.Mailspring/config/Mailspring")));
  BEN_TRACE_LINE(165);
  { auto __ben_iter = cands;
  for (const auto& c : __ben_iter) {
    if (fs__path_exists(c)) {
      return c;
    }
  } }
  BEN_TRACE_LINE(168);
  return ben::String("");
}

ben::String desktop___extract_js_pref_str(const ben::String& line) {
  BEN_TRACE_FN("desktop___extract_js_pref_str", "src/desktop.ben", 170);
  BEN_TRACE_LINE(171);
  auto q1 = ben::or_else(line.find(ben::String(", \"")), (-static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(172);
  if ((q1 < static_cast<int64_t>(0LL))) {
    return ben::String("");
  }
  BEN_TRACE_LINE(174);
  auto rest = ben::ben_slice(line, (q1 + static_cast<int64_t>(3LL)), static_cast<int64_t>(line.size()));
  BEN_TRACE_LINE(175);
  auto q2 = ben::or_else(rest.find(ben::String("\"")), (-static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(176);
  if ((q2 < static_cast<int64_t>(0LL))) {
    return ben::String("");
  }
  BEN_TRACE_LINE(178);
  return ben::ben_slice(rest, static_cast<int64_t>(0LL), q2);
}

ben::Array<ImportedAccountHint> desktop__parse_thunderbird_prefs(const ben::String& prefs_js) {
  BEN_TRACE_FN("desktop__parse_thunderbird_prefs", "src/desktop.ben", 180);
  BEN_TRACE_LINE(181);
  ben::Array<ImportedAccountHint> out;
  BEN_TRACE_LINE(182);
  ben::Array<ben::String> emails;
  BEN_TRACE_LINE(183);
  ben::Array<ben::String> names;
  BEN_TRACE_LINE(184);
  ben::Array<ben::String> hosts;
  BEN_TRACE_LINE(185);
  { auto __ben_iter = ben::RsValue::field_or_lines(prefs_js);
  for (const auto& raw : __ben_iter) {
    auto line = raw.trim();
    if ((ben::contains_any(line, ben::String("mail.identity.")) && ben::contains_any(line, ben::String(".useremail")))) {
      auto em = desktop___extract_js_pref_str(line);
      if ((!em.empty())) {
        emails.push_back(em);
      }
    } else {
      if ((ben::contains_any(line, ben::String("mail.identity.")) && ben::contains_any(line, ben::String(".fullName")))) {
        auto nm = desktop___extract_js_pref_str(line);
        if ((!nm.empty())) {
          names.push_back(nm);
        }
      } else {
        if ((ben::contains_any(line, ben::String("mail.server.")) && ben::contains_any(line, ben::String(".hostname")))) {
          auto hn = desktop___extract_js_pref_str(line);
          if ((!hn.empty())) {
            hosts.push_back(hn);
          }
        }
      }
    }
  } }
  BEN_TRACE_LINE(199);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(200);
  while ((i < __ben_field_or_len(emails))) {
    auto nm = emails[i];
    if ((i < __ben_field_or_len(names))) {
      nm = names[i];
    }
    auto hn = ben::String("");
    if ((i < __ben_field_or_len(hosts))) {
      hn = hosts[i];
    }
    out.push_back(ImportedAccountHint{nm, emails[i], hn, ben::String("Thunderbird")});
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(209);
  return out;
}

ben::String desktop__instance_lock_path() {
  BEN_TRACE_FN("desktop__instance_lock_path", "src/desktop.ben", 213);
  BEN_TRACE_LINE(214);
  auto rt = env__get_env_or(ben::String("XDG_RUNTIME_DIR"), ben::String("/tmp"));
  BEN_TRACE_LINE(215);
  return (ben::to_str(rt) + ben::String("/almanac-ben.lock"));
}

ben::String desktop__instance_socket_path() {
  BEN_TRACE_FN("desktop__instance_socket_path", "src/desktop.ben", 217);
  BEN_TRACE_LINE(218);
  auto rt = env__get_env_or(ben::String("XDG_RUNTIME_DIR"), ben::String("/tmp"));
  BEN_TRACE_LINE(219);
  return (ben::to_str(rt) + ben::String("/almanac-ben.sock"));
}

ben::String desktop__kwin_desktop_entry(const ben::String& exec_path) {
  BEN_TRACE_FN("desktop__kwin_desktop_entry", "src/desktop.ben", 221);
  BEN_TRACE_LINE(222);
  return (ben::String("[Desktop Entry]\nType=Application\nName=Almanac\nComment=Mail, Calendar and Contacts\nExec=") + ben::to_str(exec_path) + ben::String(" %u\nIcon=almanac\nCategories=Office;Email;Calendar;ContactManagement;\nMimeType=x-scheme-handler/mailto;text/calendar;text/vcard;\nStartupNotify=true\n"));
}

void desktop__save_accounts_json(const ben::Array<MailAccount>& accts) {
  BEN_TRACE_FN("desktop__save_accounts_json", "src/desktop.ben", 226);
  BEN_TRACE_LINE(227);
  auto dir = data__data_dir();
  BEN_TRACE_LINE(228);
  (void)(fs__mkdir_p(dir));
  BEN_TRACE_LINE(229);
  ben::Array<ben::String> lines;
  BEN_TRACE_LINE(230);
  { auto __ben_iter = accts;
  for (const auto& a : __ben_iter) {
    lines.push_back(json__obj(ben::make_arr_or_tup(json__kv(ben::String("id"), a.id), json__kv(ben::String("name"), a.name), json__kv(ben::String("email"), a.email), json__kv(ben::String("source"), a.source), json__kv(ben::String("provider"), a.provider), json__kv_int(ben::String("messages"), a.messages), json__kv_int(ben::String("events"), a.events), json__kv_int(ben::String("contacts"), a.contacts), json__kv(ben::String("last_sync"), a.last_sync))));
  } }
  BEN_TRACE_LINE(242);
  (void)(fs__write_text((ben::to_str(dir) + ben::String("/accounts.jsonl")), ben::str_join(lines, ben::String("\n"))));
  BEN_TRACE_LINE(243);
  ben::Unit{};
}

ben::Array<MailAccount> desktop__load_accounts_json() {
  BEN_TRACE_FN("desktop__load_accounts_json", "src/desktop.ben", 245);
  BEN_TRACE_LINE(246);
  auto p = (ben::to_str(data__data_dir()) + ben::String("/accounts.jsonl"));
  BEN_TRACE_LINE(247);
  if ((!fs__path_exists(p))) {
    return {};
  }
  BEN_TRACE_LINE(249);
  auto raw = ben::or_else(fs__read_text(p), ben::String(""));
  BEN_TRACE_LINE(250);
  ben::Array<MailAccount> out;
  BEN_TRACE_LINE(251);
  { auto __ben_iter = ben::RsValue::field_or_lines(raw);
  for (const auto& line_raw : __ben_iter) {
    auto line = line_raw.trim();
    if (line.empty()) {
      continue;
    }
    auto v = json__parse(line);
    auto id = ben::or_else(Json__as_str(Json__get(v, ben::String("id"))), ben::String(""));
    auto email = ben::or_else(Json__as_str(Json__get(v, ben::String("email"))), ben::String(""));
    if (((!id.empty()) && (!email.empty()))) {
      out.push_back(MailAccount{id, ben::or_else(Json__as_str(Json__get(v, ben::String("name"))), email), email, ben::or_else(Json__as_str(Json__get(v, ben::String("source"))), ben::String("local")), ben::or_else(Json__as_str(Json__get(v, ben::String("provider"))), ben::String("imap")), ben::or_else(Json__as_i64(Json__get(v, ben::String("messages"))), static_cast<int64_t>(0LL)), ben::or_else(Json__as_i64(Json__get(v, ben::String("events"))), static_cast<int64_t>(0LL)), ben::or_else(Json__as_i64(Json__get(v, ben::String("contacts"))), static_cast<int64_t>(0LL)), ben::or_else(Json__as_str(Json__get(v, ben::String("last_sync"))), ben::String("")), ben::String("")});
    }
  } }
  BEN_TRACE_LINE(271);
  return out;
}

