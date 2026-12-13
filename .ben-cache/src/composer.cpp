#include "ben_common.hpp"

ben::Array<ben::String> composer__supported_code_languages() {
  BEN_TRACE_FN("composer__supported_code_languages", "src/composer.ben", 10);
  BEN_TRACE_LINE(11);
  return ben::make_arr_or_tup(ben::String("Plain Text"), ben::String("Bash"), ben::String("BenLang"), ben::String("C"), ben::String("C#"), ben::String("C++"), ben::String("CSS"), ben::String("Go"), ben::String("HTML"), ben::String("Java"), ben::String("JavaScript"), ben::String("JSON"), ben::String("Markdown"), ben::String("Python"), ben::String("Ruby"), ben::String("Rust"), ben::String("SQL"), ben::String("TypeScript"), ben::String("XML"), ben::String("YAML"));
}

ben::String composer__code_language_name(const ben::String& raw_lang) {
  BEN_TRACE_FN("composer__code_language_name", "src/composer.ben", 17);
  BEN_TRACE_LINE(18);
  auto l = raw_lang.trim().to_lower();
  BEN_TRACE_LINE(19);
  if (((((l == ben::String("sh")) || (l == ben::String("bash"))) || (l == ben::String("zsh"))) || (l == ben::String("shell")))) {
    return ben::String("Bash");
  }
  BEN_TRACE_LINE(21);
  if (((l == ben::String("ben")) || (l == ben::String("benlang")))) {
    return ben::String("BenLang");
  }
  BEN_TRACE_LINE(23);
  if ((((l == ben::String("py")) || (l == ben::String("python"))) || (l == ben::String("python3")))) {
    return ben::String("Python");
  }
  BEN_TRACE_LINE(25);
  if (((l == ben::String("rs")) || (l == ben::String("rust")))) {
    return ben::String("Rust");
  }
  BEN_TRACE_LINE(27);
  if (((((l == ben::String("js")) || (l == ben::String("jsx"))) || (l == ben::String("javascript"))) || (l == ben::String("node")))) {
    return ben::String("JavaScript");
  }
  BEN_TRACE_LINE(29);
  if ((((l == ben::String("ts")) || (l == ben::String("tsx"))) || (l == ben::String("typescript")))) {
    return ben::String("TypeScript");
  }
  BEN_TRACE_LINE(31);
  if (((((l == ben::String("c++")) || (l == ben::String("cpp"))) || (l == ben::String("cc"))) || (l == ben::String("hpp")))) {
    return ben::String("C++");
  }
  BEN_TRACE_LINE(33);
  if ((((l == ben::String("cs")) || (l == ben::String("csharp"))) || (l == ben::String("c#")))) {
    return ben::String("C#");
  }
  BEN_TRACE_LINE(35);
  if (((l == ben::String("golang")) || (l == ben::String("go")))) {
    return ben::String("Go");
  }
  BEN_TRACE_LINE(37);
  if (((l == ben::String("rb")) || (l == ben::String("ruby")))) {
    return ben::String("Ruby");
  }
  BEN_TRACE_LINE(39);
  if (((l == ben::String("yml")) || (l == ben::String("yaml")))) {
    return ben::String("YAML");
  }
  BEN_TRACE_LINE(41);
  if (((l == ben::String("md")) || (l == ben::String("markdown")))) {
    return ben::String("Markdown");
  }
  BEN_TRACE_LINE(43);
  if (((l == ben::String("html")) || (l == ben::String("htm")))) {
    return ben::String("HTML");
  }
  BEN_TRACE_LINE(45);
  if (((l == ben::String("xml")) || (l == ben::String("svg")))) {
    return ben::String("XML");
  }
  BEN_TRACE_LINE(47);
  if ((l == ben::String("json"))) {
    return ben::String("JSON");
  }
  BEN_TRACE_LINE(49);
  if ((l == ben::String("sql"))) {
    return ben::String("SQL");
  }
  BEN_TRACE_LINE(51);
  if ((l == ben::String("css"))) {
    return ben::String("CSS");
  }
  BEN_TRACE_LINE(53);
  if ((l == ben::String("c"))) {
    return ben::String("C");
  }
  BEN_TRACE_LINE(55);
  if ((l == ben::String("java"))) {
    return ben::String("Java");
  }
  BEN_TRACE_LINE(57);
  return ben::String("Plain Text");
}

ben::String composer___html_escape(const ben::String& s) {
  BEN_TRACE_FN("composer___html_escape", "src/composer.ben", 59);
  BEN_TRACE_LINE(60);
  auto r = string__replace(s, ben::make_arr_or_tup(ben::String("&"), ben::String("&amp;")));
  BEN_TRACE_LINE(61);
  r = string__replace(r, ben::make_arr_or_tup(ben::String("<"), ben::String("&lt;")));
  BEN_TRACE_LINE(62);
  return string__replace(r, ben::make_arr_or_tup(ben::String(">"), ben::String("&gt;")));
}

ben::String composer__editor_code_block(const ben::String& lang, const ben::String& code, bool dark) {
  BEN_TRACE_FN("composer__editor_code_block", "src/composer.ben", 64);
  BEN_TRACE_LINE(65);
  auto name = composer__code_language_name(lang);
  BEN_TRACE_LINE(66);
  auto lbl_bg = ben::String("#eaeef2");
  BEN_TRACE_LINE(67);
  auto lbl_fg = ben::String("#57606a");
  BEN_TRACE_LINE(68);
  auto code_bg = ben::String("#f6f8fa");
  BEN_TRACE_LINE(69);
  if (dark) {
    lbl_bg = ben::String("#2c2e37");
    lbl_fg = ben::String("#a0a4ad");
    code_bg = ben::String("#1f2028");
  }
  BEN_TRACE_LINE(73);
  auto esc_code = composer___html_escape(code);
  BEN_TRACE_LINE(74);
  return (ben::String("<table data-codeblock=\"1\" style=\"width:100%;border-collapse:collapse;margin:8px 0\"><tr><td style=\"background:") + ben::to_str(lbl_bg) + ben::String(";color:") + ben::to_str(lbl_fg) + ben::String(";padding:4px 10px;font-size:11px\">") + ben::to_str(name) + ben::String("</td></tr><tr><td style=\"background:") + ben::to_str(code_bg) + ben::String(";padding:8px 10px;font-family:monospace\"><pre style=\"margin:0\">") + ben::to_str(esc_code) + ben::String("</pre></td></tr></table>"));
}

ben::String composer__sent_code_block(const ben::String& lang, const ben::String& code) {
  BEN_TRACE_FN("composer__sent_code_block", "src/composer.ben", 76);
  BEN_TRACE_LINE(77);
  auto name = composer__code_language_name(lang);
  BEN_TRACE_LINE(78);
  auto cls = string__replace(name.to_lower(), ben::make_arr_or_tup(ben::String(" "), ben::String("-")));
  BEN_TRACE_LINE(79);
  return (ben::String("<pre><code class=\"language-") + ben::to_str(cls) + ben::String("\">") + ben::to_str(composer___html_escape(code)) + ben::String("</code></pre>"));
}

bool composer__looks_like_markdown(const ben::String& t) {
  BEN_TRACE_FN("composer__looks_like_markdown", "src/composer.ben", 81);
  BEN_TRACE_LINE(82);
  if (ben::contains_any(t, ben::String("```"))) {
    return true;
  }
  BEN_TRACE_LINE(84);
  { auto __ben_iter = ben::RsValue::field_or_lines(t);
  for (const auto& line : __ben_iter) {
    auto s = line.trim();
    if (((ben::str_starts_with(s, ben::String("# ")) || ben::str_starts_with(s, ben::String("## "))) || ben::str_starts_with(s, ben::String("### ")))) {
      return true;
    }
    if (((ben::str_starts_with(s, ben::String("- ")) || ben::str_starts_with(s, ben::String("* "))) || ben::str_starts_with(s, ben::String("> ")))) {
      return true;
    }
  } }
  BEN_TRACE_LINE(90);
  return (ben::contains_any(t, ben::String("**")) || ben::contains_any(t, ben::String("`")));
}

ben::String composer___inline_md(const ben::String& s) {
  BEN_TRACE_FN("composer___inline_md", "src/composer.ben", 92);
  BEN_TRACE_LINE(93);
  auto out = composer___html_escape(s);
  BEN_TRACE_LINE(95);
  int64_t pos = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(96);
  auto res = ben::String("");
  BEN_TRACE_LINE(97);
  while ((pos < __ben_field_or_len(out))) {
    if ((((pos + static_cast<int64_t>(1LL)) < __ben_field_or_len(out)) && (ben::ben_slice(out, pos, (pos + static_cast<int64_t>(2LL))) == ben::String("**")))) {
      auto rest = ben::ben_slice(out, (pos + static_cast<int64_t>(2LL)), static_cast<int64_t>(out.size()));
      auto end_i = ben::or_else(rest.find(ben::String("**")), (-static_cast<int64_t>(1LL)));
      if ((end_i > static_cast<int64_t>(0LL))) {
        res += (ben::String("<strong>") + ben::to_str(ben::ben_slice(rest, static_cast<int64_t>(0LL), end_i)) + ben::String("</strong>"));
        pos = (((pos + static_cast<int64_t>(2LL)) + end_i) + static_cast<int64_t>(2LL));
        continue;
      }
    }
    if ((ben::ben_slice(out, pos, (pos + static_cast<int64_t>(1LL))) == ben::String("`"))) {
      auto rest = ben::ben_slice(out, (pos + static_cast<int64_t>(1LL)), static_cast<int64_t>(out.size()));
      auto end_i = ben::or_else(rest.find(ben::String("`")), (-static_cast<int64_t>(1LL)));
      if ((end_i > static_cast<int64_t>(0LL))) {
        res += (ben::String("<code>") + ben::to_str(ben::ben_slice(rest, static_cast<int64_t>(0LL), end_i)) + ben::String("</code>"));
        pos = (((pos + static_cast<int64_t>(1LL)) + end_i) + static_cast<int64_t>(1LL));
        continue;
      }
    }
    res += ben::ben_slice(out, pos, (pos + static_cast<int64_t>(1LL)));
    pos += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(114);
  return res;
}

ben::String composer__markdown_to_html(const ben::String& md, bool dark) {
  BEN_TRACE_FN("composer__markdown_to_html", "src/composer.ben", 116);
  BEN_TRACE_LINE(117);
  ben::Array<ben::String> out;
  BEN_TRACE_LINE(118);
  auto in_code = false;
  BEN_TRACE_LINE(119);
  auto code_lang = ben::String("");
  BEN_TRACE_LINE(120);
  ben::Array<ben::String> code_lines;
  BEN_TRACE_LINE(121);
  { auto __ben_iter = ben::RsValue::field_or_lines(md);
  for (const auto& raw : __ben_iter) {
    auto line = string__replace(raw, ben::make_arr_or_tup(ben::String("\r"), ben::String("")));
    auto t = line.trim();
    if (ben::str_starts_with(t, ben::String("```"))) {
      if (in_code) {
        out.push_back(composer__editor_code_block(code_lang, ben::str_join(code_lines, ben::String("\n")), dark));
        in_code = false;
        code_lang = ben::String("");
        code_lines = {};
      } else {
        in_code = true;
        code_lang = ben::ben_slice(t, static_cast<int64_t>(3LL), static_cast<int64_t>(t.size())).trim();
      }
      continue;
    }
    if (in_code) {
      code_lines.push_back(line);
    } else {
      if (ben::str_starts_with(t, ben::String("### "))) {
        out.push_back((ben::String("<h3>") + ben::to_str(composer___inline_md(ben::ben_slice(t, static_cast<int64_t>(4LL), static_cast<int64_t>(t.size())))) + ben::String("</h3>")));
      } else {
        if (ben::str_starts_with(t, ben::String("## "))) {
          out.push_back((ben::String("<h2>") + ben::to_str(composer___inline_md(ben::ben_slice(t, static_cast<int64_t>(3LL), static_cast<int64_t>(t.size())))) + ben::String("</h2>")));
        } else {
          if (ben::str_starts_with(t, ben::String("# "))) {
            out.push_back((ben::String("<h1>") + ben::to_str(composer___inline_md(ben::ben_slice(t, static_cast<int64_t>(2LL), static_cast<int64_t>(t.size())))) + ben::String("</h1>")));
          } else {
            if (ben::str_starts_with(t, ben::String("> "))) {
              out.push_back((ben::String("<blockquote>") + ben::to_str(composer___inline_md(ben::ben_slice(t, static_cast<int64_t>(2LL), static_cast<int64_t>(t.size())))) + ben::String("</blockquote>")));
            } else {
              if ((ben::str_starts_with(t, ben::String("- ")) || ben::str_starts_with(t, ben::String("* ")))) {
                out.push_back((ben::String("<ul><li>") + ben::to_str(composer___inline_md(ben::ben_slice(t, static_cast<int64_t>(2LL), static_cast<int64_t>(t.size())))) + ben::String("</li></ul>")));
              } else {
                if (t.empty()) {
                  out.push_back(ben::String("<br/>"));
                } else {
                  out.push_back((ben::String("<p>") + ben::to_str(composer___inline_md(line)) + ben::String("</p>")));
                }
              }
            }
          }
        }
      }
    }
  } }
  BEN_TRACE_LINE(150);
  if (in_code) {
    out.push_back(composer__editor_code_block(code_lang, ben::str_join(code_lines, ben::String("\n")), dark));
  }
  BEN_TRACE_LINE(152);
  return ben::str_join(out, ben::String("\n"));
}

ben::String composer__change_quote_level(const ben::String& text, int64_t delta) {
  BEN_TRACE_FN("composer__change_quote_level", "src/composer.ben", 156);
  BEN_TRACE_LINE(157);
  ben::Array<ben::String> out;
  BEN_TRACE_LINE(158);
  { auto __ben_iter = ben::RsValue::field_or_lines(text);
  for (const auto& line : __ben_iter) {
    if ((delta > static_cast<int64_t>(0LL))) {
      out.push_back((ben::String("> ") + ben::to_str(line)));
    } else {
      if ((delta < static_cast<int64_t>(0LL))) {
        if (ben::str_starts_with(line, ben::String("> "))) {
          out.push_back(ben::ben_slice(line, static_cast<int64_t>(2LL), static_cast<int64_t>(line.size())));
        } else {
          if (ben::str_starts_with(line, ben::String(">"))) {
            out.push_back(ben::ben_slice(line, static_cast<int64_t>(1LL), static_cast<int64_t>(line.size())));
          } else {
            out.push_back(line);
          }
        }
      } else {
        out.push_back(line);
      }
    }
  } }
  BEN_TRACE_LINE(170);
  return ben::str_join(out, ben::String("\n"));
}

ben::String composer__nest_list_item(const ben::String& line, bool deeper) {
  BEN_TRACE_FN("composer__nest_list_item", "src/composer.ben", 172);
  BEN_TRACE_LINE(173);
  if (deeper) {
    return (ben::String("  ") + ben::to_str(line));
  }
  BEN_TRACE_LINE(175);
  if (ben::str_starts_with(line, ben::String("  "))) {
    return ben::ben_slice(line, static_cast<int64_t>(2LL), static_cast<int64_t>(line.size()));
  }
  BEN_TRACE_LINE(177);
  return line;
}

ben::String composer__quotes_for_sending(const ben::String& html) {
  BEN_TRACE_FN("composer__quotes_for_sending", "src/composer.ben", 179);
  BEN_TRACE_LINE(180);
  return string__replace(html, ben::make_arr_or_tup(ben::String("<blockquote>"), ben::String("<blockquote type=\"cite\" style=\"border-left:2px solid #888;padding-left:10px;margin-left:0\">")));
}

SpellChecker composer__spell_checker_new() {
  BEN_TRACE_FN("composer__spell_checker_new", "src/composer.ben", 192);
  BEN_TRACE_LINE(193);
  return SpellChecker{{}};
}

void composer__spell_learn_word(SpellChecker& chk, const ben::String& word) {
  BEN_TRACE_FN("composer__spell_learn_word", "src/composer.ben", 195);
  BEN_TRACE_LINE(196);
  auto w = word.trim().to_lower();
  BEN_TRACE_LINE(197);
  if ((!w.empty())) {
    { auto __ben_iter = chk.learned;
    for (const auto& lw : __ben_iter) {
      if ((lw == w)) {
        return;
      }
    } }
    chk.learned.push_back(ben::move(w));
  }
}

ben::String composer___common_typo(const ben::String& w) {
  BEN_TRACE_FN("composer___common_typo", "src/composer.ben", 203);
  BEN_TRACE_LINE(204);
  if ((w == ben::String("teh"))) {
    return ben::String("the");
  }
  BEN_TRACE_LINE(206);
  if ((w == ben::String("recieve"))) {
    return ben::String("receive");
  }
  BEN_TRACE_LINE(208);
  if ((w == ben::String("seperate"))) {
    return ben::String("separate");
  }
  BEN_TRACE_LINE(210);
  if ((w == ben::String("occured"))) {
    return ben::String("occurred");
  }
  BEN_TRACE_LINE(212);
  if ((w == ben::String("definately"))) {
    return ben::String("definitely");
  }
  BEN_TRACE_LINE(214);
  if ((w == ben::String("calender"))) {
    return ben::String("calendar");
  }
  BEN_TRACE_LINE(216);
  if ((w == ben::String("adress"))) {
    return ben::String("address");
  }
  BEN_TRACE_LINE(218);
  if ((w == ben::String("mesage"))) {
    return ben::String("message");
  }
  BEN_TRACE_LINE(220);
  return ben::String("");
}

ben::Array<SpellIssue> composer__spell_check_text(const SpellChecker& chk, const ben::String& text) {
  BEN_TRACE_FN("composer__spell_check_text", "src/composer.ben", 222);
  BEN_TRACE_LINE(223);
  ben::Array<SpellIssue> issues;
  BEN_TRACE_LINE(224);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(225);
  auto n = __ben_field_or_len(text);
  BEN_TRACE_LINE(226);
  while ((i < n)) {
    auto b = ben::str_byte_at(text, i);
    if ((((b >= static_cast<int64_t>(65LL)) && (b <= static_cast<int64_t>(90LL))) || ((b >= static_cast<int64_t>(97LL)) && (b <= static_cast<int64_t>(122LL))))) {
      auto j = (i + static_cast<int64_t>(1LL));
      while ((j < n)) {
        auto c = ben::str_byte_at(text, j);
        if ((((c >= static_cast<int64_t>(65LL)) && (c <= static_cast<int64_t>(90LL))) || ((c >= static_cast<int64_t>(97LL)) && (c <= static_cast<int64_t>(122LL))))) {
          j += static_cast<int64_t>(1LL);
        } else {
          break;
        }
      }
      auto w = ben::ben_slice(text, i, j);
      auto wl = w.to_lower();
      auto is_learned = false;
      { auto __ben_iter = chk.learned;
      for (const auto& lw : __ben_iter) {
        if ((lw == wl)) {
          is_learned = true;
          break;
        }
      } }
      if ((!is_learned)) {
        auto sug = composer___common_typo(wl);
        if ((!sug.empty())) {
          issues.push_back(SpellIssue{w, ben::move(i), sug});
        }
      }
      i = j;
    } else {
      i += static_cast<int64_t>(1LL);
    }
  }
  BEN_TRACE_LINE(250);
  return issues;
}

int64_t composer___hex_digit_val(int64_t b) {
  BEN_TRACE_FN("composer___hex_digit_val", "src/composer.ben", 254);
  BEN_TRACE_LINE(255);
  if (((b >= static_cast<int64_t>(48LL)) && (b <= static_cast<int64_t>(57LL)))) {
    return (b - static_cast<int64_t>(48LL));
  }
  BEN_TRACE_LINE(257);
  if (((b >= static_cast<int64_t>(65LL)) && (b <= static_cast<int64_t>(70LL)))) {
    return ((b - static_cast<int64_t>(65LL)) + static_cast<int64_t>(10LL));
  }
  BEN_TRACE_LINE(259);
  if (((b >= static_cast<int64_t>(97LL)) && (b <= static_cast<int64_t>(102LL)))) {
    return ((b - static_cast<int64_t>(97LL)) + static_cast<int64_t>(10LL));
  }
  BEN_TRACE_LINE(261);
  return static_cast<int64_t>(0LL);
}

int64_t composer___parse_hex2(const ben::String& s, int64_t off) {
  BEN_TRACE_FN("composer___parse_hex2", "src/composer.ben", 263);
  BEN_TRACE_LINE(264);
  return ((composer___hex_digit_val(ben::str_byte_at(s, off)) * static_cast<int64_t>(16LL)) + composer___hex_digit_val(ben::str_byte_at(s, (off + static_cast<int64_t>(1LL)))));
}

double composer___u8_to_f64(int64_t x) {
  BEN_TRACE_FN("composer___u8_to_f64", "src/composer.ben", 266);
  BEN_TRACE_LINE(267);
  double acc = 0.0;
  BEN_TRACE_LINE(268);
  int64_t bit = static_cast<int64_t>(1LL);
  BEN_TRACE_LINE(269);
  double bval = 1.0;
  BEN_TRACE_LINE(270);
  while ((bit <= static_cast<int64_t>(256LL))) {
    if (((x & bit) != static_cast<int64_t>(0LL))) {
      acc = (acc + bval);
    }
    bit = (bit * static_cast<int64_t>(2LL));
    bval = (bval * 2.0);
  }
  BEN_TRACE_LINE(275);
  return acc;
}

double composer___srgb_channel(int64_t v_u8) {
  BEN_TRACE_FN("composer___srgb_channel", "src/composer.ben", 277);
  BEN_TRACE_LINE(278);
  auto v = (composer___u8_to_f64(v_u8) / 255.0);
  BEN_TRACE_LINE(279);
  if ((v <= 0.04045)) {
    return (v / 12.92);
  }
  BEN_TRACE_LINE(281);
  return math__pow(((v + 0.055) / 1.055), 2.4);
}

double composer__color_luminance(const Color& c) {
  BEN_TRACE_FN("composer__color_luminance", "src/composer.ben", 283);
  BEN_TRACE_LINE(284);
  return (((0.2126 * composer___srgb_channel(c.r)) + (0.7152 * composer___srgb_channel(c.g))) + (0.0722 * composer___srgb_channel(c.b)));
}

double composer__wcag_contrast_ratio(const Color& a, const Color& b) {
  BEN_TRACE_FN("composer__wcag_contrast_ratio", "src/composer.ben", 286);
  BEN_TRACE_LINE(287);
  auto la = composer__color_luminance(a);
  BEN_TRACE_LINE(288);
  auto lb = composer__color_luminance(b);
  BEN_TRACE_LINE(289);
  auto hi = la;
  BEN_TRACE_LINE(290);
  auto lo = lb;
  BEN_TRACE_LINE(291);
  if ((lb > la)) {
    hi = ben::move(lb);
    lo = ben::move(la);
  }
  BEN_TRACE_LINE(294);
  return ((hi + 0.05) / (lo + 0.05));
}

bool composer__verify_theme_contrast(const AlmanacTheme& th) {
  BEN_TRACE_FN("composer__verify_theme_contrast", "src/composer.ben", 296);
  BEN_TRACE_LINE(297);
  auto r_main = composer__wcag_contrast_ratio(th.fg, th.window);
  BEN_TRACE_LINE(298);
  auto r_sec = composer__wcag_contrast_ratio(th.secondary, th.window);
  BEN_TRACE_LINE(299);
  auto r_acc = composer__wcag_contrast_ratio(th.accent_ink, th.accent_fill);
  BEN_TRACE_LINE(300);
  return (((r_main >= 7.0) && (r_sec >= 4.5)) && (r_acc >= 4.5));
}

ben::String composer__darkcolours_adapt(const ben::String& html) {
  BEN_TRACE_FN("composer__darkcolours_adapt", "src/composer.ben", 302);
  BEN_TRACE_LINE(303);
  auto r = string__replace(html, ben::make_arr_or_tup(ben::String("color:#000000"), ben::String("color:#e8eaed")));
  BEN_TRACE_LINE(304);
  r = string__replace(r, ben::make_arr_or_tup(ben::String("color: #000000"), ben::String("color: #e8eaed")));
  BEN_TRACE_LINE(305);
  r = string__replace(r, ben::make_arr_or_tup(ben::String("color:black"), ben::String("color:#e8eaed")));
  BEN_TRACE_LINE(306);
  r = string__replace(r, ben::make_arr_or_tup(ben::String("background-color:#ffffff"), ben::String("background-color:#1e1e1e")));
  BEN_TRACE_LINE(307);
  r = string__replace(r, ben::make_arr_or_tup(ben::String("background-color: #ffffff"), ben::String("background-color: #1e1e1e")));
  BEN_TRACE_LINE(308);
  return string__replace(r, ben::make_arr_or_tup(ben::String("bgcolor=\"#ffffff\""), ben::String("bgcolor=\"#1e1e1e\"")));
}

ben::String composer__darkcolours_restore(const ben::String& html) {
  BEN_TRACE_FN("composer__darkcolours_restore", "src/composer.ben", 310);
  BEN_TRACE_LINE(311);
  auto r = string__replace(html, ben::make_arr_or_tup(ben::String("color:#e8eaed"), ben::String("color:#000000")));
  BEN_TRACE_LINE(312);
  r = string__replace(r, ben::make_arr_or_tup(ben::String("color: #e8eaed"), ben::String("color: #000000")));
  BEN_TRACE_LINE(313);
  r = string__replace(r, ben::make_arr_or_tup(ben::String("background-color:#1e1e1e"), ben::String("background-color:#ffffff")));
  BEN_TRACE_LINE(314);
  r = string__replace(r, ben::make_arr_or_tup(ben::String("background-color: #1e1e1e"), ben::String("background-color: #ffffff")));
  BEN_TRACE_LINE(315);
  return string__replace(r, ben::make_arr_or_tup(ben::String("bgcolor=\"#1e1e1e\""), ben::String("bgcolor=\"#ffffff\"")));
}

