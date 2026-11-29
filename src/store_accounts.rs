//! The Store and Settings › Accounts (hearth's accounts service, see
//! accounts.rs): finding it, copying Almanac's accounts into it once, keeping
//! the account list in step with it, signing in again through it, and the
//! Accounts entry points opening Settings. Every D-Bus call runs on a thread
//! of its own; what comes back is applied on the window's thread.

use super::*;
use crate::accounts::{self, Client, State};
use crate::live::LiveAccount;

/// Almanac's keyring entry (background threads only).
fn own_secret(key: &str) -> Option<String> {
    crate::live::password(key)
}

impl qobject::Store {
    /// Looks for Settings › Accounts (at start). `full`: also copies, syncs
    /// and watches (not for pictures).
    pub(super) fn find_accounts_service(mut self: Pin<&mut Self>, full: bool) {
        if accounts::disabled() {
            accounts::set_state(State::Off);
            return;
        }
        accounts::set_state(State::Checking);
        let thread = self.qt_thread();
        if full && !self.accounts_watching {
            self.as_mut().rust_mut().get_mut().accounts_watching = true;
            let t2 = self.qt_thread();
            std::thread::spawn(move || {
                if let Ok(c) = Client::session() {
                    c.watch(move |_running| {
                        let _ = t2.queue(|store| store.accounts_service_event());
                    });
                }
            });
        }
        std::thread::spawn(move || {
            let on = accounts::detect();
            accounts::set_state(if on { State::On } else { State::Off });
            eprintln!("accounts: Settings › Accounts (hearth-accounts) {}", if on { "found: accounts come from it" } else { "not found: Almanac's own accounts" });
            let _ = thread.queue(move |mut store| {
                store.as_mut().set_accounts_service(on);
                if on && full {
                    store.accounts_service_found();
                }
            });
        });
    }

    /// The accounts changed in Settings, or the service started or stopped.
    fn accounts_service_event(self: Pin<&mut Self>) {
        let was = accounts::is_on();
        let thread = self.qt_thread();
        std::thread::spawn(move || {
            let on = accounts::detect();
            accounts::set_state(if on { State::On } else { State::Off });
            let _ = thread.queue(move |mut store| {
                store.as_mut().set_accounts_service(on);
                if on && !was {
                    store.accounts_service_found();
                } else if on {
                    store.refresh_service_accounts();
                } else {
                    store.changed();
                }
            });
        });
    }

    fn accounts_service_found(self: Pin<&mut Self>) {
        if self.db.hearth_migrated {
            self.refresh_service_accounts();
        } else {
            self.copy_accounts_to_service();
        }
    }

    /// Once, the first time the service is there: Almanac's accounts, cloud
    /// storage sign-ins and app registrations copied into it. Almanac's own
    /// copies stay (going back to a desktop without it keeps working).
    fn copy_accounts_to_service(mut self: Pin<&mut Self>) {
        if self.accounts_copying {
            return;
        }
        self.as_mut().rust_mut().get_mut().accounts_copying = true;
        // (Ones linked already, by an earlier try that half worked, aren't copied again.)
        let live: Vec<LiveAccount> = self.db.live.iter().filter(|a| a.hearth.is_empty()).cloned().collect();
        let s = &self.db.settings;
        let cloud = accounts::CloudLocal {
            dropbox_client: crate::oauth::builtin_client(crate::oauth::DROPBOX),
            box_client: crate::oauth::builtin_client(crate::oauth::BOX),
            nextcloud_server: s.cloud_nextcloud_server.clone(),
            nextcloud_user: s.cloud_nextcloud_user.clone(),
        };
        let thread = self.qt_thread();
        std::thread::spawn(move || {
            let result = Client::session().map(|c| {
                accounts::migrate(
                    &c,
                    &live,
                    &own_secret,
                    &|id| crate::oauth::load_extra(&format!("{id}:drive")),
                    &cloud,
                    &crate::oauth::builtin_client,
                    &crate::oauth::load_extra("google_project"),
                )
            });
            let _ = thread.queue(move |mut store| {
                store.as_mut().rust_mut().get_mut().accounts_copying = false;
                let done = match result {
                    Ok(d) => d,
                    Err(e) => {
                        eprintln!("accounts: copy not done: {}", e.text());
                        return;
                    }
                };
                for (local, sid) in &done.linked {
                    if let Some(a) = store.db.live_account(local).cloned() {
                        let mut a = a;
                        a.hearth = sid.clone();
                        store.as_mut().db_mut().upsert_live(a);
                    }
                }
                eprintln!("accounts: copied {} to Settings › Accounts{}", done.linked.len(),
                          if done.failed.is_empty() { String::new() } else { format!("; not copied (tried again next start): {}", done.failed.join("; ")) });
                if done.failed.is_empty() {
                    store.as_mut().db_mut().hearth_migrated = true;
                } else {
                    store.as_mut().set_status_text(QString::from(
                        format!("Some accounts couldn't be copied to Settings › Accounts (tried again next start): {}", done.failed.join("; ")).as_str(),
                    ));
                }
                store.as_mut().changed();
                store.refresh_service_accounts();
            });
        });
    }

    /// Reads the service's accounts and brings Almanac's in step.
    pub(super) fn refresh_service_accounts(mut self: Pin<&mut Self>) {
        if self.accounts_copying {
            return;
        }
        if self.accounts_reading {
            self.as_mut().rust_mut().get_mut().accounts_read_again = true;
            return;
        }
        self.as_mut().rust_mut().get_mut().accounts_reading = true;
        let thread = self.qt_thread();
        std::thread::spawn(move || {
            let list = Client::session().and_then(|c| c.list());
            let _ = thread.queue(move |mut store| {
                store.as_mut().rust_mut().get_mut().accounts_reading = false;
                match list {
                    Ok(list) => store.as_mut().apply_service_accounts(list),
                    Err(e) => eprintln!("accounts: couldn't read Settings › Accounts: {}", e.text()),
                }
                if store.accounts_read_again {
                    store.as_mut().rust_mut().get_mut().accounts_read_again = false;
                    store.refresh_service_accounts();
                }
            });
        });
    }

    fn apply_service_accounts(mut self: Pin<&mut Self>, list: Vec<Value>) {
        let plan = accounts::plan_sync(&self.db.live, &list);
        self.as_mut().rust_mut().get_mut().service_list = list;
        let mut changed = false;
        let mut start: Vec<LiveAccount> = Vec::new();
        for a in plan.accounts {
            let same = self.db.live_account(&a.id).is_some_and(|w| serde_json::to_value(w).ok() == serde_json::to_value(&a).ok());
            if same {
                continue;
            }
            if plan.added.contains(&a.id) || plan.retry.contains(&a.id) {
                start.push(a.clone());
            }
            self.as_mut().db_mut().upsert_live(a);
            changed = true;
        }
        if !plan.retry.is_empty() {
            accounts::forget_tokens();
        }
        // Almanac's own account found in Settings too: the service told its id here.
        if !plan.link.is_empty() {
            let link = plan.link.clone();
            std::thread::spawn(move || {
                if let Ok(c) = Client::session() {
                    for (sid, local) in link {
                        let _ = c.save(&json!({"id": sid, "app_ids": {"almanac": local}}));
                    }
                }
            });
        }
        // Removed in Settings: asked (once a run) whether to remove its mail too.
        let asked = self.accounts_asked.clone();
        let gone: Vec<Value> = plan
            .gone
            .iter()
            .filter(|id| !asked.contains(id))
            .filter_map(|id| self.db.live_account(id).map(|a| json!({"id": a.id, "name": a.name, "email": a.email})))
            .collect();
        let gone_text = QString::from(Value::Array(gone).to_string().as_str());
        if gone_text != *self.accounts_gone() {
            self.as_mut().set_accounts_gone(gone_text);
        }
        if changed {
            self.as_mut().changed();
        }
        for a in start.iter().filter(|a| !a.imap_host.is_empty() && !a.is_pop() && !a.is_ews()) {
            let thread = self.qt_thread();
            let id = a.id.clone();
            crate::live::watch_inbox(a.clone(), move |arrived| {
                let id = id.clone();
                let _ = thread.queue(move |mut store| {
                    if arrived {
                        store.as_mut().refresh_all();
                    } else {
                        store.as_mut().inbox_changed(&id);
                    }
                });
            });
        }
        if !start.is_empty() && self.persist {
            self.start_jobs(vec![], start);
        }
    }

    /// An account removed in Settings › Accounts: `remove` takes it out of
    /// Almanac with what was downloaded for it (as Remove Account does);
    /// otherwise it stays as Almanac's own account.
    pub(super) fn forget_gone_account(mut self: Pin<&mut Self>, id: &QString, remove: bool) {
        let id = id.to_string();
        self.as_mut().rust_mut().get_mut().accounts_asked.push(id.clone());
        if remove {
            crate::live::forget_password(&id);
            self.as_mut().db_mut().remove_live(&id);
        } else if let Some(mut a) = self.db.live_account(&id).cloned() {
            a.hearth.clear();
            a.last_error = "Removed in Settings › Accounts: kept here as Almanac's own account.".into();
            self.as_mut().db_mut().upsert_live(a);
        }
        let left: Vec<Value> = serde_json::from_str::<Value>(&self.accounts_gone().to_string())
            .ok()
            .and_then(|v| v.as_array().cloned())
            .unwrap_or_default()
            .into_iter()
            .filter(|g| g.get("id").and_then(Value::as_str) != Some(id.as_str()))
            .collect();
        self.as_mut().set_accounts_gone(QString::from(Value::Array(left).to_string().as_str()));
        self.changed();
    }

    /// The Accounts entry points: Settings › Accounts when it's there (at the
    /// account, for "account:<id>"), else (or when Settings can't open)
    /// Almanac's own Accounts dialog, told `mode` through accountsFallback.
    pub(super) fn open_accounts(mut self: Pin<&mut Self>, mode: &QString) {
        let mode = mode.to_string();
        if !accounts::is_on() {
            self.as_mut().ask_accounts_dialog(mode);
            return;
        }
        // Where Settings opens: an account (its id there), "add" (Add Account…),
        // "mail:<provider>" (a mail provider's form), or its Accounts page.
        let at = if let Some(id) = mode.strip_prefix("account:") {
            self.db.live_account(id).map(|a| a.hearth.clone()).unwrap_or_default()
        } else if let Some(p) = mode.strip_prefix("mail:").filter(|p| !["google", "microsoft", "yahoo", "aol"].contains(p)) {
            format!("mail:{p}")
        } else if mode.is_empty() {
            String::new()
        } else {
            "add".to_string()
        };
        let thread = self.qt_thread();
        std::thread::spawn(move || {
            let opened = Client::session().map(|c| c.open_settings(&at)).unwrap_or(false);
            if !opened {
                let _ = thread.queue(move |store| store.ask_accounts_dialog(mode));
            }
        });
    }

    fn ask_accounts_dialog(mut self: Pin<&mut Self>, mode: String) {
        let n = self.accounts_asks + 1;
        self.as_mut().rust_mut().get_mut().accounts_asks = n;
        self.as_mut().set_accounts_fallback(QString::from(format!("{mode}\n{n}").as_str()));
    }

    /// Sign In Again for an account from Settings › Accounts: the service's
    /// own sign-in (the account syncs again by itself once it's done). False
    /// for Almanac's own accounts (its own sign-in is used).
    pub(super) fn sign_in_again(mut self: Pin<&mut Self>, id: &QString) -> bool {
        let Some(a) = self.db.live_account(&id.to_string()).cloned() else { return false };
        if a.hearth.is_empty() || !accounts::is_on() || a.provider.is_empty() {
            return false;
        }
        self.as_mut().set_signing_in(QString::from(a.provider.as_str()));
        self.as_mut().set_status_text(QString::from("Opening the sign-in page in your browser…"));
        let thread = self.qt_thread();
        std::thread::spawn(move || {
            let c = Client::session();
            let r = c.clone().and_then(|c| c.sign_in(&a.provider, &a.hearth));
            let result = match r {
                Ok(v) if v.get("ok").and_then(Value::as_bool) == Some(true) => Ok(v.get("email").and_then(Value::as_str).unwrap_or(&a.email).to_string()),
                Ok(v) if v.get("cancelled").and_then(Value::as_bool) == Some(true) => Err(String::new()),
                Ok(v) => Err(v.get("error").and_then(Value::as_str).unwrap_or("Sign-in failed.").to_string()),
                Err(e) => Err(e.text()),
            };
            // (Can't sign in here, e.g. no app registration: Settings can.)
            if matches!(&result, Err(e) if !e.is_empty()) {
                if let Ok(c) = c {
                    c.open_settings(&a.hearth);
                }
            }
            let _ = thread.queue(move |mut store| {
                store.as_mut().set_signing_in(QString::default());
                match result {
                    Ok(email) => store.as_mut().set_status_text(QString::from(format!("Signed in again as {email}. Getting mail, calendars and contacts…").as_str())),
                    Err(e) if e.is_empty() => {}
                    Err(e) => store.as_mut().set_status_text(QString::from(e.as_str())),
                }
                store.refresh_service_accounts();
            });
        });
        true
    }

    /// An account added or changed in Almanac's own dialog while the
    /// service is there: saved there too (`secret`: its password or refresh
    /// token, if new), and linked.
    pub(super) fn push_to_service(self: Pin<&mut Self>, a: LiveAccount, secret: Option<String>) {
        if !accounts::is_on() || !self.persist {
            return;
        }
        let key_ok = |k: &str| if a.provider.is_empty() { k == a.id } else { k == format!("{}:refresh", a.id) };
        let mut rec = accounts::account_record(&a, &|k| if key_ok(k) { secret.clone() } else { None }, "");
        // A change to a signed-in account: its sign-in stays as it is.
        if !a.provider.is_empty() && secret.is_none() {
            if let Some(m) = rec.as_object_mut() {
                m.remove("grants");
            }
        }
        let thread = self.qt_thread();
        let id = a.id.clone();
        std::thread::spawn(move || {
            let r = Client::session().and_then(|c| c.save(&rec));
            let _ = thread.queue(move |mut store| match r {
                Ok(sid) => {
                    if let Some(mut a) = store.db.live_account(&id).cloned() {
                        if a.hearth != sid {
                            a.hearth = sid;
                            store.as_mut().db_mut().upsert_live(a);
                            store.as_mut().changed();
                        }
                    }
                }
                Err(e) => store.as_mut().set_status_text(QString::from(format!("Not saved in Settings › Accounts: {}", e.text()).as_str())),
            });
        });
    }

    /// Removed in Almanac's own dialog while the service is there: removed there too.
    pub(super) fn remove_from_service(&self, id: &str) {
        let Some(a) = self.db.live_account(id) else { return };
        if a.hearth.is_empty() || !accounts::is_on() {
            return;
        }
        let sid = a.hearth.clone();
        std::thread::spawn(move || {
            if let Ok(c) = Client::session() {
                let _ = c.remove(&sid);
            }
        });
    }

    /// The service's cloud storage account of `kind`, if it has one.
    pub(super) fn service_storage(&self, kind: &str) -> Option<Value> {
        if !accounts::is_on() {
            return None;
        }
        accounts::storage_account(&self.service_list, kind).cloned()
    }

    /// Connects cloud storage through the service's sign-in (Nextcloud: `server`).
    pub(super) fn cloud_connect_service(&self, provider: String, server: String) {
        let thread = self.qt_thread();
        std::thread::spawn(move || {
            let name = match provider.as_str() { "dropbox" => "Dropbox", "box" => "Box", _ => "Nextcloud" };
            let id = if provider == "nextcloud" { server } else { String::new() };
            let r = Client::session().and_then(|c| c.sign_in(&provider, &id));
            let _ = thread.queue(move |mut store| {
                match r {
                    Ok(v) if v.get("ok").and_then(Value::as_bool) == Some(true) => {
                        store.as_mut().db_mut().settings.cloud_store = provider.clone();
                        store.as_mut().set_status_text(QString::from(format!("Connected to {name}: big attachments go there now.").as_str()));
                    }
                    Ok(v) if v.get("cancelled").and_then(Value::as_bool) == Some(true) => {}
                    Ok(v) => store.as_mut().set_status_text(QString::from(format!("{name}: {}", v.get("error").and_then(Value::as_str).unwrap_or("sign-in failed")).as_str())),
                    Err(e) => store.as_mut().set_status_text(QString::from(format!("{name}: {}", e.text()).as_str())),
                }
                store.as_mut().changed();
                store.refresh_service_accounts();
            });
        });
    }
}
