#include "ben_common.hpp"

SmimeInfo security__smime_inspect(const ben::Array<ben::String>& attachments, const ben::String& content_type) {
  BEN_TRACE_FN("security__smime_inspect", "src/security.ben", 13);
  BEN_TRACE_LINE(14);
  auto ct = content_type.to_lower();
  BEN_TRACE_LINE(15);
  auto is_signed = ((ben::contains_any(ct, ben::String("pkcs7-signature")) || ben::contains_any(ct, ben::String("x-pkcs7-signature"))) || ben::contains_any(ct, ben::String("signed")));
  BEN_TRACE_LINE(16);
  auto is_encrypted = (ben::contains_any(ct, ben::String("pkcs7-mime")) || ben::contains_any(ct, ben::String("enveloped-data")));
  BEN_TRACE_LINE(17);
  { auto __ben_iter = attachments;
  for (const auto& a : __ben_iter) {
    auto al = a.to_lower();
    if ((ben::str_ends_with(al, ben::String(".p7s")) || (al == ben::String("smime.p7s")))) {
      is_signed = true;
    }
    if ((ben::str_ends_with(al, ben::String(".p7m")) || (al == ben::String("smime.p7m")))) {
      is_encrypted = true;
    }
  } }
  BEN_TRACE_LINE(23);
  auto kind = ben::String("none");
  BEN_TRACE_LINE(24);
  if (is_encrypted) {
    kind = ben::String("encrypted");
  } else {
    if (is_signed) {
      kind = ben::String("signed");
    }
  }
  BEN_TRACE_LINE(28);
  return SmimeInfo{ben::move(kind), ben::move(is_signed), ben::move(is_encrypted)};
}

PgpInfo security__pgp_inspect(const ben::String& body, const ben::Array<ben::String>& attachments) {
  BEN_TRACE_FN("security__pgp_inspect", "src/security.ben", 38);
  BEN_TRACE_LINE(39);
  auto is_signed = ben::contains_any(body, ben::String("-----BEGIN PGP SIGNED MESSAGE-----"));
  BEN_TRACE_LINE(40);
  auto is_encrypted = ben::contains_any(body, ben::String("-----BEGIN PGP MESSAGE-----"));
  BEN_TRACE_LINE(41);
  auto pubkey = ben::contains_any(body, ben::String("-----BEGIN PGP PUBLIC KEY BLOCK-----"));
  BEN_TRACE_LINE(42);
  { auto __ben_iter = attachments;
  for (const auto& a : __ben_iter) {
    auto al = a.to_lower();
    if (((al == ben::String("signature.asc")) || ben::str_ends_with(al, ben::String(".sig")))) {
      is_signed = true;
    }
    if ((ben::str_ends_with(al, ben::String(".pgp")) || ben::str_ends_with(al, ben::String(".gpg")))) {
      is_encrypted = true;
    }
    if ((ben::str_ends_with(al, ben::String(".asc")) && (!is_signed))) {
      pubkey = true;
    }
  } }
  BEN_TRACE_LINE(50);
  return PgpInfo{is_signed, is_encrypted, pubkey, ((is_signed || is_encrypted) || pubkey)};
}

bool security___is_alnum(int64_t b) {
  BEN_TRACE_FN("security___is_alnum", "src/security.ben", 59);
  BEN_TRACE_LINE(60);
  return ((((b >= static_cast<int64_t>(48LL)) && (b <= static_cast<int64_t>(57LL))) || ((b >= static_cast<int64_t>(65LL)) && (b <= static_cast<int64_t>(90LL)))) || ((b >= static_cast<int64_t>(97LL)) && (b <= static_cast<int64_t>(122LL))));
}

bool security___is_digit(int64_t b) {
  BEN_TRACE_FN("security___is_digit", "src/security.ben", 62);
  BEN_TRACE_LINE(63);
  return ((b >= static_cast<int64_t>(48LL)) && (b <= static_cast<int64_t>(57LL)));
}

bool security___is_upper(int64_t b) {
  BEN_TRACE_FN("security___is_upper", "src/security.ben", 65);
  BEN_TRACE_LINE(66);
  return ((b >= static_cast<int64_t>(65LL)) && (b <= static_cast<int64_t>(90LL)));
}

bool security___has_otp_keyword(const ben::String& s) {
  BEN_TRACE_FN("security___has_otp_keyword", "src/security.ben", 68);
  BEN_TRACE_LINE(69);
  auto low = s.to_lower();
  BEN_TRACE_LINE(70);
  auto kws = ben::make_arr_or_tup(ben::String("code"), ben::String("passcode"), ben::String("pin"), ben::String("one-time"), ben::String("one time"), ben::String("otp"), ben::String("verification"), ben::String("verify"), ben::String("security"), ben::String("sign-in"), ben::String("sign in"), ben::String("log-in"), ben::String("log in"), ben::String("login"), ben::String("confirm"), ben::String("authenticate"), ben::String("2fa"), ben::String("two-factor"));
  BEN_TRACE_LINE(75);
  { auto __ben_iter = kws;
  for (const auto& k : __ben_iter) {
    if (ben::contains_any(low, k)) {
      return true;
    }
  } }
  BEN_TRACE_LINE(78);
  return false;
}

ben::String security___plausible_otp(const ben::String& raw) {
  BEN_TRACE_FN("security___plausible_otp", "src/security.ben", 80);
  BEN_TRACE_LINE(81);
  auto clean = ben::String("");
  BEN_TRACE_LINE(82);
  int64_t digits = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(83);
  int64_t uppers = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(84);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(85);
  while ((i < __ben_field_or_len(raw))) {
    auto b = ben::str_byte_at(raw, i);
    if (security___is_alnum(b)) {
      clean += ben::str_from_byte(b);
      if (security___is_digit(b)) {
        digits += static_cast<int64_t>(1LL);
      } else {
        if (security___is_upper(b)) {
          uppers += static_cast<int64_t>(1LL);
        }
      }
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(94);
  auto n = __ben_field_or_len(clean);
  BEN_TRACE_LINE(95);
  if (((n < static_cast<int64_t>(4LL)) || (n > static_cast<int64_t>(8LL)))) {
    return ben::String("");
  }
  BEN_TRACE_LINE(97);
  if ((digits == n)) {
    if (((n == static_cast<int64_t>(4LL)) && (ben::str_starts_with(clean, ben::String("19")) || ben::str_starts_with(clean, ben::String("20"))))) {
      return ben::String("");
    }
    return clean;
  }
  BEN_TRACE_LINE(101);
  if ((((n >= static_cast<int64_t>(6LL)) && (digits >= static_cast<int64_t>(2LL))) && (uppers >= static_cast<int64_t>(1LL)))) {
    return clean;
  }
  BEN_TRACE_LINE(103);
  return ben::String("");
}

ben::String security___find_otp_in_text(const ben::String& text) {
  BEN_TRACE_FN("security___find_otp_in_text", "src/security.ben", 105);
  BEN_TRACE_LINE(106);
  auto n = __ben_field_or_len(text);
  BEN_TRACE_LINE(107);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(108);
  while ((i < n)) {
    auto b = ben::str_byte_at(text, i);
    if (security___is_alnum(b)) {
      auto j = i;
      while ((j < n)) {
        auto c = ben::str_byte_at(text, j);
        if (security___is_alnum(c)) {
          j += static_cast<int64_t>(1LL);
        } else {
          if (((((((c == static_cast<int64_t>(32LL)) || (c == static_cast<int64_t>(45LL))) && ((j - i) == static_cast<int64_t>(3LL))) && ((j + static_cast<int64_t>(3LL)) < n)) && security___is_digit(ben::str_byte_at(text, (j - static_cast<int64_t>(1LL))))) && security___is_digit(ben::str_byte_at(text, (j + static_cast<int64_t>(1LL)))))) {
            j += static_cast<int64_t>(1LL);
          } else {
            break;
          }
        }
      }
      auto prev_ok = ((i == static_cast<int64_t>(0LL)) || (!security___is_alnum(ben::str_byte_at(text, (i - static_cast<int64_t>(1LL))))));
      auto next_ok = ((j >= n) || (!security___is_alnum(ben::str_byte_at(text, j))));
      if ((prev_ok && next_ok)) {
        auto cand = security___plausible_otp(ben::ben_slice(text, i, j));
        if ((!cand.empty())) {
          return cand;
        }
      }
      i = j;
    } else {
      i += static_cast<int64_t>(1LL);
    }
  }
  BEN_TRACE_LINE(129);
  return ben::String("");
}

ben::String security__extract_signin_code(const ben::String& subject, const ben::String& body) {
  BEN_TRACE_FN("security__extract_signin_code", "src/security.ben", 131);
  BEN_TRACE_LINE(132);
  if (security___has_otp_keyword(subject)) {
    auto c = security___find_otp_in_text(subject);
    if ((!c.empty())) {
      return c;
    }
  }
  BEN_TRACE_LINE(136);
  if (((!security___has_otp_keyword(body)) && (!security___has_otp_keyword(subject)))) {
    return ben::String("");
  }
  BEN_TRACE_LINE(138);
  auto lim = __ben_field_or_len(body);
  BEN_TRACE_LINE(139);
  if ((lim > static_cast<int64_t>(20000LL))) {
    lim = static_cast<int64_t>(20000LL);
  }
  BEN_TRACE_LINE(141);
  return security___find_otp_in_text(ben::ben_slice(body, static_cast<int64_t>(0LL), lim));
}

BayesModel security__bayes_new() {
  BEN_TRACE_FN("security__bayes_new", "src/security.ben", 157);
  BEN_TRACE_LINE(158);
  return BayesModel{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), {}, {}};
}

ben::Array<ben::String> security__tokenize_message(const MailMessage& m) {
  BEN_TRACE_FN("security__tokenize_message", "src/security.ben", 167);
  BEN_TRACE_LINE(168);
  auto raw = (ben::String("subj:") + ben::to_str(m.subject) + ben::String(" from:") + ben::to_str(m.from_email) + ben::String(" ") + ben::to_str(m.body)).to_lower();
  BEN_TRACE_LINE(169);
  ben::Array<ben::String> toks;
  BEN_TRACE_LINE(170);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(171);
  auto n = __ben_field_or_len(raw);
  BEN_TRACE_LINE(172);
  while ((i < n)) {
    auto b = ben::str_byte_at(raw, i);
    if (((((b >= static_cast<int64_t>(97LL)) && (b <= static_cast<int64_t>(122LL))) || ((b >= static_cast<int64_t>(48LL)) && (b <= static_cast<int64_t>(57LL)))) || (b == static_cast<int64_t>(58LL)))) {
      auto j = (i + static_cast<int64_t>(1LL));
      while ((j < n)) {
        auto c = ben::str_byte_at(raw, j);
        if (((((((c >= static_cast<int64_t>(97LL)) && (c <= static_cast<int64_t>(122LL))) || ((c >= static_cast<int64_t>(48LL)) && (c <= static_cast<int64_t>(57LL)))) || (c == static_cast<int64_t>(58LL))) || (c == static_cast<int64_t>(95LL))) || (c == static_cast<int64_t>(45LL)))) {
          j += static_cast<int64_t>(1LL);
        } else {
          break;
        }
      }
      auto w = ben::ben_slice(raw, i, j);
      if (((__ben_field_or_len(w) >= static_cast<int64_t>(3LL)) && (__ben_field_or_len(w) <= static_cast<int64_t>(32LL)))) {
        auto seen = false;
        { auto __ben_iter = toks;
        for (const auto& t : __ben_iter) {
          if ((t == w)) {
            seen = true;
            break;
          }
        } }
        if ((!seen)) {
          toks.push_back(w);
        }
      }
      i = j;
    } else {
      i += static_cast<int64_t>(1LL);
    }
  }
  BEN_TRACE_LINE(194);
  return toks;
}

void security___inc_word(ben::Array<WordCount>& list, const ben::String& w) {
  BEN_TRACE_FN("security___inc_word", "src/security.ben", 196);
  BEN_TRACE_LINE(197);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(198);
  while ((i < __ben_field_or_len(list))) {
    if ((list[i].word == w)) {
      auto wc = list[i];
      wc.count += static_cast<int64_t>(1LL);
      list.set(i, wc);
      return;
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(205);
  list.push_back(WordCount{w, static_cast<int64_t>(1LL)});
}

int64_t security___get_count(const ben::Array<WordCount>& list, const ben::String& w) {
  BEN_TRACE_FN("security___get_count", "src/security.ben", 207);
  BEN_TRACE_LINE(208);
  { auto __ben_iter = list;
  for (const auto& wc : __ben_iter) {
    if ((wc.word == w)) {
      return ben::RsValue::field_or_count(wc);
    }
  } }
  BEN_TRACE_LINE(211);
  return static_cast<int64_t>(0LL);
}

void security__bayes_learn(BayesModel& model, const MailMessage& m, bool is_spam) {
  BEN_TRACE_FN("security__bayes_learn", "src/security.ben", 213);
  BEN_TRACE_LINE(214);
  auto toks = security__tokenize_message(m);
  BEN_TRACE_LINE(215);
  if (is_spam) {
    model.spam_docs += static_cast<int64_t>(1LL);
    { auto __ben_iter = toks;
    for (const auto& t : __ben_iter) {
      security___inc_word(model.spam_words, t);
      model.spam_total += static_cast<int64_t>(1LL);
    } }
  } else {
    model.ham_docs += static_cast<int64_t>(1LL);
    { auto __ben_iter = toks;
    for (const auto& t : __ben_iter) {
      security___inc_word(model.ham_words, t);
      model.ham_total += static_cast<int64_t>(1LL);
    } }
  }
}

int64_t security__bayes_score_percent(const BayesModel& model, const MailMessage& m) {
  BEN_TRACE_FN("security__bayes_score_percent", "src/security.ben", 226);
  BEN_TRACE_LINE(227);
  if (((model.spam_docs == static_cast<int64_t>(0LL)) || (model.ham_docs == static_cast<int64_t>(0LL)))) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(229);
  auto toks = security__tokenize_message(m);
  BEN_TRACE_LINE(230);
  int64_t spam_hits = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(231);
  int64_t ham_hits = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(232);
  { auto __ben_iter = toks;
  for (const auto& t : __ben_iter) {
    auto sc = security___get_count(model.spam_words, t);
    auto hc = security___get_count(model.ham_words, t);
    if ((sc > hc)) {
      spam_hits += static_cast<int64_t>(1LL);
    } else {
      if ((hc > sc)) {
        ham_hits += static_cast<int64_t>(1LL);
      }
    }
  } }
  BEN_TRACE_LINE(239);
  auto total = (spam_hits + ham_hits);
  BEN_TRACE_LINE(240);
  if ((total == static_cast<int64_t>(0LL))) {
    return static_cast<int64_t>(50LL);
  }
  BEN_TRACE_LINE(242);
  return ((spam_hits * static_cast<int64_t>(100LL)) / total);
}

ben::String security___header_val(const ben::String& headers, const ben::String& target) {
  BEN_TRACE_FN("security___header_val", "src/security.ben", 254);
  BEN_TRACE_LINE(255);
  auto tlow = target.to_lower();
  BEN_TRACE_LINE(256);
  auto val = ben::String("");
  BEN_TRACE_LINE(257);
  auto found = false;
  BEN_TRACE_LINE(258);
  { auto __ben_iter = ben::RsValue::field_or_lines(headers);
  for (const auto& line_raw : __ben_iter) {
    auto line = string__replace(line_raw, ben::make_arr_or_tup(ben::String("\r"), ben::String("")));
    if (line.empty()) {
      break;
    }
    if ((ben::str_starts_with(line, ben::String(" ")) || ben::str_starts_with(line, ben::String("\t")))) {
      if (found) {
        val = (ben::to_str(val) + ben::String(" ") + ben::to_str(line.trim()));
      }
      continue;
    }
    if (found) {
      break;
    }
    auto col = ben::or_else(line.find(ben::String(":")), (-static_cast<int64_t>(1LL)));
    if ((col > static_cast<int64_t>(0LL))) {
      auto k = ben::ben_slice(line, static_cast<int64_t>(0LL), col).trim().to_lower();
      if ((k == tlow)) {
        val = ben::ben_slice(line, (col + static_cast<int64_t>(1LL)), static_cast<int64_t>(line.size())).trim();
        found = true;
      }
    }
  } }
  BEN_TRACE_LINE(274);
  return val;
}

ListUnsubscribeInfo security__parse_list_unsubscribe(const ben::String& headers, const ben::String& from_email) {
  BEN_TRACE_FN("security__parse_list_unsubscribe", "src/security.ben", 276);
  BEN_TRACE_LINE(277);
  auto unsub = security___header_val(headers, ben::String("List-Unsubscribe"));
  BEN_TRACE_LINE(278);
  if (unsub.empty()) {
    return ListUnsubscribeInfo{false, ben::String(""), ben::String(""), ben::String(""), ben::String(""), ben::String("")};
  }
  BEN_TRACE_LINE(280);
  auto post = security___header_val(headers, ben::String("List-Unsubscribe-Post"));
  BEN_TRACE_LINE(281);
  auto mailto_u = ben::String("");
  BEN_TRACE_LINE(282);
  auto https_u = ben::String("");
  BEN_TRACE_LINE(283);
  { auto __ben_iter = ben::str_split(unsub, ben::String(","));
  for (const auto& part : __ben_iter) {
    auto p = part.trim();
    if (ben::str_starts_with(p, ben::String("<"))) {
      p = ben::ben_slice(p, static_cast<int64_t>(1LL), static_cast<int64_t>(p.size()));
    }
    if (ben::str_ends_with(p, ben::String(">"))) {
      p = ben::ben_slice(p, static_cast<int64_t>(0LL), (__ben_field_or_len(p) - static_cast<int64_t>(1LL)));
    }
    p = p.trim();
    auto low = p.to_lower();
    if ((ben::str_starts_with(low, ben::String("mailto:")) && mailto_u.empty())) {
      mailto_u = p;
    } else {
      if ((ben::str_starts_with(low, ben::String("https://")) && https_u.empty())) {
        https_u = p;
      }
    }
  } }
  BEN_TRACE_LINE(295);
  auto one_click = ben::String("");
  BEN_TRACE_LINE(296);
  auto post_clean = string__replace(post.to_lower(), ben::make_arr_or_tup(ben::String(" "), ben::String("")));
  BEN_TRACE_LINE(297);
  if (ben::contains_any(post_clean, ben::String("list-unsubscribe=one-click"))) {
    one_click = https_u;
  }
  BEN_TRACE_LINE(299);
  auto can = (((!one_click.empty()) || (!mailto_u.empty())) || (!https_u.empty()));
  BEN_TRACE_LINE(300);
  auto list_id = security___header_val(headers, ben::String("List-Id"));
  BEN_TRACE_LINE(301);
  auto lname = from_email;
  BEN_TRACE_LINE(302);
  auto lkey = from_email.trim().to_lower();
  BEN_TRACE_LINE(303);
  if ((!list_id.empty())) {
    auto lt = ben::or_else(list_id.find(ben::String("<")), (-static_cast<int64_t>(1LL)));
    auto gt = ben::or_else(list_id.find(ben::String(">")), (-static_cast<int64_t>(1LL)));
    if (((lt >= static_cast<int64_t>(0LL)) && (gt > lt))) {
      auto nm = string__replace(ben::ben_slice(list_id, static_cast<int64_t>(0LL), lt).trim(), ben::make_arr_or_tup(ben::String("\""), ben::String("")));
      auto id_s = ben::ben_slice(list_id, (lt + static_cast<int64_t>(1LL)), gt).trim().to_lower();
      if ((!id_s.empty())) {
        lkey = id_s;
      }
      if ((!nm.empty())) {
        lname = ben::move(nm);
      } else {
        if ((!id_s.empty())) {
          lname = ben::move(id_s);
        }
      }
    }
  }
  BEN_TRACE_LINE(315);
  return ListUnsubscribeInfo{ben::move(can), ben::move(lname), ben::move(lkey), ben::move(one_click), ben::move(mailto_u), ben::move(https_u)};
}

