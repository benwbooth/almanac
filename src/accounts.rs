//! Accounts set up once for every app, in hearth's Settings › Accounts (the
//! `hearth-accounts` service on the session bus). When it's there, Almanac's
//! accounts come from it: their passwords and sign-ins are its, and adding,
//! changing or removing accounts happens in Settings. Without it (any other
//! desktop), Almanac keeps its own accounts as before.
//!
//! The first time the service is found, Almanac's own accounts (and its cloud
//! storage sign-ins and app registrations) are copied into it, once; nothing
//! of Almanac's own is deleted, so going back to a desktop without it works.
//! Mail stays keyed by Almanac's account id: an account Almanac brought in
//! keeps it (the service's `app_ids.almanac`), one added in Settings gets
//! "hs:" + the service's id.

use crate::live::LiveAccount;
use serde_json::{json, Value};
use std::collections::HashMap;
use std::sync::{Condvar, Mutex};
use std::time::{Duration, Instant};

pub const BUS_NAME: &str = "io.github.benwbooth.Accounts";
pub const PATH: &str = "/io/github/benwbooth/Accounts";
pub const IFACE: &str = "io.github.benwbooth.Accounts1";
/// Local ids of accounts added in Settings (not brought in by Almanac).
pub const HS_PREFIX: &str = "hs:";
/// Almanac's local ids for its cloud storage sign-ins (as in its keyring).
pub const STORAGE_DROPBOX: &str = "storage-dropbox";
pub const STORAGE_BOX: &str = "storage-box";
pub const STORAGE_NEXTCLOUD: &str = "storage-nextcloud";

/// Sign-in providers whose accounts are mail accounts in Almanac.
const MAIL_OAUTH: [&str; 5] = ["google", "microsoft", "yahoo", "aol", "test"];
/// Kinds that aren't mail, calendar or contacts accounts.
const NOT_MAIL: [&str; 4] = ["server", "dropbox", "box", "nextcloud"];

// ------------------------------------------------------------------ state

/// Whether the service is there: not looked for yet, being looked for, no, yes.
#[derive(Clone, Copy, PartialEq, Eq, Debug)]
pub enum State {
    NotChecked,
    Checking,
    Off,
    On,
}

static STATE: Mutex<State> = Mutex::new(State::NotChecked);
static STATE_SET: Condvar = Condvar::new();

pub fn set_state(s: State) {
    *STATE.lock().unwrap() = s;
    STATE_SET.notify_all();
}

/// The service is there (never waits: for the window's thread).
pub fn is_on() -> bool {
    *STATE.lock().unwrap() == State::On
}

/// The service is there, waiting (up to 15 s) for the first look if it's
/// still going on. Background threads only.
pub fn wait_on() -> bool {
    let mut s = STATE.lock().unwrap();
    let until = Instant::now() + Duration::from_secs(15);
    while *s == State::Checking {
        let left = until.saturating_duration_since(Instant::now());
        if left.is_zero() {
            return false;
        }
        s = STATE_SET.wait_timeout(s, left).unwrap().0;
    }
    *s == State::On
}

/// Turned off by the environment (ALMANAC_ACCOUNTS_SERVICE=0): Almanac's own accounts only.
pub fn disabled() -> bool {
    matches!(std::env::var("ALMANAC_ACCOUNTS_SERVICE").as_deref(), Ok("0") | Ok("off") | Ok("no"))
}

// ------------------------------------------------------------------ errors

#[derive(Debug, Clone, PartialEq)]
pub enum Error {
    /// The provider ended the sign-in: sign in again.
    SignedOut(String),
    /// The account wasn't allowed this (a permission left unticked).
    NotAllowed(String),
    Failed(String),
}

impl Error {
    /// As shown to the person (a signed-out one starts "Signed out", which
    /// `oauth::is_signed_out` knows, so Sign In Again shows).
    pub fn text(&self) -> String {
        match self {
            Error::SignedOut(m) if m.starts_with("Signed out") => m.clone(),
            Error::SignedOut(m) => format!("Signed out: {m}"),
            Error::NotAllowed(m) | Error::Failed(m) => m.clone(),
        }
    }
}

impl From<Error> for String {
    fn from(e: Error) -> String {
        e.text()
    }
}

// ------------------------------------------------------------------ client

pub struct Token {
    pub token: String,
    pub expires_in: u64,
}

#[cfg(target_os = "linux")]
#[derive(Clone)]
pub struct Client {
    conn: zbus::blocking::Connection,
}

#[cfg(target_os = "linux")]
fn map_err(e: zbus::Error) -> Error {
    match e {
        zbus::Error::MethodError(name, desc, _) => {
            let msg = desc.unwrap_or_else(|| name.to_string());
            match name.as_str().rsplit('.').next().unwrap_or("") {
                "SignedOut" => Error::SignedOut(msg),
                "NotAllowed" => Error::NotAllowed(msg),
                _ => Error::Failed(msg),
            }
        }
        e => Error::Failed(format!("Settings › Accounts didn't answer: {e}")),
    }
}

#[cfg(target_os = "linux")]
impl Client {
    /// On the session bus (one connection, shared).
    pub fn session() -> Result<Client, Error> {
        static SHARED: Mutex<Option<Client>> = Mutex::new(None);
        let mut s = SHARED.lock().unwrap();
        if let Some(c) = s.as_ref() {
            return Ok(c.clone());
        }
        let conn = zbus::blocking::connection::Builder::session()
            .and_then(|b| b.method_timeout(Duration::from_secs(120)).build())
            .map_err(|e| Error::Failed(format!("No session bus: {e}")))?;
        let c = Client { conn };
        *s = Some(c.clone());
        Ok(c)
    }

    /// On the bus at `address` (tests: a bus of their own).
    #[cfg_attr(not(test), allow(dead_code))]
    pub fn at(address: &str) -> Result<Client, Error> {
        let conn = zbus::blocking::connection::Builder::address(address)
            .and_then(|b| b.method_timeout(Duration::from_secs(120)).build())
            .map_err(|e| Error::Failed(format!("No bus at {address}: {e}")))?;
        Ok(Client { conn })
    }

    /// Whether the service is running or can be started.
    pub fn available(&self) -> bool {
        let Ok(dbus) = zbus::blocking::fdo::DBusProxy::new(&self.conn) else { return false };
        let Ok(name) = zbus::names::BusName::try_from(BUS_NAME) else { return false };
        if dbus.name_has_owner(name).unwrap_or(false) {
            return true;
        }
        dbus.list_activatable_names().map(|names| names.iter().any(|n| n.as_str() == BUS_NAME)).unwrap_or(false)
    }

    fn call<B, R>(&self, method: &str, body: &B) -> Result<R, Error>
    where
        B: serde::Serialize + zbus::zvariant::DynamicType,
        R: for<'d> serde::Deserialize<'d> + zbus::zvariant::Type,
    {
        let reply = self.conn.call_method(Some(BUS_NAME), PATH, Some(IFACE), method, body).map_err(map_err)?;
        reply.body().deserialize::<R>().map_err(|e| Error::Failed(format!("Settings › Accounts answered oddly: {e}")))
    }

    fn call_unit<B>(&self, method: &str, body: &B) -> Result<(), Error>
    where
        B: serde::Serialize + zbus::zvariant::DynamicType,
    {
        self.conn.call_method(Some(BUS_NAME), PATH, Some(IFACE), method, body).map(|_| ()).map_err(map_err)
    }

    /// The accounts (no secrets).
    pub fn list(&self) -> Result<Vec<Value>, Error> {
        let s: String = self.call("List", &())?;
        Ok(serde_json::from_str::<Value>(&s).ok().and_then(|v| v.as_array().cloned()).unwrap_or_default())
    }

    pub fn password(&self, id: &str) -> Result<String, Error> {
        self.call("Password", &(id,))
    }

    pub fn access_token(&self, id: &str, purpose: &str) -> Result<Token, Error> {
        let s: String = self.call("AccessToken", &(id, purpose))?;
        let v: Value = serde_json::from_str(&s).unwrap_or(Value::Null);
        let token = v.get("token").and_then(Value::as_str).filter(|t| !t.is_empty()).ok_or_else(|| Error::Failed("Settings › Accounts gave no token.".into()))?;
        Ok(Token { token: token.to_string(), expires_in: v.get("expires_in").and_then(Value::as_u64).unwrap_or(600) })
    }

    /// Adds or changes an account: its id in the service.
    pub fn save(&self, rec: &Value) -> Result<String, Error> {
        self.call("Save", &(rec.to_string(),))
    }

    pub fn remove(&self, id: &str) -> Result<(), Error> {
        self.call_unit("Remove", &(id,))
    }

    pub fn registrations(&self) -> Result<Value, Error> {
        let s: String = self.call("Registrations", &())?;
        Ok(serde_json::from_str(&s).unwrap_or(Value::Null))
    }

    pub fn save_registration(&self, provider: &str, rec: &Value) -> Result<(), Error> {
        self.call_unit("SaveRegistration", &(provider, rec.to_string()))
    }

    /// Opens Settings › Accounts (at the account `id`, if given). False when
    /// it can't (no hearth): show Almanac's own Accounts then.
    pub fn open_settings(&self, id: &str) -> bool {
        self.call::<_, bool>("OpenSettings", &(id,)).unwrap_or(false)
    }

    /// The browser sign-in, run by the service (for `id`: signing in again;
    /// Nextcloud: `id` is its server). Waits for it to finish: {ok, id, email} or {ok: false, error}.
    pub fn sign_in(&self, provider: &str, id: &str) -> Result<Value, Error> {
        let rule = zbus::MatchRule::builder()
            .msg_type(zbus::message::Type::Signal)
            .interface(IFACE)
            .and_then(|r| r.member("SignInDone"))
            .and_then(|r| r.path(PATH))
            .map(|r| r.build())
            .map_err(|e| Error::Failed(e.to_string()))?;
        let iter = zbus::blocking::MessageIterator::for_match_rule(rule, &self.conn, Some(16)).map_err(map_err)?;
        let session: String = self.call("SignIn", &(provider, id))?;
        let (tx, rx) = std::sync::mpsc::channel();
        std::thread::spawn(move || {
            for msg in iter {
                let Ok(msg) = msg else { continue };
                if let Ok((s, result)) = msg.body().deserialize::<(String, String)>() {
                    if s == session {
                        let _ = tx.send(result);
                        return;
                    }
                }
            }
        });
        let r = rx.recv_timeout(Duration::from_secs(11 * 60)).map_err(|_| Error::Failed("Sign-in timed out.".into()))?;
        Ok(serde_json::from_str(&r).unwrap_or(Value::Null))
    }

    /// Calls `changed(running)` (on a thread of its own) when the accounts
    /// change, or the service starts or stops.
    pub fn watch(&self, changed: impl Fn(bool) + Send + Sync + 'static) {
        let changed = std::sync::Arc::new(changed);
        let rules = [
            zbus::MatchRule::builder().msg_type(zbus::message::Type::Signal).interface(IFACE).and_then(|r| r.member("Changed")).map(|r| r.build()),
            zbus::MatchRule::builder()
                .msg_type(zbus::message::Type::Signal)
                .sender("org.freedesktop.DBus")
                .and_then(|r| r.interface("org.freedesktop.DBus"))
                .and_then(|r| r.member("NameOwnerChanged"))
                .and_then(|r| r.arg(0, BUS_NAME))
                .map(|r| r.build()),
        ];
        for (i, rule) in rules.into_iter().enumerate() {
            let Ok(rule) = rule else { continue };
            let Ok(iter) = zbus::blocking::MessageIterator::for_match_rule(rule, &self.conn, Some(64)) else { continue };
            let changed = changed.clone();
            std::thread::spawn(move || {
                for msg in iter {
                    let Ok(msg) = msg else { continue };
                    let running = if i == 0 {
                        true
                    } else {
                        msg.body().deserialize::<(String, String, String)>().map(|(_, _, new)| !new.is_empty()).unwrap_or(true)
                    };
                    forget_tokens();
                    changed(running);
                }
            });
        }
    }
}

/// Without D-Bus (Windows, macOS): never there.
#[cfg(not(target_os = "linux"))]
#[derive(Clone)]
pub struct Client;

#[cfg(not(target_os = "linux"))]
impl Client {
    pub fn session() -> Result<Client, Error> {
        Err(Error::Failed("No accounts service here.".into()))
    }
    pub fn available(&self) -> bool {
        false
    }
    pub fn list(&self) -> Result<Vec<Value>, Error> {
        Ok(Vec::new())
    }
    pub fn password(&self, _id: &str) -> Result<String, Error> {
        Err(Error::Failed("No accounts service here.".into()))
    }
    pub fn access_token(&self, _id: &str, _purpose: &str) -> Result<Token, Error> {
        Err(Error::Failed("No accounts service here.".into()))
    }
    pub fn save(&self, _rec: &Value) -> Result<String, Error> {
        Err(Error::Failed("No accounts service here.".into()))
    }
    pub fn remove(&self, _id: &str) -> Result<(), Error> {
        Ok(())
    }
    pub fn registrations(&self) -> Result<Value, Error> {
        Ok(Value::Null)
    }
    pub fn save_registration(&self, _provider: &str, _rec: &Value) -> Result<(), Error> {
        Ok(())
    }
    pub fn open_settings(&self, _id: &str) -> bool {
        false
    }
    pub fn sign_in(&self, _provider: &str, _id: &str) -> Result<Value, Error> {
        Err(Error::Failed("No accounts service here.".into()))
    }
    pub fn watch(&self, _changed: impl Fn(bool) + Send + Sync + 'static) {}
}

/// Whether the service is there (on the session bus). Blocks: background threads only.
pub fn detect() -> bool {
    if disabled() {
        return false;
    }
    Client::session().map(|c| c.available()).unwrap_or(false)
}

// ------------------------------------------------------------------ tokens and passwords

static TOKENS: Mutex<Option<HashMap<String, (String, Instant)>>> = Mutex::new(None);

/// Forgets the access tokens kept (the accounts changed).
pub fn forget_tokens() {
    *TOKENS.lock().unwrap() = None;
}

/// What a token is asked for: mail, calendar, contacts or drive.
pub fn purpose(r: &crate::oauth::Resource) -> &'static str {
    match r {
        crate::oauth::Resource::Mail => "mail",
        crate::oauth::Resource::Data => "calendar",
        crate::oauth::Resource::Drive => "drive",
    }
}

/// An access token for the service's account `id` (kept until shortly before it runs out).
pub fn token_with(c: &Client, id: &str, purpose: &str) -> Result<String, Error> {
    let key = format!("{id}\n{purpose}");
    if let Some((t, until)) = TOKENS.lock().unwrap().as_ref().and_then(|m| m.get(&key)).cloned() {
        if Instant::now() < until {
            return Ok(t);
        }
    }
    let t = match c.access_token(id, purpose) {
        // Calendars and contacts are one kind of access in Almanac: a sign-in
        // that allowed only contacts still syncs them.
        Err(Error::NotAllowed(_)) if purpose == "calendar" => return token_with(c, id, "contacts"),
        r => r?,
    };
    let until = Instant::now() + Duration::from_secs(t.expires_in.saturating_sub(120).max(30));
    TOKENS.lock().unwrap().get_or_insert_with(HashMap::new).insert(key, (t.token.clone(), until));
    Ok(t.token)
}

/// An access token for the service's account `id`. Background threads only.
pub fn token(id: &str, r: crate::oauth::Resource) -> Result<String, String> {
    let c = Client::session()?;
    Ok(token_with(&c, id, purpose(&r))?)
}

/// The password the service keeps for its account `id`. Background threads only.
pub fn password(id: &str) -> Result<String, String> {
    Ok(Client::session()?.password(id)?)
}

/// Said when an account comes from Settings › Accounts but the service isn't running.
pub const NOT_RUNNING: &str = "This account is set up in Settings › Accounts, which isn't running.";

// ------------------------------------------------------------------ accounts → Almanac

fn s<'a>(v: &'a Value, k: &str) -> &'a str {
    v.get(k).and_then(Value::as_str).unwrap_or("")
}

fn port(v: &Value, k: &str, d: u16) -> u16 {
    v.get(k).and_then(|x| x.as_u64().or_else(|| x.as_str().and_then(|t| t.parse().ok()))).map(|x| x as u16).filter(|p| *p > 0).unwrap_or(d)
}

/// A service account Almanac shows as a mail / calendar / contacts account.
pub fn is_mail_account(rec: &Value) -> bool {
    let kind = s(rec, "kind");
    if kind.is_empty() || NOT_MAIL.contains(&kind) {
        return false;
    }
    match rec.get("uses").and_then(Value::as_array) {
        Some(uses) => uses.iter().any(|u| matches!(u.as_str(), Some("mail" | "calendar" | "contacts"))),
        None => true,
    }
}

/// Whether the account can be used right now for mail, calendars or
/// contacts (a sign-in being redone has none for a moment).
fn usable(rec: &Value) -> bool {
    match rec.get("uses").and_then(Value::as_array) {
        Some(uses) => uses.iter().any(|u| matches!(u.as_str(), Some("mail" | "calendar" | "contacts"))),
        None => true,
    }
}

/// Almanac's id for a service account.
pub fn local_id(rec: &Value) -> String {
    match rec.pointer("/app_ids/almanac").and_then(Value::as_str).filter(|x| !x.is_empty()) {
        Some(id) => id.to_string(),
        None => format!("{HS_PREFIX}{}", s(rec, "id")),
    }
}

/// The provider Almanac knows a service account kind by ("" for password accounts).
fn provider_of(kind: &str) -> &str {
    if MAIL_OAUTH.contains(&kind) {
        kind
    } else {
        ""
    }
}

/// A service account as Almanac's account (`was`: Almanac's copy, whose
/// sync state stays).
pub fn to_live(rec: &Value, was: Option<&LiveAccount>) -> LiveAccount {
    let kind = s(rec, "kind");
    let provider = provider_of(kind).to_string();
    let mail = rec.get("mail").cloned().unwrap_or(Value::Null);
    let email = s(rec, "email").to_string();
    let grant = rec.pointer("/grants/0").cloned().unwrap_or(Value::Null);
    let (imap_d, smtp_d) = if provider.is_empty() { (993, 465) } else { let m = crate::oauth::mail_servers(&provider); (993, m.2) };
    let mut a = LiveAccount {
        id: was.map(|w| w.id.clone()).unwrap_or_else(|| local_id(rec)),
        name: if s(rec, "name").is_empty() { email.clone() } else { s(rec, "name").to_string() },
        email: email.clone(),
        full_name: s(rec, "full_name").to_string(),
        username: if s(rec, "username").is_empty() { email.clone() } else { s(rec, "username").to_string() },
        imap_host: s(&mail, "imap_host").to_string(),
        imap_port: port(&mail, "imap_port", imap_d),
        smtp_host: s(&mail, "smtp_host").to_string(),
        smtp_port: port(&mail, "smtp_port", smtp_d),
        caldav_url: s(rec, "caldav_url").to_string(),
        carddav_url: s(rec, "carddav_url").to_string(),
        provider,
        client_id: s(&grant, "client_id").to_string(),
        client_secret: s(&grant, "client_secret").to_string(),
        tenant: s(&grant, "tenant").to_string(),
        incoming: match s(&mail, "incoming") {
            "pop" => "pop".into(),
            "ews" => "ews".into(),
            _ => String::new(),
        },
        hearth: s(rec, "id").to_string(),
        ..Default::default()
    };
    if let Some(w) = was {
        a.last_sync = w.last_sync.clone();
        a.last_error = w.last_error.clone();
        if a.full_name.is_empty() {
            a.full_name = w.full_name.clone();
        }
    }
    a
}

/// What to change in Almanac's accounts to match the service's.
#[derive(Default, Debug)]
pub struct SyncPlan {
    /// Every account from the service, as Almanac's (new and changed ones).
    pub accounts: Vec<LiveAccount>,
    /// Ids of accounts new to Almanac (to read for the first time).
    pub added: Vec<String>,
    /// Ids of accounts signed in again (to sync now).
    pub retry: Vec<String>,
    /// Ids of Almanac's accounts from the service that it no longer has.
    pub gone: Vec<String>,
    /// (service id, Almanac id): Almanac's own account found in the service
    /// (added there too): told to the service so it stays matched.
    pub link: Vec<(String, String)>,
}

fn same_address(a: &LiveAccount, rec: &Value) -> bool {
    !a.email.is_empty() && a.email.eq_ignore_ascii_case(s(rec, "email")) && a.provider == provider_of(s(rec, "kind"))
}

/// Matches Almanac's accounts (`local`) with the service's list.
pub fn plan_sync(local: &[LiveAccount], list: &[Value]) -> SyncPlan {
    let mut plan = SyncPlan::default();
    let mut taken: Vec<String> = Vec::new();
    for rec in list.iter().filter(|r| is_mail_account(r)) {
        let sid = s(rec, "id");
        if sid.is_empty() {
            continue;
        }
        let lid = local_id(rec);
        let was = local
            .iter()
            .find(|a| a.hearth == sid)
            .or_else(|| local.iter().find(|a| a.id == lid))
            // Almanac's own account, added in Settings too (or before the copy).
            .or_else(|| local.iter().find(|a| a.hearth.is_empty() && !taken.contains(&a.id) && same_address(a, rec)));
        let mut a = to_live(rec, was);
        if taken.contains(&a.id) {
            continue;
        }
        taken.push(a.id.clone());
        match was {
            None => plan.added.push(a.id.clone()),
            Some(w) => {
                if w.hearth.is_empty() && lid != w.id {
                    plan.link.push((sid.to_string(), w.id.clone()));
                }
            }
        }
        let signed_out = rec.get("signed_out").and_then(Value::as_bool).unwrap_or(false);
        let was_out = was.is_some_and(|w| crate::oauth::is_signed_out(&w.last_error));
        if signed_out {
            if !was_out {
                let e = s(rec, "error");
                a.last_error = if e.starts_with("Signed out") { e.to_string() } else { format!("Signed out: {e} Sign in again.").replace("  ", " ") };
            }
        } else if was_out && usable(rec) {
            a.last_error.clear();
            plan.retry.push(a.id.clone());
        }
        plan.accounts.push(a);
    }
    for a in local.iter().filter(|a| !a.hearth.is_empty()) {
        if !list.iter().any(|r| s(r, "id") == a.hearth) && !taken.contains(&a.id) {
            plan.gone.push(a.id.clone());
        }
    }
    plan
}

// ------------------------------------------------------------------ Almanac → accounts (the copy)

/// Almanac's cloud storage set-up, for the copy.
#[derive(Default, Clone)]
pub struct CloudLocal {
    /// App registrations (client id, secret) for Dropbox and Box
    pub dropbox_client: Option<(String, String)>,
    pub box_client: Option<(String, String)>,
    pub nextcloud_server: String,
    pub nextcloud_user: String,
}

/// The scope a grant from Almanac's own sign-in has (the service works out
/// what each grant may be used for from it).
fn grant_scope(a: &LiveAccount, drive_note: &str) -> String {
    use crate::oauth::{scopes, Resource, GOOGLE, MICROSOFT};
    match a.provider.as_str() {
        GOOGLE if drive_note == "no" => scopes(GOOGLE, &Resource::Data).to_string(),
        GOOGLE => format!("{} {}", scopes(GOOGLE, &Resource::Data), scopes(GOOGLE, &Resource::Drive)),
        MICROSOFT => format!(
            "{} https://graph.microsoft.com/Files.ReadWrite https://outlook.office.com/IMAP.AccessAsUser.All https://outlook.office.com/SMTP.Send",
            scopes(MICROSOFT, &Resource::Data)
        ),
        p => scopes(p, &Resource::Data).to_string(),
    }
}

/// One of Almanac's accounts as a service record, with its secrets
/// (`secret(key)`: Almanac's keyring entry; `drive_note`: "no" when Google
/// Drive wasn't allowed).
pub fn account_record(a: &LiveAccount, secret: &dyn Fn(&str) -> Option<String>, drive_note: &str) -> Value {
    let mut rec = json!({
        "name": a.name, "email": a.email, "app_ids": {"almanac": a.id},
        "mail": {"incoming": a.incoming, "imap_host": a.imap_host, "imap_port": a.imap_port, "smtp_host": a.smtp_host, "smtp_port": a.smtp_port},
    });
    if !a.full_name.is_empty() {
        rec["full_name"] = json!(a.full_name);
    }
    // Copied with an id of its own making, so copying again (a try that half
    // worked, then again) can't add it twice; the same account set up in
    // Settings already is merged into instead (by its address).
    rec["id"] = json!(if a.hearth.is_empty() { format!("almanac-{}", a.id) } else { a.hearth.clone() });
    if MAIL_OAUTH.contains(&a.provider.as_str()) {
        rec["kind"] = json!(a.provider);
        let (cid, csecret) = if a.client_id.is_empty() {
            crate::oauth::builtin_client(&a.provider).unwrap_or_default()
        } else {
            (a.client_id.clone(), a.client_secret.clone())
        };
        let mut grant = json!({"client_id": cid, "client_secret": csecret, "tenant": a.tenant, "scope": grant_scope(a, drive_note)});
        // (Without its refresh token the account still comes across: the
        // service says it's signed out, and Sign In Again fixes it.)
        if let Some(t) = secret(&format!("{}:refresh", a.id)).filter(|t| !t.is_empty()) {
            grant["refresh_token"] = json!(t);
        }
        rec["grants"] = json!([grant]);
    } else {
        rec["kind"] = json!("mail");
        rec["username"] = json!(a.username);
        rec["caldav_url"] = json!(a.caldav_url);
        rec["carddav_url"] = json!(a.carddav_url);
        if let Some(p) = secret(&a.id).filter(|p| !p.is_empty()) {
            rec["password"] = json!(p);
        }
    }
    rec
}

/// Almanac's cloud storage sign-ins as service records: (Almanac's id, record).
pub fn storage_records(cloud: &CloudLocal, secret: &dyn Fn(&str) -> Option<String>) -> Vec<(String, Value)> {
    let mut out = Vec::new();
    for (kind, name, local, client, scope) in [
        ("dropbox", "Dropbox", STORAGE_DROPBOX, &cloud.dropbox_client, "files.content.write files.content.read sharing.write sharing.read"),
        ("box", "Box", STORAGE_BOX, &cloud.box_client, ""),
    ] {
        let Some(token) = secret(&format!("{local}:refresh")).filter(|t| !t.is_empty()) else { continue };
        let (cid, csecret) = client.clone().unwrap_or_default();
        out.push((
            local.to_string(),
            json!({"id": format!("almanac-{local}"), "kind": kind, "name": name, "app_ids": {"almanac": local},
                   "grants": [{"client_id": cid, "client_secret": csecret, "scope": scope, "refresh_token": token}]}),
        ));
    }
    if let Some(pass) = secret(&format!("{STORAGE_NEXTCLOUD}:password")).filter(|p| !p.is_empty()) {
        if !cloud.nextcloud_server.is_empty() {
            out.push((
                STORAGE_NEXTCLOUD.to_string(),
                json!({"id": format!("almanac-{STORAGE_NEXTCLOUD}"), "kind": "nextcloud", "server": cloud.nextcloud_server, "user": cloud.nextcloud_user,
                       "name": format!("Nextcloud ({})", cloud.nextcloud_user), "password": pass,
                       "app_ids": {"almanac": STORAGE_NEXTCLOUD}}),
            ));
        }
    }
    out
}

/// Almanac's app registrations the service lacks: (provider, record).
pub fn registration_records(have: &Value, client: &dyn Fn(&str) -> Option<(String, String)>, google_project: &str) -> Vec<(String, Value)> {
    let mut out = Vec::new();
    for p in ["google", "microsoft", "yahoo", "aol", "dropbox", "box"] {
        if have.pointer(&format!("/{p}/ready")).and_then(Value::as_bool).unwrap_or(false) {
            continue;
        }
        let Some((id, secret)) = client(p).filter(|(id, _)| !id.is_empty()) else { continue };
        let mut rec = json!({"client_id": id, "client_secret": secret});
        if p == "google" && !google_project.is_empty() {
            rec["project"] = json!(google_project);
        }
        out.push((p.to_string(), rec));
    }
    out
}

/// What the copy did.
#[derive(Default, Debug)]
pub struct Migrated {
    /// (Almanac's id, the service's id) for each account copied
    pub linked: Vec<(String, String)>,
    /// What couldn't be copied (it's tried again next time)
    pub failed: Vec<String>,
}

/// Copies Almanac's accounts, cloud storage and registrations into the
/// service. Nothing of Almanac's own is changed or deleted. Saving the same
/// account again merges into it, so running it twice is harmless.
pub fn migrate(
    c: &Client,
    live: &[LiveAccount],
    secret: &dyn Fn(&str) -> Option<String>,
    drive_note: &dyn Fn(&str) -> String,
    cloud: &CloudLocal,
    client: &dyn Fn(&str) -> Option<(String, String)>,
    google_project: &str,
) -> Migrated {
    let mut done = Migrated::default();
    // Registrations first: the accounts' sign-ins need them.
    match c.registrations() {
        Ok(have) => {
            for (p, rec) in registration_records(&have, client, google_project) {
                if let Err(e) = c.save_registration(&p, &rec) {
                    done.failed.push(format!("{p} registration: {}", e.text()));
                }
            }
        }
        Err(e) => done.failed.push(format!("registrations: {}", e.text())),
    }
    for a in live.iter().filter(|a| !a.id.starts_with(HS_PREFIX)) {
        let rec = account_record(a, secret, &drive_note(&a.id));
        match c.save(&rec) {
            Ok(sid) => done.linked.push((a.id.clone(), sid)),
            Err(e) => done.failed.push(format!("{}: {}", a.name, e.text())),
        }
    }
    for (local, rec) in storage_records(cloud, secret) {
        match c.save(&rec) {
            Ok(sid) => done.linked.push((local, sid)),
            Err(e) => done.failed.push(format!("{local}: {}", e.text())),
        }
    }
    done
}

/// The service's cloud storage account of `kind` (dropbox, box, nextcloud).
pub fn storage_account<'a>(list: &'a [Value], kind: &str) -> Option<&'a Value> {
    list.iter().find(|r| s(r, "kind") == kind && !r.get("signed_out").and_then(Value::as_bool).unwrap_or(false))
        .or_else(|| list.iter().find(|r| s(r, "kind") == kind))
}

#[cfg(all(test, target_os = "linux"))]
mod tests {
    use super::*;
    use std::io::BufRead;
    use std::process::{Child, Command, Stdio};

    fn acct(id: &str, provider: &str, email: &str) -> LiveAccount {
        LiveAccount {
            id: id.into(),
            name: format!("{email} ({id})"),
            email: email.into(),
            full_name: "Sam Sample".into(),
            username: email.into(),
            provider: provider.into(),
            last_sync: "yesterday".into(),
            ..Default::default()
        }
    }

    fn password_account() -> LiveAccount {
        LiveAccount {
            imap_host: "imap.example.org".into(),
            imap_port: 993,
            smtp_host: "smtp.example.org".into(),
            smtp_port: 587,
            caldav_url: "https://dav.example.org/cal/".into(),
            carddav_url: "https://dav.example.org/card/".into(),
            username: "sam".into(),
            ..acct("acct1", "", "sam@example.org")
        }
    }

    fn google_account() -> LiveAccount {
        LiveAccount {
            imap_host: "imap.gmail.com".into(),
            imap_port: 993,
            smtp_host: "smtp.gmail.com".into(),
            smtp_port: 465,
            client_id: "gid".into(),
            client_secret: "gsecret".into(),
            ..acct("acct2", "google", "sam@gmail.com")
        }
    }

    fn pop_account() -> LiveAccount {
        LiveAccount { imap_host: "pop.example.net".into(), imap_port: 995, smtp_host: "smtp.example.net".into(), smtp_port: 465, incoming: "pop".into(), ..acct("acct3", "", "sam@example.net") }
    }

    fn secrets() -> HashMap<String, String> {
        HashMap::from([
            ("acct1".to_string(), "pw1".to_string()),
            ("acct2:refresh".to_string(), "rt-google".to_string()),
            ("acct3".to_string(), "pw3".to_string()),
            ("storage-dropbox:refresh".to_string(), "rt-dropbox".to_string()),
            ("storage-nextcloud:password".to_string(), "nc-app-pw".to_string()),
        ])
    }

    #[test]
    fn records_from_almanac_accounts() {
        let sec = secrets();
        let get = |k: &str| sec.get(k).cloned();
        let r = account_record(&password_account(), &get, "");
        assert_eq!(r["kind"], "mail");
        assert_eq!(r["password"], "pw1");
        assert_eq!(r["username"], "sam");
        assert_eq!(r["mail"]["smtp_port"], 587);
        assert_eq!(r["app_ids"]["almanac"], "acct1");
        let g = account_record(&google_account(), &get, "");
        assert_eq!(g["kind"], "google");
        assert_eq!(g["grants"][0]["refresh_token"], "rt-google");
        assert_eq!(g["grants"][0]["client_id"], "gid");
        assert!(g["grants"][0]["scope"].as_str().unwrap().contains("https://mail.google.com/"));
        assert!(g["grants"][0]["scope"].as_str().unwrap().contains("drive.file"));
        assert!(!account_record(&google_account(), &get, "no")["grants"][0]["scope"].as_str().unwrap().contains("drive"));
        // No refresh token: still copied (it shows as signed out).
        let none = |_: &str| None;
        assert!(account_record(&google_account(), &none, "")["grants"][0].get("refresh_token").is_none());
        let cloud = CloudLocal { dropbox_client: Some(("dbid".into(), "".into())), nextcloud_server: "https://nc.example".into(), nextcloud_user: "sam".into(), ..Default::default() };
        let st = storage_records(&cloud, &get);
        assert_eq!(st.len(), 2, "dropbox and nextcloud (box isn't signed in)");
        assert_eq!(st[0].1["grants"][0]["refresh_token"], "rt-dropbox");
        assert_eq!(st[1].1["password"], "nc-app-pw");
        let regs = registration_records(&json!({"google": {"ready": true}, "microsoft": {"ready": false}}), &|p: &str| (p != "box").then(|| (format!("{p}-id"), "s".to_string())), "proj");
        let names: Vec<&str> = regs.iter().map(|(p, _)| p.as_str()).collect();
        assert_eq!(names, ["microsoft", "yahoo", "aol", "dropbox"], "only what the service lacks");
    }

    #[test]
    fn plan_matches_and_drops() {
        let mut linked = google_account();
        linked.hearth = "a1".into();
        linked.last_error = "Signed out: Token has been expired or revoked.".into();
        let mut gone = password_account();
        gone.hearth = "a9".into();
        let own = pop_account();
        let list = vec![
            json!({"id": "a1", "kind": "google", "email": "sam@gmail.com", "name": "Gmail", "uses": ["mail", "calendar"], "app_ids": {"almanac": "acct2"},
                   "mail": {"imap_host": "imap.gmail.com", "imap_port": 993, "smtp_host": "smtp.gmail.com", "smtp_port": 465}, "grants": [{"id": "g1", "client_id": "gid"}]}),
            json!({"id": "a2", "kind": "mail", "email": "sam@example.net", "uses": ["mail"], "mail": {"incoming": "pop", "imap_host": "pop.example.net", "imap_port": 995}}),
            json!({"id": "a3", "kind": "microsoft", "email": "sam@outlook.com", "uses": ["mail", "calendar", "contacts", "drive", "files"]}),
            json!({"id": "a4", "kind": "dropbox", "uses": ["drive", "files"]}),
            json!({"id": "a5", "kind": "google", "email": "docs@gmail.com", "uses": ["drive", "files"]}),
        ];
        let p = plan_sync(&[linked, gone, own], &list);
        let ids: Vec<&str> = p.accounts.iter().map(|a| a.id.as_str()).collect();
        assert_eq!(ids, ["acct2", "acct3", "hs:a3"], "storage and Drive-only accounts aren't mail accounts");
        assert_eq!(p.added, ["hs:a3"]);
        assert_eq!(p.retry, ["acct2"], "signed in again: synced now");
        assert_eq!(p.gone, ["acct1"]);
        assert_eq!(p.link, [("a2".to_string(), "acct3".to_string())], "Almanac's own POP account found by its address");
        let g = &p.accounts[0];
        assert_eq!((g.name.as_str(), g.last_sync.as_str(), g.last_error.as_str(), g.hearth.as_str()), ("Gmail", "yesterday", "", "a1"));
        assert_eq!(p.accounts[2].smtp_port, 587, "Microsoft's own SMTP port");
        // Signed out in the service: Sign In Again shows.
        let out = vec![json!({"id": "a1", "kind": "google", "email": "sam@gmail.com", "uses": ["mail"], "signed_out": true, "error": "Signed out: gone. Sign in again (Settings > Accounts)."})];
        let mut l = google_account();
        l.hearth = "a1".into();
        let p = plan_sync(&[l], &out);
        assert!(crate::oauth::is_signed_out(&p.accounts[0].last_error));
    }

    // ---------------------------------------------- against the real service

    struct Bus {
        daemon: Child,
        service: Option<Child>,
        address: String,
        dir: std::path::PathBuf,
    }

    impl Drop for Bus {
        fn drop(&mut self) {
            if let Some(s) = self.service.as_mut() {
                let _ = s.kill();
                let _ = s.wait();
            }
            let _ = self.daemon.kill();
            let _ = self.daemon.wait();
            let _ = std::fs::remove_dir_all(&self.dir);
        }
    }

    /// A bus of its own with hearth-accounts on it (its accounts and secrets
    /// in a scratch folder). None when the helper or its Python isn't here.
    /// A stand-in token page that ends every sign-in (invalid_grant).
    fn refusing_provider() -> String {
        let l = std::net::TcpListener::bind("127.0.0.1:0").unwrap();
        let base = format!("http://127.0.0.1:{}", l.local_addr().unwrap().port());
        std::thread::spawn(move || {
            for s in l.incoming() {
                let Ok(mut s) = s else { continue };
                use std::io::{Read, Write};
                let mut buf = [0u8; 8192];
                let _ = s.read(&mut buf);
                let body = r#"{"error": "invalid_grant", "error_description": "Token has been expired or revoked."}"#;
                let _ = write!(s, "HTTP/1.1 400 Bad Request\r\nContent-Type: application/json\r\nContent-Length: {}\r\nConnection: close\r\n\r\n{body}", body.len());
            }
        });
        base
    }

    fn private_service(name: &str) -> Option<Bus> {
        let helper = std::env::var("HEARTH_ACCOUNTS_HELPER")
            .map(std::path::PathBuf::from)
            .unwrap_or_else(|_| std::path::PathBuf::from(std::env::var("HOME").unwrap_or_default()).join("src/hearth/helpers/hearth-accounts"));
        let python = std::env::var("ALMANAC_TEST_PYTHON").unwrap_or_else(|_| "python3".into());
        let ok = Command::new(&python).args(["-c", "import dbus, gi"]).stderr(Stdio::null()).status().is_ok_and(|s| s.success());
        if !helper.exists() || !ok {
            eprintln!("skipped: no hearth-accounts helper or Python with dbus-python and pygobject3 (ALMANAC_TEST_PYTHON)");
            return None;
        }
        let dir = std::env::temp_dir().join(format!("almanac-accounts-{name}-{}", std::process::id()));
        let _ = std::fs::remove_dir_all(&dir);
        std::fs::create_dir_all(&dir).unwrap();
        // A bus where nothing can be started (no service folders): no wallet,
        // no desktop service, only the helper started below.
        let conf = dir.join("bus.conf");
        std::fs::write(
            &conf,
            r#"<busconfig><type>session</type><listen>unix:tmpdir=/tmp</listen><policy context="default"><allow send_destination="*" eavesdrop="true"/><allow eavesdrop="true"/><allow own="*"/></policy></busconfig>"#,
        )
        .unwrap();
        let mut daemon = Command::new("dbus-daemon")
            .arg(format!("--config-file={}", conf.display()))
            .args(["--nofork", "--print-address"])
            .stdout(Stdio::piped())
            .spawn()
            .ok()?;
        let mut address = String::new();
        std::io::BufReader::new(daemon.stdout.take().unwrap()).read_line(&mut address).ok()?;
        let address = address.trim().to_string();
        let mut bus = Bus { daemon, service: None, address: address.clone(), dir: dir.clone() };
        let service = Command::new(&python)
            .arg(&helper)
            .arg("serve")
            .env("DBUS_SESSION_BUS_ADDRESS", &address)
            .env("HEARTH_ACCOUNTS_DIR", &dir)
            // (Nothing of the desktop's is reached: no hearth-ipc, no browser.)
            .env("PATH", dir.join("no-bin"))
            .env("XDG_RUNTIME_DIR", &dir)
            .env("HEARTH_ACCOUNTS_BROWSER", "/bin/sh")
            .env("HEARTH_ACCOUNTS_TEST_BASE", refusing_provider())
            .env("XDG_CONFIG_HOME", &dir)
            .spawn()
            .ok()?;
        bus.service = Some(service);
        let c = Client::at(&address).ok()?;
        for _ in 0..100 {
            if c.available() {
                return Some(bus);
            }
            std::thread::sleep(Duration::from_millis(50));
        }
        None
    }

    #[test]
    fn copy_into_service_and_back() {
        let Some(bus) = private_service("copy") else { return };
        let c = Client::at(&bus.address).unwrap();
        assert!(c.available());
        let sec = secrets();
        let get = |k: &str| sec.get(k).cloned();
        let live = vec![password_account(), google_account(), pop_account()];
        let cloud = CloudLocal { dropbox_client: Some(("dbid".into(), "dbsecret".into())), nextcloud_server: "https://nc.example".into(), nextcloud_user: "sam".into(), ..Default::default() };
        let regs = |p: &str| (p == "google").then(|| ("gid".to_string(), "gsecret".to_string()));
        let m = migrate(&c, &live, &get, &|_| String::new(), &cloud, &regs, "my-project");
        assert!(m.failed.is_empty(), "{:?}", m.failed);
        assert_eq!(m.linked.len(), 5);
        // Again: merged, not added twice.
        let again = migrate(&c, &live, &get, &|_| String::new(), &cloud, &regs, "my-project");
        assert_eq!(again.linked, m.linked);
        let list = c.list().unwrap();
        assert_eq!(list.len(), 5, "{list:?}");
        let r = c.registrations().unwrap();
        assert_eq!(r["google"]["client_id"], "gid");
        assert_eq!(r["google"]["project"], "my-project");
        // Secrets went to the service's store (a file here), not the list.
        assert!(!list.iter().any(|a| a.to_string().contains("rt-google") || a.to_string().contains("pw1")));
        let pw_id = &m.linked.iter().find(|(l, _)| l == "acct1").unwrap().1;
        assert_eq!(c.password(pw_id).unwrap(), "pw1");
        assert_eq!(c.password("acct3").unwrap(), "pw3", "Almanac's own id works too");
        let nc = storage_account(&list, "nextcloud").unwrap();
        assert_eq!(c.password(nc["id"].as_str().unwrap()).unwrap(), "nc-app-pw");
        // Almanac's accounts made from the list are the same ones, with the same ids.
        let mut mine: Vec<LiveAccount> = live.clone();
        for a in mine.iter_mut() {
            a.hearth = m.linked.iter().find(|(l, _)| *l == a.id).unwrap().1.clone();
        }
        let p = plan_sync(&mine, &list);
        assert!(p.added.is_empty() && p.gone.is_empty() && p.link.is_empty(), "{p:?}");
        for (a, b) in mine.iter().zip(p.accounts.iter()) {
            assert_eq!(serde_json::to_value(a).unwrap(), serde_json::to_value(b).unwrap());
        }
        // A sign-in the provider ended: SignedOut, shown as Sign In Again, and
        // the service marks the account.
        let t = LiveAccount { client_id: "tid".into(), ..acct("acct4", "test", "sam@test.example") };
        let tsec = HashMap::from([("acct4:refresh".to_string(), "rt-test".to_string())]);
        let tid = c.save(&account_record(&t, &|k: &str| tsec.get(k).cloned(), "")).unwrap();
        let e = token_with(&c, &tid, "mail").err().unwrap();
        assert!(matches!(e, Error::SignedOut(_)), "{e:?}");
        assert!(crate::oauth::is_signed_out(&e.text()), "{}", e.text());
        std::thread::sleep(Duration::from_millis(100));
        let list = c.list().unwrap();
        let mut tl = t.clone();
        tl.hearth = tid.clone();
        let p = plan_sync(&[tl], &list);
        let ta = p.accounts.iter().find(|a| a.id == "acct4").unwrap();
        assert!(crate::oauth::is_signed_out(&ta.last_error), "{ta:?}");
        // Removed in Settings: gone from Almanac's list.
        c.remove(pw_id).unwrap();
        let p = plan_sync(&mine, &c.list().unwrap());
        assert_eq!(p.gone, ["acct1"]);
        assert_eq!(p.added, ["acct4"]);
        assert!(!c.open_settings(""), "no hearth on this bus");
    }

    #[test]
    fn changes_are_heard() {
        let Some(bus) = private_service("watch") else { return };
        let c = Client::at(&bus.address).unwrap();
        let (tx, rx) = std::sync::mpsc::channel();
        let tx = Mutex::new(tx);
        c.watch(move |running| {
            let _ = tx.lock().unwrap().send(running);
        });
        std::thread::sleep(Duration::from_millis(200));
        c.save(&json!({"kind": "mail", "email": "new@example.org", "password": "x"})).unwrap();
        assert_eq!(rx.recv_timeout(Duration::from_secs(10)), Ok(true));
        let list = c.list().unwrap();
        let p = plan_sync(&[], &list);
        assert_eq!(p.added.len(), 1);
        assert!(p.added[0].starts_with(HS_PREFIX));
        assert_eq!(c.password(&p.accounts[0].hearth).unwrap(), "x");
    }
}
