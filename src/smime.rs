//! S/MIME: signed and encrypted mail with X.509 certificates (what Apple
//! Mail and Outlook use), through libcrypto in process (the `openssl`
//! crate's CMS / PKCS#7 / PKCS#12; no `openssl` command).
//!
//! - Signatures are checked against the system's trusted certificate
//!   authorities (the CA bundle the system keeps, from p11-kit/NSS's list);
//!   a good signature whose certificate doesn't lead to one shows as
//!   "not verified". Senders' certificates are kept, to encrypt to them later.
//! - Your own certificate comes from a .p12 / .pfx file you import (as issued
//!   by a certificate authority); its key is kept in Almanac's folder,
//!   encrypted with that file's password, which Almanac asks for to sign or
//!   to read encrypted mail (and remembers for 10 minutes).

use crate::pgp::{Check, Decrypted};
use openssl::cms::{CMSOptions, CmsContentInfo};
use openssl::nid::Nid;
use openssl::pkcs7::{Pkcs7, Pkcs7Flags};
use openssl::pkey::{PKey, Private};
use openssl::stack::Stack;
use openssl::x509::store::X509StoreBuilder;
use openssl::x509::{X509, X509PurposeId, X509Ref};
use std::path::{Path, PathBuf};

/// What kind of S/MIME a message is.
#[derive(Debug, Clone, Copy, PartialEq)]
pub enum Kind {
    /// multipart/signed with an application/pkcs7-signature part.
    Signed,
    /// application/pkcs7-mime, signed-data: the text inside the signature.
    Opaque,
    /// application/pkcs7-mime, enveloped-data (or authEnveloped).
    Encrypted,
}

pub fn kind(raw: &[u8]) -> Option<Kind> {
    let head_end = find(raw, b"\r\n\r\n").or_else(|| find(raw, b"\n\n")).unwrap_or(raw.len().min(8192));
    let head = String::from_utf8_lossy(&raw[..head_end]).to_lowercase().replace("\r\n ", " ").replace("\r\n\t", " ").replace("\n ", " ");
    let ct = head.lines().find(|l| l.starts_with("content-type:")).unwrap_or("").to_string();
    if ct.contains("multipart/signed") && (ct.contains("pkcs7-signature")) {
        return Some(Kind::Signed);
    }
    if ct.contains("pkcs7-mime") {
        if ct.contains("signed-data") {
            return Some(Kind::Opaque);
        }
        return Some(Kind::Encrypted);
    }
    None
}

fn find(hay: &[u8], needle: &[u8]) -> Option<usize> {
    hay.windows(needle.len()).position(|w| w == needle)
}

/// From what's stored about a message (its attachments' names): signed or
/// encrypted with S/MIME?
pub fn looks_signed(attachments: &[String]) -> bool {
    attachments.iter().any(|a| {
        let a = a.to_lowercase();
        a == "smime.p7s" || a.ends_with(".p7s")
    })
}

pub fn looks_encrypted(attachments: &[String]) -> bool {
    attachments.iter().any(|a| {
        let a = a.to_lowercase();
        a == "smime.p7m" || a.ends_with(".p7m")
    })
}

pub fn available() -> bool {
    // (Built in: libcrypto is linked.)
    true
}

/// The system's trusted certificate authorities.
fn ca_bundle() -> Option<PathBuf> {
    for p in ["/etc/ssl/certs/ca-certificates.crt", "/etc/ssl/certs/ca-bundle.crt", "/etc/pki/tls/certs/ca-bundle.crt", "/etc/ssl/cert.pem"] {
        if Path::new(p).exists() {
            return Some(PathBuf::from(p));
        }
    }
    std::env::var_os("SSL_CERT_FILE").map(PathBuf::from).filter(|p| p.exists())
}

/// Almanac's S/MIME folder: `mine` (your certificates and keys) and
/// `others` (certificates of people who signed mail to you).
fn store_dir(which: &str) -> PathBuf {
    let d = crate::data::data_dir().join("smime").join(which);
    let _ = std::fs::create_dir_all(&d);
    #[cfg(unix)]
    {
        use std::os::unix::fs::PermissionsExt;
        let _ = std::fs::set_permissions(crate::data::data_dir().join("smime"), std::fs::Permissions::from_mode(0o700));
    }
    d
}

fn safe(addr: &str) -> String {
    addr.trim().to_lowercase().chars().map(|c| if c.is_ascii_alphanumeric() || "@.-_+".contains(c) { c } else { '_' }).collect()
}

/// Writes a private file (0600) with `bytes`.
fn write_private(p: &Path, bytes: &[u8]) -> std::io::Result<()> {
    use std::io::Write;
    let mut o = std::fs::OpenOptions::new();
    o.create(true).write(true).truncate(true);
    #[cfg(unix)]
    {
        use std::os::unix::fs::OpenOptionsExt;
        o.mode(0o600);
    }
    o.open(p)?.write_all(bytes)
}

fn read_cert(p: &Path) -> Option<X509> {
    X509::from_pem(&std::fs::read(p).ok()?).ok()
}

/// Every certificate in a PEM file (a chain).
fn read_certs(p: &Path) -> Vec<X509> {
    std::fs::read(p).ok().and_then(|b| X509::stack_from_pem(&b).ok()).unwrap_or_default()
}

fn entry(name: &openssl::x509::X509NameRef, nid: Nid) -> Option<String> {
    name.entries_by_nid(nid).next().and_then(|e| e.data().as_utf8().ok()).map(|s| s.to_string())
}

/// A certificate's addresses (subject alternative names, else the subject's
/// emailAddress), lower case.
fn cert_emails(cert: &X509Ref) -> Vec<String> {
    let mut out: Vec<String> = cert.subject_alt_names().map(|names| names.iter().filter_map(|n| n.email().map(|e| e.trim().to_lowercase())).collect()).unwrap_or_default();
    if out.is_empty() {
        out.extend(cert.subject_name().entries_by_nid(Nid::PKCS9_EMAILADDRESS).filter_map(|e| e.data().as_utf8().ok()).map(|s| s.trim().to_lowercase()));
    }
    out.retain(|e| e.contains('@'));
    out
}

/// A certificate's common name, SHA-256 fingerprint (hex, upper case) and end date (2027-11-08).
fn cert_info(cert: &X509Ref) -> (String, String, String) {
    let cn = entry(cert.subject_name(), Nid::COMMONNAME).unwrap_or_default();
    let fpr = cert.digest(openssl::hash::MessageDigest::sha256()).map(|d| d.iter().map(|b| format!("{b:02X}")).collect()).unwrap_or_default();
    // ("Nov  8 12:00:00 2027 GMT")
    let end = chrono::NaiveDateTime::parse_from_str(&cert.not_after().to_string(), "%b %e %H:%M:%S %Y GMT")
        .map(|d| d.format("%Y-%m-%d").to_string())
        .unwrap_or_default();
    (cn, fpr, end)
}

fn cert_info_file(p: &Path) -> (String, String, String) {
    read_cert(p).map(|c| cert_info(&c)).unwrap_or_default()
}

fn expired(cert: &X509Ref) -> bool {
    openssl::asn1::Asn1Time::days_from_now(0).is_ok_and(|now| cert.not_after() < now)
}

/// Why libcrypto said no, in one line.
fn why(e: &openssl::error::ErrorStack) -> String {
    e.errors().first().map(|e| e.reason().unwrap_or("failed").to_string()).unwrap_or_else(|| "failed".into())
}

/// Checks an S/MIME signature (multipart/signed or opaque). None: not S/MIME signed.
pub fn verify(raw: &[u8]) -> Option<Check> {
    kind(raw).filter(|k| *k != Kind::Encrypted)?;
    let err = |d: &str| Some(Check { state: "error".into(), trust: "unknown".into(), detail: d.into(), ..Default::default() });
    let (p7, content) = match Pkcs7::from_smime(raw) {
        Ok(r) => r,
        Err(e) => return err(&format!("The signature couldn't be read ({})", why(&e))),
    };
    let none = Stack::<X509>::new().ok()?;
    let signer = p7.signers(&none, Pkcs7Flags::empty()).ok().and_then(|s| s.iter().next().map(|c| c.to_owned()));
    // Against the system's certificate authorities first; then, to tell a
    // signature that's wrong from one only not traced to a trusted authority,
    // without that.
    let check = |store: &openssl::x509::store::X509StoreRef, flags: Pkcs7Flags| p7.verify(&none, store, content.as_deref(), None, flags);
    let mut trusted = false;
    let mut ok = false;
    if let Some(ca) = ca_bundle() {
        let mut b = X509StoreBuilder::new().ok()?;
        for c in read_certs(&ca) {
            let _ = b.add_cert(c);
        }
        let _ = b.set_purpose(X509PurposeId::SMIME_SIGN);
        let store = b.build();
        if check(&store, Pkcs7Flags::empty()).is_ok() {
            trusted = true;
            ok = true;
        }
    }
    let mut detail = String::new();
    if !ok {
        let store = X509StoreBuilder::new().ok()?.build();
        match check(&store, Pkcs7Flags::NOVERIFY) {
            Ok(()) => {
                ok = true;
                detail = "The signer's certificate isn't from an authority this system trusts".into();
            }
            Err(e) => detail = why(&e),
        }
    }
    let (cn, fpr, _) = signer.as_ref().map(|c| cert_info(c)).unwrap_or_default();
    let issuer = signer.as_ref().and_then(|c| entry(c.issuer_name(), Nid::COMMONNAME)).unwrap_or_default();
    if !issuer.is_empty() {
        detail = if detail.is_empty() { format!("Certificate issued by {issuer}") } else { format!("{detail}\nCertificate issued by {issuer}") };
    }
    let emails = signer.as_ref().map(|c| cert_emails(c)).unwrap_or_default();
    // Kept, to encrypt to this person later.
    if ok {
        if let Some(pem) = signer.as_ref().and_then(|c| c.to_pem().ok()) {
            for e in &emails {
                let _ = std::fs::write(store_dir("others").join(format!("{}.pem", safe(e))), &pem);
            }
        }
    }
    let who = match (cn.is_empty(), emails.first()) {
        (false, Some(e)) => format!("{cn} <{e}>"),
        (true, Some(e)) => e.clone(),
        _ => cn,
    };
    let expired = !trusted && signer.as_ref().is_some_and(|c| expired(c));
    Some(Check {
        state: if ok && expired { "expired".into() } else if ok { "good".into() } else { "bad".into() },
        signer: who,
        key: fpr.chars().rev().take(16).collect::<String>().chars().rev().collect(),
        trust: if trusted { "full".into() } else { "unknown".into() },
        detail,
    })
}

/// Other people's certificates (from their signed mail): [(address, name, fingerprint, ends)].
pub fn others_certificates() -> Vec<(String, String, String, String)> {
    let mut out = Vec::new();
    if let Ok(rd) = std::fs::read_dir(store_dir("others")) {
        for e in rd.flatten() {
            let p = e.path();
            if p.extension().is_some_and(|x| x == "pem") {
                let addr = p.file_stem().map(|s| s.to_string_lossy().to_string()).unwrap_or_default();
                let (cn, fpr, end) = cert_info_file(&p);
                out.push((addr, cn, fpr, end));
            }
        }
    }
    out.sort();
    out
}

pub fn remove_other(addr: &str) {
    let _ = std::fs::remove_file(store_dir("others").join(format!("{}.pem", safe(addr))));
}

/// Your certificates: [(address, name, fingerprint, ends)].
pub fn own_certificates() -> Vec<(String, String, String, String)> {
    let mut out = Vec::new();
    if let Ok(rd) = std::fs::read_dir(store_dir("mine")) {
        for e in rd.flatten() {
            let p = e.path();
            if p.extension().is_some_and(|x| x == "crt") {
                let addr = p.file_stem().map(|s| s.to_string_lossy().to_string()).unwrap_or_default();
                let (cn, fpr, end) = cert_info_file(&p);
                out.push((addr, cn, fpr, end));
            }
        }
    }
    out.sort();
    out
}

fn own(addr: &str) -> Option<(PathBuf, PathBuf, PathBuf)> {
    let d = store_dir("mine");
    let a = safe(addr);
    let (crt, key, chain) = (d.join(format!("{a}.crt")), d.join(format!("{a}.key")), d.join(format!("{a}.chain.pem")));
    (crt.exists() && key.exists()).then_some((crt, key, chain))
}

pub fn can_sign(addr: &str) -> bool {
    own(addr).is_some()
}

/// The certificate to encrypt to someone (theirs from a signed message, or yours).
fn cert_for(addr: &str) -> Option<PathBuf> {
    let a = safe(addr);
    let theirs = store_dir("others").join(format!("{a}.pem"));
    if theirs.exists() {
        return Some(theirs);
    }
    own(addr).map(|(crt, _, _)| crt)
}

/// Of these addresses, those without a certificate to encrypt to.
pub fn missing_certificates(addrs: &[String]) -> Vec<String> {
    addrs.iter().filter(|a| cert_for(a).is_none()).cloned().collect()
}

/// Your certificate and key from a .p12 / .pfx file (its password kept as
/// the key's). Returns the address(es) it's for.
pub fn import_p12(file: &Path, password: &str) -> Result<Vec<String>, String> {
    let der = std::fs::read(file).map_err(|e| e.to_string())?;
    let unreadable = || "It couldn't be read as a certificate file (.p12 / .pfx)".to_string();
    let p12 = openssl::pkcs12::Pkcs12::from_der(&der).map_err(|_| unreadable())?;
    // (Files from older tools use ciphers OpenSSL 3 keeps in its "legacy" set.)
    let parsed = p12.parse2(password).or_else(|e| {
        legacy_provider();
        p12.parse2(password).map_err(|_| e)
    });
    let parsed = parsed.map_err(|e| {
        let w = format!("{e:?}").to_lowercase();
        if w.contains("mac") || w.contains("password") || w.contains("decrypt") { "That password isn't right for this file".to_string() } else { unreadable() }
    })?;
    let cert = parsed.cert.ok_or_else(unreadable)?;
    let key = parsed.pkey.ok_or("The file has no key")?;
    let emails = cert_emails(&cert);
    if emails.is_empty() {
        return Err("This certificate isn't for an email address".into());
    }
    let crt = cert.to_pem().map_err(|e| why(&e))?;
    let key = key.private_key_to_pem_pkcs8_passphrase(openssl::symm::Cipher::aes_256_cbc(), password.as_bytes()).map_err(|e| why(&e))?;
    let chain: Vec<u8> = parsed.ca.map(|s| s.iter().filter_map(|c| c.to_pem().ok()).flatten().collect()).unwrap_or_default();
    let mine = store_dir("mine");
    for e in &emails {
        // (Its password in the system keychain: no asking to sign or read.)
        let _ = crate::live::save_password(&format!("smime:{}", safe(e)), password);
        let a = safe(e);
        std::fs::write(mine.join(format!("{a}.crt")), &crt).map_err(|e| e.to_string())?;
        write_private(&mine.join(format!("{a}.key")), &key).map_err(|e| e.to_string())?;
        if !chain.is_empty() {
            let _ = std::fs::write(mine.join(format!("{a}.chain.pem")), &chain);
        }
    }
    Ok(emails)
}

/// OpenSSL 3's legacy ciphers (RC2, 3DES PKCS#12 files), loaded once.
fn legacy_provider() {
    static LOADED: std::sync::OnceLock<Option<(openssl::provider::Provider, openssl::provider::Provider)>> = std::sync::OnceLock::new();
    LOADED.get_or_init(|| {
        let legacy = openssl::provider::Provider::try_load(None, "legacy", true).ok()?;
        let default = openssl::provider::Provider::try_load(None, "default", true).ok()?;
        Some((legacy, default))
    });
}

/// Removes your certificate for an address.
pub fn remove_own(addr: &str) {
    let d = store_dir("mine");
    let a = safe(addr);
    crate::live::forget_password(&format!("smime:{a}"));
    for ext in ["crt", "key", "chain.pem"] {
        let _ = std::fs::remove_file(d.join(format!("{a}.{ext}")));
    }
}

// ---- Passwords, remembered a while once given.

static REMEMBERED: std::sync::Mutex<Option<std::collections::HashMap<String, (String, std::time::Instant)>>> = std::sync::Mutex::new(None);

fn remembered(addr: &str) -> Option<String> {
    let mut m = REMEMBERED.lock().ok()?;
    let map = m.get_or_insert_with(Default::default);
    match map.get(&safe(addr)) {
        Some((p, at)) if at.elapsed() < std::time::Duration::from_secs(600) => Some(p.clone()),
        _ => None,
    }
}

fn remember(addr: &str, pass: &str) {
    if let Ok(mut m) = REMEMBERED.lock() {
        m.get_or_insert_with(Default::default).insert(safe(addr), (pass.to_string(), std::time::Instant::now()));
    }
}

/// Whether the key for `addr` can be used now without asking (its password remembered).
pub fn unlocked(addr: &str) -> bool {
    remembered(addr).is_some()
}

/// Checks the password for `addr`'s key and remembers it (10 minutes).
pub fn unlock(addr: &str, password: &str) -> Result<(), String> {
    let (_, key, _) = own(addr).ok_or("No certificate of yours for that address")?;
    load_key(&key, password)?;
    remember(addr, password);
    Ok(())
}

/// The key in `path`, decrypted with `password`.
fn load_key(path: &Path, password: &str) -> Result<PKey<Private>, String> {
    let pem = std::fs::read(path).map_err(|e| e.to_string())?;
    PKey::private_key_from_pem_passphrase(&pem, password.as_bytes()).map_err(|_| crate::pgp::BAD_PASSPHRASE.to_string())
}

/// The password for `addr`'s key: given now (checked and remembered), or remembered.
fn password_for(addr: &str, given: Option<&str>) -> Result<String, String> {
    match given {
        Some(p) => {
            unlock(addr, p)?;
            Ok(p.to_string())
        }
        None => remembered(addr)
            .or_else(|| crate::live::password(&format!("smime:{}", safe(addr))).filter(|p| !p.is_empty()))
            .ok_or_else(|| crate::pgp::NEED_PASSPHRASE.to_string()),
    }
}

/// A detached signature (DER) over `data` with `signer`'s certificate.
pub fn sign_detached(data: &[u8], signer: &str) -> Result<Vec<u8>, String> {
    let (crt, key, chain) = own(signer).ok_or("No certificate of yours to sign with")?;
    let password = password_for(signer, None)?;
    let key = load_key(&key, &password)?;
    let cert = read_cert(&crt).ok_or("Your certificate couldn't be read")?;
    let mut extra = Stack::<X509>::new().map_err(|e| why(&e))?;
    for c in read_certs(&chain) {
        let _ = extra.push(c);
    }
    let cms = CmsContentInfo::sign(Some(&cert), Some(&key), Some(&extra), Some(data), CMSOptions::BINARY | CMSOptions::DETACHED)
        .map_err(|e| format!("Couldn't sign: {}", why(&e)))?;
    cms.to_der().map_err(|e| format!("Couldn't sign: {}", why(&e)))
}

/// `data` encrypted (DER, enveloped-data) to each recipient and to `me`.
pub fn encrypt_to(data: &[u8], recipients: &[String], me: &str) -> Result<Vec<u8>, String> {
    let mut certs = Stack::<X509>::new().map_err(|e| why(&e))?;
    for r in recipients.iter().map(String::as_str).chain(std::iter::once(me)) {
        let p = cert_for(r).ok_or_else(|| format!("No certificate to encrypt to {r}"))?;
        certs.push(read_cert(&p).ok_or_else(|| format!("The certificate for {r} couldn't be read"))?).map_err(|e| why(&e))?;
    }
    let cms = CmsContentInfo::encrypt(&certs, data, openssl::symm::Cipher::aes_256_cbc(), CMSOptions::BINARY)
        .map_err(|e| format!("Couldn't encrypt: {}", why(&e)))?;
    cms.to_der().map_err(|e| format!("Couldn't encrypt: {}", why(&e)))
}

/// Decrypts an S/MIME encrypted message with your key (`passphrase`, or one
/// remembered; state "locked" when needed). None: not S/MIME encrypted.
pub fn decrypt(raw: &[u8], passphrase: Option<&str>) -> Option<Decrypted> {
    if kind(raw)? != Kind::Encrypted {
        return None;
    }
    let fail = |d: &str| Some(Decrypted { state: "error".into(), detail: d.into(), ..Default::default() });
    // Which of your certificates it's for: the first that has one (tried in turn).
    let mine = own_certificates();
    if mine.is_empty() {
        return fail("No certificate of yours to read it with (Settings › Privacy › S/MIME)");
    }
    let cms = match CmsContentInfo::smime_read_cms(raw) {
        Ok(c) => c,
        Err(e) => return fail(&format!("The message couldn't be read ({})", why(&e))),
    };
    let mut locked = false;
    for (addr, _, _, _) in &mine {
        let Some((crt, key, _)) = own(addr) else { continue };
        let password = match password_for(addr, passphrase) {
            Ok(p) => p,
            Err(e) => {
                if e == crate::pgp::BAD_PASSPHRASE && mine.len() == 1 {
                    return Some(Decrypted { state: "locked".into(), detail: e, ..Default::default() });
                }
                locked = true;
                continue;
            }
        };
        let (Ok(key), Some(cert)) = (load_key(&key, &password), read_cert(&crt)) else { continue };
        if let Ok(plain) = cms.decrypt(&key, &cert) {
            let p = crate::mime::parse(&plain);
            let mut d = Decrypted { state: "ok".into(), body: p.body, html: p.html, ..Default::default() };
            d.attachments = p.attachments.into_iter().filter(|a| !a.eq_ignore_ascii_case("smime.p7s")).collect();
            if kind(&plain).is_some_and(|k| k != Kind::Encrypted) {
                d.signature = verify(&plain);
            }
            return Some(d);
        }
    }
    if locked {
        return Some(Decrypted { state: "locked".into(), detail: crate::pgp::NEED_PASSPHRASE.into(), ..Default::default() });
    }
    fail("This message was encrypted for a certificate you don't have")
}

#[cfg(test)]
mod tests {
    use super::*;

    /// (The tests share the data folder: one at a time.)
    static ONE_AT_A_TIME: std::sync::Mutex<()> = std::sync::Mutex::new(());

    /// A private scratch folder (removed when dropped).
    struct TempDir(PathBuf);
    impl TempDir {
        fn new() -> TempDir {
            let d = std::env::temp_dir().join(format!("almanac-smime-test-{}-{}", std::process::id(),
                std::time::SystemTime::now().duration_since(std::time::UNIX_EPOCH).unwrap().as_nanos()));
            std::fs::create_dir_all(&d).unwrap();
            TempDir(d)
        }
    }
    impl Drop for TempDir {
        fn drop(&mut self) { let _ = std::fs::remove_dir_all(&self.0); }
    }

    /// A throwaway certificate authority and a certificate for `email` from it,
    /// as a .p12 with `password` (made in process). Returns the .p12.
    fn make_p12(dir: &Path, email: &str, password: &str) -> PathBuf {
        use openssl::asn1::Asn1Time;
        use openssl::bn::BigNum;
        use openssl::hash::MessageDigest;
        use openssl::rsa::Rsa;
        use openssl::x509::extension::{BasicConstraints, ExtendedKeyUsage, KeyUsage, SubjectAlternativeName};
        use openssl::x509::{X509Builder, X509NameBuilder};
        let key = || PKey::from_rsa(Rsa::generate(2048).unwrap()).unwrap();
        let name = |cn: &str, mail: Option<&str>| {
            let mut n = X509NameBuilder::new().unwrap();
            n.append_entry_by_nid(Nid::COMMONNAME, cn).unwrap();
            if let Some(m) = mail { n.append_entry_by_nid(Nid::PKCS9_EMAILADDRESS, m).unwrap(); }
            n.build()
        };
        let base = |serial: u32, subject: &openssl::x509::X509NameRef, issuer: &openssl::x509::X509NameRef, pk: &PKey<Private>| {
            let mut b = X509Builder::new().unwrap();
            b.set_version(2).unwrap();
            b.set_serial_number(&BigNum::from_u32(serial).unwrap().to_asn1_integer().unwrap()).unwrap();
            b.set_subject_name(subject).unwrap();
            b.set_issuer_name(issuer).unwrap();
            b.set_pubkey(pk).unwrap();
            b.set_not_before(&Asn1Time::days_from_now(0).unwrap()).unwrap();
            b.set_not_after(&Asn1Time::days_from_now(2).unwrap()).unwrap();
            b
        };
        let (ca_key, me_key) = (key(), key());
        let ca_name = name("Test CA", None);
        let mut ca = base(1, &ca_name, &ca_name, &ca_key);
        ca.append_extension(BasicConstraints::new().critical().ca().build().unwrap()).unwrap();
        ca.sign(&ca_key, MessageDigest::sha256()).unwrap();
        let ca = ca.build();
        let me_name = name("Test Person", Some(email));
        let mut me = base(2, &me_name, ca.subject_name(), &me_key);
        let san = SubjectAlternativeName::new().email(email).build(&me.x509v3_context(Some(&ca), None)).unwrap();
        me.append_extension(san).unwrap();
        me.append_extension(KeyUsage::new().digital_signature().key_encipherment().build().unwrap()).unwrap();
        me.append_extension(ExtendedKeyUsage::new().email_protection().build().unwrap()).unwrap();
        me.sign(&ca_key, MessageDigest::sha256()).unwrap();
        let me = me.build();
        let mut chain = Stack::new().unwrap();
        chain.push(ca).unwrap();
        let p12 = openssl::pkcs12::Pkcs12::builder().name("me").pkey(&me_key).cert(&me).ca(chain).build2(password).unwrap();
        let out = dir.join("me.p12");
        std::fs::write(&out, p12.to_der().unwrap()).unwrap();
        out
    }

    #[test]
    fn signed_and_encrypted_mail_reads_back() {
        let _one = ONE_AT_A_TIME.lock().unwrap_or_else(|e| e.into_inner());
        if !available() {
            return;
        }
        let dir = TempDir::new();
        let p12 = make_p12(&dir.0, "me@example.org", "secret pw");
        assert_eq!(import_p12(&p12, "wrong").unwrap_err(), "That password isn't right for this file");
        assert_eq!(import_p12(&p12, "secret pw").unwrap(), vec!["me@example.org".to_string()]);
        assert!(can_sign("me@example.org"));
        // Signing: the password comes from the keychain; without it there, asked for once.
        crate::live::forget_password("smime:me@example.org");
        // (Signed without the line break before the next boundary: it's the boundary's.)
        let part = b"Content-Type: text/plain\r\n\r\nHello there";
        assert_eq!(sign_detached(part, "me@example.org").unwrap_err(), crate::pgp::NEED_PASSPHRASE);
        assert_eq!(unlock("me@example.org", "nope").unwrap_err(), crate::pgp::BAD_PASSPHRASE);
        unlock("me@example.org", "secret pw").unwrap();
        let sig = sign_detached(part, "me@example.org").expect("signed");
        // As a message: multipart/signed, the part and the signature.
        use base64::Engine;
        // (Wrapped at 76, as mail has it: openssl's reader wants lines.)
        let wrap = |b: &[u8]| base64::engine::general_purpose::STANDARD.encode(b).as_bytes().chunks(76).map(|c| String::from_utf8_lossy(c).to_string()).collect::<Vec<_>>().join("\r\n");
        let b64 = wrap(&sig);
        let raw = format!(
            "Content-Type: multipart/signed; protocol=\"application/pkcs7-signature\"; micalg=sha-256; boundary=\"almanac-b1\"\r\n\r\n--almanac-b1\r\n{}\r\n--almanac-b1\r\nContent-Type: application/pkcs7-signature; name=smime.p7s\r\nContent-Transfer-Encoding: base64\r\n\r\n{b64}\r\n--almanac-b1--\r\n",
            String::from_utf8_lossy(part)
        );
        let c = verify(raw.as_bytes()).expect("checked");
        assert_eq!(c.state, "good", "{c:?}");
        assert_eq!(c.trust, "unknown", "a throwaway authority isn't trusted by the system");
        assert!(c.signer.contains("me@example.org"), "{c:?}");
        // Changed after signing: bad.
        let c = verify(raw.replace("Hello there", "Hello thera").as_bytes()).unwrap();
        assert_eq!(c.state, "bad");
        // Encrypted to me: locked until the password's given (forgotten here), then read.
        let enc = encrypt_to(part, &[], "me@example.org").expect("encrypted");
        let raw = format!(
            "Content-Type: application/pkcs7-mime; smime-type=enveloped-data; name=smime.p7m\r\nContent-Transfer-Encoding: base64\r\n\r\n{}\r\n",
            wrap(&enc)
        );
        assert_eq!(kind(raw.as_bytes()), Some(Kind::Encrypted));
        let d = decrypt(raw.as_bytes(), None).unwrap();
        assert_eq!(d.state, "ok", "remembered from unlocking: {d:?}");
        assert!(d.body.contains("Hello there"));
        REMEMBERED.lock().unwrap().take();
        let d = decrypt(raw.as_bytes(), None).unwrap();
        assert_eq!(d.state, "locked");
        let d = decrypt(raw.as_bytes(), Some("secret pw")).unwrap();
        assert_eq!(d.state, "ok");
        remove_own("me@example.org");
        assert!(!can_sign("me@example.org"));
    }

    /// Mail sent signed, encrypted or both with S/MIME (the real message
    /// builder) checks out and reads back.
    #[test]
    fn mail_sent_with_smime_reads_back() {
        let _one = ONE_AT_A_TIME.lock().unwrap_or_else(|e| e.into_inner());
        if !available() {
            return;
        }
        let dir = TempDir::new();
        let p12 = make_p12(&dir.0, "signer@example.org", "pw2");
        import_p12(&p12, "pw2").expect("imported");
        let a = crate::live::LiveAccount { email: "signer@example.org".into(), name: "Test Signer".into(), ..Default::default() };
        let base = crate::live::OutMsg { to: "signer@example.org".into(), subject: "Plan".into(), body: "Meet at noon.".into(), html: "<p>Meet at <b>noon</b>.</p>".into(), smime: true, ..Default::default() };
        // Signed (the key's password from the keychain: nothing asked).
        let signed = crate::live::build_message(&a, &crate::live::OutMsg { sign: true, ..base.clone() }).expect("signed");
        let raw = signed.formatted();
        assert_eq!(kind(&raw), Some(Kind::Signed));
        let c = verify(&raw).expect("checked");
        assert_eq!(c.state, "good", "{c:?}");
        assert!(c.detail.contains("Test CA"), "the issuer is said: {c:?}");
        // Encrypted: nothing readable, and reads back.
        let enc = crate::live::build_message(&a, &crate::live::OutMsg { encrypt: true, ..base.clone() }).expect("encrypted");
        let raw = enc.formatted();
        assert!(!String::from_utf8_lossy(&raw).contains("Meet at noon"));
        let d = decrypt(&raw, None).expect("encrypted");
        assert_eq!(d.state, "ok", "{d:?}");
        assert!(d.body.contains("Meet at noon."), "{d:?}");
        // Both: the signature inside checks out.
        let both = crate::live::build_message(&a, &crate::live::OutMsg { sign: true, encrypt: true, ..base.clone() }).expect("both");
        let d = decrypt(&both.formatted(), None).unwrap();
        assert_eq!(d.signature.map(|s| s.state).as_deref(), Some("good"));
        // Someone without a certificate: not sent.
        let err = crate::live::build_message(&a, &crate::live::OutMsg { encrypt: true, to: "nocert@example.net".into(), ..base }).err().unwrap();
        assert!(err.contains("nocert@example.net"), "{err}");
        remove_own("signer@example.org");
    }

    #[test]
    fn kinds_are_told_apart() {
        assert_eq!(kind(b"Content-Type: multipart/signed; protocol=\"application/pkcs7-signature\"; boundary=x\r\n\r\n"), Some(Kind::Signed));
        assert_eq!(kind(b"Content-Type: application/pkcs7-mime; smime-type=signed-data\r\n\r\n"), Some(Kind::Opaque));
        assert_eq!(kind(b"Content-Type: application/x-pkcs7-mime; smime-type=enveloped-data\r\n\r\n"), Some(Kind::Encrypted));
        assert_eq!(kind(b"Content-Type: multipart/signed; protocol=\"application/pgp-signature\"\r\n\r\n"), None);
        assert!(looks_signed(&["smime.p7s".into()]) && looks_encrypted(&["smime.p7m".into()]));
    }
}
