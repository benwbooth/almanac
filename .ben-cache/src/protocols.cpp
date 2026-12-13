#include "ben_common.hpp"

ServerConfig protocols__empty_server_config(const ben::String& email) {
  BEN_TRACE_FN("protocols__empty_server_config", "src/protocols.ben", 18);
  BEN_TRACE_LINE(19);
  return ServerConfig{false, email, email, ben::String(""), static_cast<int64_t>(993LL), ben::String(""), static_cast<int64_t>(587LL), ben::String("imap"), ben::String("password"), ben::String("")};
}

ben::String protocols___email_local(const ben::String& email) {
  BEN_TRACE_FN("protocols___email_local", "src/protocols.ben", 32);
  BEN_TRACE_LINE(33);
  auto at = ben::or_else(email.find(ben::String("@")), (-static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(34);
  if ((at > static_cast<int64_t>(0LL))) {
    return ben::ben_slice(email, static_cast<int64_t>(0LL), at);
  }
  BEN_TRACE_LINE(36);
  return email;
}

ben::String protocols___email_domain(const ben::String& email) {
  BEN_TRACE_FN("protocols___email_domain", "src/protocols.ben", 38);
  BEN_TRACE_LINE(39);
  auto at = ben::or_else(email.find(ben::String("@")), (-static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(40);
  if (((at >= static_cast<int64_t>(0LL)) && ((at + static_cast<int64_t>(1LL)) < __ben_field_or_len(email)))) {
    return ben::ben_slice(email, (at + static_cast<int64_t>(1LL)), static_cast<int64_t>(email.size())).trim().to_lower();
  }
  BEN_TRACE_LINE(42);
  return ben::String("");
}

ServerConfig protocols__preset_for_email(const ben::String& email) {
  BEN_TRACE_FN("protocols__preset_for_email", "src/protocols.ben", 44);
  BEN_TRACE_LINE(45);
  auto dom = protocols___email_domain(email);
  BEN_TRACE_LINE(46);
  if (((dom == ben::String("gmail.com")) || (dom == ben::String("googlemail.com")))) {
    return ServerConfig{true, email, email, ben::String("imap.gmail.com"), static_cast<int64_t>(993LL), ben::String("smtp.gmail.com"), static_cast<int64_t>(465LL), ben::String("imap"), ben::String("oauth"), ben::String("Google (Gmail)")};
  }
  BEN_TRACE_LINE(48);
  if (((((dom == ben::String("outlook.com")) || (dom == ben::String("hotmail.com"))) || (dom == ben::String("live.com"))) || (dom == ben::String("msn.com")))) {
    return ServerConfig{true, email, email, ben::String("outlook.office365.com"), static_cast<int64_t>(993LL), ben::String("smtp.office365.com"), static_cast<int64_t>(587LL), ben::String("imap"), ben::String("oauth"), ben::String("Outlook.com")};
  }
  BEN_TRACE_LINE(50);
  if ((((dom == ben::String("icloud.com")) || (dom == ben::String("me.com"))) || (dom == ben::String("mac.com")))) {
    return ServerConfig{true, email, email, ben::String("imap.mail.me.com"), static_cast<int64_t>(993LL), ben::String("smtp.mail.mail.me.com"), static_cast<int64_t>(587LL), ben::String("imap"), ben::String("password"), ben::String("iCloud")};
  }
  BEN_TRACE_LINE(52);
  if ((((dom == ben::String("yahoo.com")) || (dom == ben::String("ymail.com"))) || (dom == ben::String("rocketmail.com")))) {
    return ServerConfig{true, email, email, ben::String("imap.mail.yahoo.com"), static_cast<int64_t>(993LL), ben::String("smtp.mail.yahoo.com"), static_cast<int64_t>(465LL), ben::String("imap"), ben::String("oauth"), ben::String("Yahoo")};
  }
  BEN_TRACE_LINE(54);
  if ((dom == ben::String("aol.com"))) {
    return ServerConfig{true, email, email, ben::String("imap.aol.com"), static_cast<int64_t>(993LL), ben::String("smtp.aol.com"), static_cast<int64_t>(465LL), ben::String("imap"), ben::String("oauth"), ben::String("AOL")};
  }
  BEN_TRACE_LINE(56);
  if (((dom == ben::String("fastmail.com")) || (dom == ben::String("fastmail.fm")))) {
    return ServerConfig{true, email, email, ben::String("imap.fastmail.com"), static_cast<int64_t>(993LL), ben::String("smtp.fastmail.com"), static_cast<int64_t>(465LL), ben::String("imap"), ben::String("password"), ben::String("Fastmail")};
  }
  BEN_TRACE_LINE(58);
  if ((((dom == ben::String("proton.me")) || (dom == ben::String("protonmail.com"))) || (dom == ben::String("pm.me")))) {
    return ServerConfig{true, email, email, ben::String("127.0.0.1"), static_cast<int64_t>(1143LL), ben::String("127.0.0.1"), static_cast<int64_t>(1025LL), ben::String("imap"), ben::String("password"), ben::String("Proton Mail Bridge")};
  }
  BEN_TRACE_LINE(60);
  if (((dom == ben::String("zoho.com")) || (dom == ben::String("zohomail.com")))) {
    return ServerConfig{true, email, email, ben::String("imap.zoho.com"), static_cast<int64_t>(993LL), ben::String("smtp.zoho.com"), static_cast<int64_t>(465LL), ben::String("imap"), ben::String("password"), ben::String("Zoho Mail")};
  }
  BEN_TRACE_LINE(62);
  return protocols__empty_server_config(email);
}

ben::String protocols___xml_tag_value(const ben::String& xml, const ben::String& tag) {
  BEN_TRACE_FN("protocols___xml_tag_value", "src/protocols.ben", 64);
  BEN_TRACE_LINE(65);
  auto open_t = (ben::String("<") + ben::to_str(tag) + ben::String(">"));
  BEN_TRACE_LINE(66);
  auto close_t = (ben::String("</") + ben::to_str(tag) + ben::String(">"));
  BEN_TRACE_LINE(67);
  auto s = ben::or_else(xml.find(open_t), (-static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(68);
  if ((s < static_cast<int64_t>(0LL))) {
    return ben::String("");
  }
  BEN_TRACE_LINE(70);
  auto start = (s + __ben_field_or_len(open_t));
  BEN_TRACE_LINE(71);
  auto rest = ben::ben_slice(xml, start, static_cast<int64_t>(xml.size()));
  BEN_TRACE_LINE(72);
  auto e = ben::or_else(rest.find(close_t), (-static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(73);
  if ((e < static_cast<int64_t>(0LL))) {
    return ben::String("");
  }
  BEN_TRACE_LINE(75);
  return ben::ben_slice(rest, static_cast<int64_t>(0LL), e).trim();
}

ben::String protocols___xml_server_block(const ben::String& xml, const ben::String& tag, const ben::String& kind) {
  BEN_TRACE_FN("protocols___xml_server_block", "src/protocols.ben", 77);
  BEN_TRACE_LINE(78);
  auto marker = (ben::String("<") + ben::to_str(tag));
  BEN_TRACE_LINE(79);
  int64_t pos = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(80);
  while ((pos < __ben_field_or_len(xml))) {
    auto sub = ben::ben_slice(xml, pos, static_cast<int64_t>(xml.size()));
    auto idx = ben::or_else(sub.find(marker), (-static_cast<int64_t>(1LL)));
    if ((idx < static_cast<int64_t>(0LL))) {
      return ben::String("");
    }
    auto start = (pos + idx);
    auto gt = ben::or_else(ben::ben_slice(xml, start, static_cast<int64_t>(xml.size())).find(ben::String(">")), (-static_cast<int64_t>(1LL)));
    if ((gt < static_cast<int64_t>(0LL))) {
      return ben::String("");
    }
    auto hdr = ben::ben_slice(xml, start, ((start + gt) + static_cast<int64_t>(1LL)));
    auto end_t = (ben::String("</") + ben::to_str(tag) + ben::String(">"));
    auto end_rel = ben::or_else(ben::ben_slice(xml, ((start + gt) + static_cast<int64_t>(1LL)), static_cast<int64_t>(xml.size())).find(end_t), (-static_cast<int64_t>(1LL)));
    if ((end_rel < static_cast<int64_t>(0LL))) {
      return ben::String("");
    }
    if ((ben::contains_any(hdr, (ben::String("type=\"") + ben::to_str(kind) + ben::String("\""))) || ben::contains_any(hdr, (ben::String("type='") + ben::to_str(kind) + ben::String("'"))))) {
      return ben::ben_slice(xml, ((start + gt) + static_cast<int64_t>(1LL)), (((start + gt) + static_cast<int64_t>(1LL)) + end_rel));
    }
    pos = ((((start + gt) + static_cast<int64_t>(1LL)) + end_rel) + __ben_field_or_len(end_t));
  }
  BEN_TRACE_LINE(97);
  return ben::String("");
}

ben::String protocols___expand_vars(const ben::String& s, const ben::String& email, const ben::String& local, const ben::String& dom) {
  BEN_TRACE_FN("protocols___expand_vars", "src/protocols.ben", 99);
  BEN_TRACE_LINE(100);
  auto r = string__replace(s, ben::make_arr_or_tup(ben::String("%EMAILADDRESS%"), email));
  BEN_TRACE_LINE(101);
  r = string__replace(r, ben::make_arr_or_tup(ben::String("%EMAILLOCALPART%"), local));
  BEN_TRACE_LINE(102);
  return string__replace(r, ben::make_arr_or_tup(ben::String("%EMAILDOMAIN%"), dom));
}

ServerConfig protocols__parse_autoconfig_xml(const ben::String& xml, const ben::String& email) {
  BEN_TRACE_FN("protocols__parse_autoconfig_xml", "src/protocols.ben", 105);
  BEN_TRACE_LINE(106);
  auto local = protocols___email_local(email);
  BEN_TRACE_LINE(107);
  auto dom = protocols___email_domain(email);
  BEN_TRACE_LINE(108);
  auto inc_kind = ben::String("imap");
  BEN_TRACE_LINE(109);
  auto inc_blk = protocols___xml_server_block(xml, ben::String("incomingServer"), ben::String("imap"));
  BEN_TRACE_LINE(110);
  if (inc_blk.empty()) {
    inc_kind = ben::String("pop");
    inc_blk = protocols___xml_server_block(xml, ben::String("incomingServer"), ben::String("pop3"));
  }
  BEN_TRACE_LINE(113);
  auto out_blk = protocols___xml_server_block(xml, ben::String("outgoingServer"), ben::String("smtp"));
  BEN_TRACE_LINE(114);
  if ((inc_blk.empty() || out_blk.empty())) {
    return protocols__empty_server_config(email);
  }
  BEN_TRACE_LINE(116);
  auto imap_host = protocols___expand_vars(protocols___xml_tag_value(inc_blk, ben::String("hostname")), email, local, dom);
  BEN_TRACE_LINE(117);
  auto imap_port = string__parse_i64(protocols___xml_tag_value(inc_blk, ben::String("port")), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(118);
  auto user = protocols___expand_vars(protocols___xml_tag_value(inc_blk, ben::String("username")), email, local, dom);
  BEN_TRACE_LINE(119);
  if (user.empty()) {
    user = email;
  }
  BEN_TRACE_LINE(121);
  auto smtp_host = protocols___expand_vars(protocols___xml_tag_value(out_blk, ben::String("hostname")), email, local, dom);
  BEN_TRACE_LINE(122);
  auto smtp_port = string__parse_i64(protocols___xml_tag_value(out_blk, ben::String("port")), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(123);
  if ((((imap_host.empty() || smtp_host.empty()) || (imap_port <= static_cast<int64_t>(0LL))) || (smtp_port <= static_cast<int64_t>(0LL)))) {
    return protocols__empty_server_config(email);
  }
  BEN_TRACE_LINE(125);
  return ServerConfig{true, email, ben::move(user), ben::move(imap_host), ben::move(imap_port), ben::move(smtp_host), ben::move(smtp_port), ben::move(inc_kind), ben::String("password"), ben::String("autoconfig")};
}

bool protocols___mx_ends(const ben::String& mx, const ben::String& suffix) {
  BEN_TRACE_FN("protocols___mx_ends", "src/protocols.ben", 138);
  BEN_TRACE_LINE(139);
  return ((mx == suffix) || ben::str_ends_with(mx, (ben::String(".") + ben::to_str(suffix))));
}

ben::String protocols__provider_for_mx(const ben::String& raw_mx) {
  BEN_TRACE_FN("protocols__provider_for_mx", "src/protocols.ben", 141);
  BEN_TRACE_LINE(142);
  auto mx = raw_mx.trim().to_lower();
  BEN_TRACE_LINE(143);
  if ((protocols___mx_ends(mx, ben::String("google.com")) || protocols___mx_ends(mx, ben::String("googlemail.com")))) {
    return ben::String("gmail.com");
  }
  BEN_TRACE_LINE(145);
  if ((protocols___mx_ends(mx, ben::String("outlook.com")) || protocols___mx_ends(mx, ben::String("office365.us")))) {
    return ben::String("outlook.com");
  }
  BEN_TRACE_LINE(147);
  if ((protocols___mx_ends(mx, ben::String("icloud.com")) || protocols___mx_ends(mx, ben::String("me.com")))) {
    return ben::String("icloud.com");
  }
  BEN_TRACE_LINE(149);
  if ((protocols___mx_ends(mx, ben::String("messagingengine.com")) || protocols___mx_ends(mx, ben::String("fastmail.com")))) {
    return ben::String("fastmail.com");
  }
  BEN_TRACE_LINE(151);
  if ((protocols___mx_ends(mx, ben::String("protonmail.ch")) || protocols___mx_ends(mx, ben::String("proton.me")))) {
    return ben::String("proton.me");
  }
  BEN_TRACE_LINE(153);
  if ((protocols___mx_ends(mx, ben::String("zoho.com")) || protocols___mx_ends(mx, ben::String("zoho.eu")))) {
    return ben::String("zoho.com");
  }
  BEN_TRACE_LINE(155);
  if (protocols___mx_ends(mx, ben::String("yahoodns.net"))) {
    return ben::String("yahoo.com");
  }
  BEN_TRACE_LINE(157);
  return ben::String("");
}

ServerConfig protocols__discover_for_email(const ben::String& email) {
  BEN_TRACE_FN("protocols__discover_for_email", "src/protocols.ben", 159);
  BEN_TRACE_LINE(160);
  auto p = protocols__preset_for_email(email);
  BEN_TRACE_LINE(161);
  if (p.ok) {
    return p;
  }
  BEN_TRACE_LINE(163);
  auto dom = protocols___email_domain(email);
  BEN_TRACE_LINE(164);
  if ((dom.empty() || (!ben::contains_any(dom, ben::String("."))))) {
    return protocols__empty_server_config(email);
  }
  BEN_TRACE_LINE(166);
  return ServerConfig{true, email, email, (ben::String("imap.") + ben::to_str(dom)), static_cast<int64_t>(993LL), (ben::String("smtp.") + ben::to_str(dom)), static_cast<int64_t>(587LL), ben::String("imap"), ben::String("password"), ben::String("domain convention")};
}

ben::String protocols__oauth_scopes(const ben::String& provider, const ben::String& resource) {
  BEN_TRACE_FN("protocols__oauth_scopes", "src/protocols.ben", 181);
  BEN_TRACE_LINE(182);
  if ((provider == ben::String("google"))) {
    if ((resource == ben::String("dav"))) {
      return ben::String("https://www.googleapis.com/auth/calendar https://www.googleapis.com/auth/contacts");
    }
    return ben::String("https://mail.google.com/ https://www.googleapis.com/auth/calendar https://www.googleapis.com/auth/contacts");
  }
  BEN_TRACE_LINE(186);
  if ((provider == ben::String("outlook"))) {
    return ben::String("offline_access https://outlook.office.com/IMAP.AccessAsUser.All https://outlook.office.com/SMTP.Send");
  }
  BEN_TRACE_LINE(188);
  if (((provider == ben::String("yahoo")) || (provider == ben::String("aol")))) {
    return ben::String("mail-w sdct-w");
  }
  BEN_TRACE_LINE(190);
  return ben::String("");
}

ben::String protocols__oauth_providers_json() {
  BEN_TRACE_FN("protocols__oauth_providers_json", "src/protocols.ben", 192);
  BEN_TRACE_LINE(193);
  return json__arr(ben::make_arr_or_tup(json__obj(ben::make_arr_or_tup(json__kv(ben::String("id"), ben::String("google")), json__kv(ben::String("name"), ben::String("Google")), json__kv(ben::String("authUrl"), ben::String("https://accounts.google.com/o/oauth2/v2/auth")))), json__obj(ben::make_arr_or_tup(json__kv(ben::String("id"), ben::String("outlook")), json__kv(ben::String("name"), ben::String("Outlook.com")), json__kv(ben::String("authUrl"), ben::String("https://login.microsoftonline.com/common/oauth2/v2.0/authorize")))), json__obj(ben::make_arr_or_tup(json__kv(ben::String("id"), ben::String("yahoo")), json__kv(ben::String("name"), ben::String("Yahoo")), json__kv(ben::String("authUrl"), ben::String("https://api.login.yahoo.com/oauth2/request_auth")))), json__obj(ben::make_arr_or_tup(json__kv(ben::String("id"), ben::String("aol")), json__kv(ben::String("name"), ben::String("AOL")), json__kv(ben::String("authUrl"), ben::String("https://api.login.aol.com/oauth2/request_auth"))))));
}

ben::String protocols___b64_char(int64_t idx) {
  BEN_TRACE_FN("protocols___b64_char", "src/protocols.ben", 200);
  BEN_TRACE_LINE(201);
  auto tbl = ben::String("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/");
  BEN_TRACE_LINE(202);
  return ben::str_from_byte(ben::str_byte_at(tbl, (idx & static_cast<int64_t>(63LL))));
}

ben::String protocols___b64_encode(const ben::String& s) {
  BEN_TRACE_FN("protocols___b64_encode", "src/protocols.ben", 204);
  BEN_TRACE_LINE(205);
  auto n = __ben_field_or_len(s);
  BEN_TRACE_LINE(206);
  auto out = ben::String("");
  BEN_TRACE_LINE(207);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(208);
  while ((i < n)) {
    auto a = ben::str_byte_at(s, i);
    int64_t b = static_cast<int64_t>(0LL);
    if (((i + static_cast<int64_t>(1LL)) < n)) {
      b = ben::str_byte_at(s, (i + static_cast<int64_t>(1LL)));
    }
    int64_t c = static_cast<int64_t>(0LL);
    if (((i + static_cast<int64_t>(2LL)) < n)) {
      c = ben::str_byte_at(s, (i + static_cast<int64_t>(2LL)));
    }
    auto triple = (((a << static_cast<int64_t>(16LL)) | (b << static_cast<int64_t>(8LL))) | c);
    out += protocols___b64_char(((triple >> static_cast<int64_t>(18LL)) & static_cast<int64_t>(63LL)));
    out += protocols___b64_char(((triple >> static_cast<int64_t>(12LL)) & static_cast<int64_t>(63LL)));
    if (((i + static_cast<int64_t>(1LL)) < n)) {
      out += protocols___b64_char(((triple >> static_cast<int64_t>(6LL)) & static_cast<int64_t>(63LL)));
    } else {
      out += ben::String("=");
    }
    if (((i + static_cast<int64_t>(2LL)) < n)) {
      out += protocols___b64_char((triple & static_cast<int64_t>(63LL)));
    } else {
      out += ben::String("=");
    }
    i += static_cast<int64_t>(3LL);
  }
  BEN_TRACE_LINE(228);
  return out;
}

ben::String protocols__xoauth2_sasl(const ben::String& user, const ben::String& token) {
  BEN_TRACE_FN("protocols__xoauth2_sasl", "src/protocols.ben", 230);
  BEN_TRACE_LINE(231);
  auto soh = ben::str_from_byte(static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(232);
  auto raw = (ben::String("user=") + ben::to_str(user) + ben::to_str(soh) + ben::String("auth=Bearer ") + ben::to_str(token) + ben::to_str(soh) + ben::to_str(soh));
  BEN_TRACE_LINE(233);
  return protocols___b64_encode(raw);
}

bool protocols__oauth_is_signed_out(const ben::String& err) {
  BEN_TRACE_FN("protocols__oauth_is_signed_out", "src/protocols.ben", 235);
  BEN_TRACE_LINE(236);
  auto low = err.to_lower();
  BEN_TRACE_LINE(237);
  return ((ben::contains_any(low, ben::String("invalid_grant")) || ben::contains_any(low, ben::String("token expired"))) || ben::contains_any(low, ben::String("re-authenticate")));
}

ben::String protocols__imap_quote(const ben::String& s) {
  BEN_TRACE_FN("protocols__imap_quote", "src/protocols.ben", 241);
  BEN_TRACE_LINE(242);
  auto out = ben::String("\"");
  BEN_TRACE_LINE(243);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(244);
  while ((i < __ben_field_or_len(s))) {
    auto b = ben::str_byte_at(s, i);
    if (((b == static_cast<int64_t>(92LL)) || (b == static_cast<int64_t>(34LL)))) {
      out += ben::String("\\");
    }
    out += ben::str_from_byte(b);
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(250);
  out += ben::String("\"");
  BEN_TRACE_LINE(251);
  return out;
}

ben::String protocols__imap_command(const ben::String& tag, const ben::String& cmd) {
  BEN_TRACE_FN("protocols__imap_command", "src/protocols.ben", 253);
  BEN_TRACE_LINE(254);
  return (ben::to_str(tag) + ben::String(" ") + ben::to_str(cmd) + ben::String("\r\n"));
}

bool protocols__imap_ok_reply(const ben::String& line, const ben::String& tag) {
  BEN_TRACE_FN("protocols__imap_ok_reply", "src/protocols.ben", 256);
  BEN_TRACE_LINE(257);
  return ben::str_starts_with(line, (ben::to_str(tag) + ben::String(" OK")));
}

int64_t protocols__pop_uid_of(const ben::String& uidl) {
  BEN_TRACE_FN("protocols__pop_uid_of", "src/protocols.ben", 259);
  BEN_TRACE_LINE(260);
  int64_t h = static_cast<int64_t>(2166136261LL);
  BEN_TRACE_LINE(261);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(262);
  while ((i < __ben_field_or_len(uidl))) {
    auto b = ben::str_byte_at(uidl, i);
    h = ((h ^ b) & static_cast<int64_t>(4294967295LL));
    h = ((h * static_cast<int64_t>(16777619LL)) & static_cast<int64_t>(4294967295LL));
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(267);
  return h;
}

ben::String protocols__ews_url_in(const ben::String& xml) {
  BEN_TRACE_FN("protocols__ews_url_in", "src/protocols.ben", 269);
  BEN_TRACE_LINE(270);
  auto v = protocols___xml_tag_value(xml, ben::String("EwsUrl"));
  BEN_TRACE_LINE(271);
  if ((!v.empty())) {
    return v;
  }
  BEN_TRACE_LINE(273);
  return protocols___xml_tag_value(xml, ben::String("ExternalEwsUrl"));
}

bool protocols__cloud_mail_drop_needed(int64_t total_bytes) {
  BEN_TRACE_FN("protocols__cloud_mail_drop_needed", "src/protocols.ben", 275);
  BEN_TRACE_LINE(276);
  return (total_bytes > static_cast<int64_t>(20971520LL));
}

ben::Array<ben::String> protocols__cloud_providers() {
  BEN_TRACE_FN("protocols__cloud_providers", "src/protocols.ben", 278);
  BEN_TRACE_LINE(279);
  return ben::make_arr_or_tup(ben::String("Nextcloud"), ben::String("Google Drive"), ben::String("OneDrive"), ben::String("Dropbox"));
}

