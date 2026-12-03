//! Sign-in codes from email, for Latch (Ben's password manager).
//!
//! When a site emails a one-time sign-in code, Latch's browser extension asks
//! Latch, which asks Almanac over D-Bus (`org.craft.Almanac.Codes`, see
//! `instance.rs`): "the newest code that arrived since this time, from this
//! site if there is one". Only mail that arrived after the sign-in started is
//! looked at, and only a code next to words like "code", "verification" or
//! "sign in" counts.

use regex::Regex;
use std::sync::OnceLock;

#[derive(Debug, Clone, PartialEq)]
pub struct FoundCode {
    pub code: String,
    pub from: String,
    pub subject: String,
    pub date: i64,
}

fn keyword_re() -> &'static Regex {
    static RE: OnceLock<Regex> = OnceLock::new();
    RE.get_or_init(|| {
        Regex::new(r"(?i)\b(code|passcode|pin|one[- ]?time|otp|verification|verify|security|sign[- ]?in|log[- ]?in|login|confirm\w*|authenticat\w*|2fa|two[- ]?factor)\b").unwrap()
    })
}

fn candidate_re() -> &'static Regex {
    static RE: OnceLock<Regex> = OnceLock::new();
    // 4–8 digits (also written "123 456" or "123-456"), or 6–8 letters and
    // digits mixed (checked below to hold at least one of each).
    RE.get_or_init(|| Regex::new(r"\b(\d{3}[ -]\d{3}|\d{4,8}|[A-Z0-9]{6,8})\b").unwrap())
}

fn plausible(token: &str) -> Option<String> {
    let t: String = token.chars().filter(|c| c.is_ascii_alphanumeric()).collect();
    let digits = t.chars().filter(|c| c.is_ascii_digit()).count();
    if digits == t.len() {
        // A year is rarely a code.
        if t.len() == 4 && (t.starts_with("19") || t.starts_with("20")) {
            return None;
        }
        return Some(t);
    }
    // Mixed: needs letters and at least two digits ("K7P2QX"), never a plain word.
    if digits >= 2 && t.chars().any(|c| c.is_ascii_uppercase()) {
        return Some(t);
    }
    None
}

/// The code in a message: in the subject when the subject talks about a
/// code, else the first candidate within ~100 characters of a keyword in the
/// text.
pub fn extract(subject: &str, text: &str) -> Option<String> {
    if keyword_re().is_match(subject) {
        if let Some(c) = candidate_re().find_iter(subject).find_map(|m| plausible(m.as_str())) {
            return Some(c);
        }
    }
    let text: String = text.chars().take(20_000).collect();
    let keywords: Vec<(usize, usize)> = keyword_re().find_iter(&text).map(|m| (m.start(), m.end())).collect();
    if keywords.is_empty() {
        return None;
    }
    let mut best: Option<(usize, String)> = None;
    for m in candidate_re().find_iter(&text) {
        let Some(code) = plausible(m.as_str()) else { continue };
        let distance = keywords
            .iter()
            .map(|&(s, e)| if m.start() >= e { m.start() - e } else if m.end() <= s { s - m.end() } else { 0 })
            .min()
            .unwrap_or(usize::MAX);
        if distance <= 100 && best.as_ref().map(|(d, _)| distance < *d).unwrap_or(true) {
            best = Some((distance, code));
        }
    }
    best.map(|(_, c)| c)
}

/// The registrable part of a host ("accounts.example.co.uk" → "example"),
/// enough to tell whether mail came from the site signing in.
fn site_word(host: &str) -> String {
    let parts: Vec<&str> = host.trim().trim_end_matches('.').split('.').filter(|p| !p.is_empty()).collect();
    let n = parts.len();
    let word = if n >= 3 && parts[n - 2].len() <= 3 && parts[n - 1].len() == 2 {
        parts[n - 3] // example.co.uk
    } else if n >= 2 {
        parts[n - 2]
    } else {
        parts.first().copied().unwrap_or("")
    };
    word.to_lowercase()
}

/// Newest code in mail that arrived at or after `since` (unix seconds),
/// preferring mail from the site `host` (its domain, or its name in the
/// sender) when there is one.
pub fn find(host: &str, since: i64) -> Option<FoundCode> {
    let word = site_word(host);
    let mut fallback: Option<FoundCode> = None;
    for m in crate::mailstore::recent_messages(since, 40) {
        let text = if m.body.trim().is_empty() { crate::mime::html_to_text(&m.html) } else { m.body.clone() };
        let Some(code) = extract(&m.subject, &text) else { continue };
        let found = FoundCode {
            code,
            from: if m.from_name.is_empty() { m.from_email.clone() } else { format!("{} <{}>", m.from_name, m.from_email) },
            subject: m.subject.clone(),
            date: m.date,
        };
        let sender = format!("{} {}", m.from_name, m.from_email).to_lowercase();
        if !word.is_empty() && word.len() >= 3 && sender.contains(&word) {
            return Some(found);
        }
        if fallback.is_none() {
            fallback = Some(found);
        }
    }
    fallback
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn codes_are_found_next_to_their_words() {
        assert_eq!(extract("Your verification code is 482913", ""), Some("482913".into()));
        assert_eq!(extract("Sign in to Example", "Use this code to sign in: 731 204. It expires in 10 minutes."), Some("731204".into()));
        assert_eq!(extract("Welcome", "Your one-time passcode:\n\n  K7P2QX\n"), Some("K7P2QX".into()));
        assert_eq!(extract("Your order 2024", "Thanks for your order #55512 placed in 2024."), None);
        assert_eq!(extract("Login code", "Call 555-123-4567 with questions. Code: 9921"), Some("9921".into()));
    }

    #[test]
    fn site_words() {
        assert_eq!(site_word("accounts.example.com"), "example");
        assert_eq!(site_word("www.bbc.co.uk"), "bbc");
        assert_eq!(site_word("127.0.0.1"), "0");
    }
}
