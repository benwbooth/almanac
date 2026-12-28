// Almanac embedded Chromium (CEF) message renderer.
// Uses the CEF C API directly and loads libcef at runtime from the benOS store,
// so the application has no link-time dependency on Chromium and starts no
// browser process until a message body actually needs to be rendered.
#ifndef CEF_API_VERSION
#define CEF_API_VERSION 15800
#endif

#include "cef_include/cef_api_hash.h"
#include "cef_include/capi/cef_app_capi.h"
#include "cef_include/capi/cef_browser_capi.h"
#include "cef_include/capi/cef_browser_process_handler_capi.h"
#include "cef_include/capi/cef_client_capi.h"
#include "cef_include/capi/cef_command_line_capi.h"
#include "cef_include/capi/cef_display_handler_capi.h"
#include "cef_include/capi/cef_frame_capi.h"
#include "cef_include/capi/cef_life_span_handler_capi.h"
#include "cef_include/capi/cef_load_handler_capi.h"
#include "cef_include/capi/cef_render_handler_capi.h"
#include "cef_include/capi/cef_request_capi.h"
#include "cef_include/capi/cef_resource_handler_capi.h"
#include "cef_include/capi/cef_response_capi.h"
#include "cef_include/capi/cef_scheme_capi.h"
#include "cef_include/capi/cef_task_capi.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <functional>
#include <dirent.h>
#include <dlfcn.h>
#include <memory>
#include <mutex>
#include <string>
#include <sys/stat.h>
#include <unistd.h>
#include <unordered_map>
#include <vector>

namespace {

// ---------------------------------------------------------------------------
// Small string helpers (UTF-8 <-> UTF-16)

std::u16string U16(const std::string& s) {
    std::u16string out;
    out.reserve(s.size());
    for (size_t i = 0; i < s.size();) {
        unsigned char c = (unsigned char)s[i];
        uint32_t cp = 0;
        size_t n = 1;
        if (c < 0x80) { cp = c; n = 1; }
        else if ((c & 0xE0) == 0xC0) { cp = c & 0x1F; n = 2; }
        else if ((c & 0xF0) == 0xE0) { cp = c & 0x0F; n = 3; }
        else { cp = c & 0x07; n = 4; }
        for (size_t k = 1; k < n && i + k < s.size(); ++k)
            cp = (cp << 6) | ((unsigned char)s[i + k] & 0x3F);
        if (cp >= 0x10000) {
            cp -= 0x10000;
            out.push_back((char16_t)(0xD800 + (cp >> 10)));
            out.push_back((char16_t)(0xDC00 + (cp & 0x3FF)));
        } else {
            out.push_back((char16_t)cp);
        }
        i += n;
    }
    return out;
}

std::string U8(const cef_string_t* s) {
    std::string out;
    if (!s || !s->str) return out;
    out.reserve(s->length);
    for (size_t i = 0; i < s->length; ++i) {
        uint32_t cp = s->str[i];
        if (cp >= 0xD800 && cp <= 0xDBFF && i + 1 < s->length) {
            uint32_t lo = s->str[i + 1];
            if (lo >= 0xDC00 && lo <= 0xDFFF) {
                cp = 0x10000 + ((cp - 0xD800) << 10) + (lo - 0xDC00);
                ++i;
            }
        }
        if (cp < 0x80) {
            out.push_back((char)cp);
        } else if (cp < 0x800) {
            out.push_back((char)(0xC0 | (cp >> 6)));
            out.push_back((char)(0x80 | (cp & 0x3F)));
        } else if (cp < 0x10000) {
            out.push_back((char)(0xE0 | (cp >> 12)));
            out.push_back((char)(0x80 | ((cp >> 6) & 0x3F)));
            out.push_back((char)(0x80 | (cp & 0x3F)));
        } else {
            out.push_back((char)(0xF0 | (cp >> 18)));
            out.push_back((char)(0x80 | ((cp >> 12) & 0x3F)));
            out.push_back((char)(0x80 | ((cp >> 6) & 0x3F)));
            out.push_back((char)(0x80 | (cp & 0x3F)));
        }
    }
    return out;
}

cef_string_t CS(const std::u16string& s) {
    cef_string_t r;
    std::memset(&r, 0, sizeof(r));
    r.str = (char16_t*)s.data();
    r.length = s.size();
    return r;
}

std::string PercentDecode(const std::string& s) {
    std::string out;
    out.reserve(s.size());
    for (size_t i = 0; i < s.size(); ++i) {
        if (s[i] == '%' && i + 2 < s.size()) {
            auto nib = [](char c) -> int {
                if (c >= '0' && c <= '9') return c - '0';
                if (c >= 'a' && c <= 'f') return c - 'a' + 10;
                if (c >= 'A' && c <= 'F') return c - 'A' + 10;
                return -1;
            };
            int hi = nib(s[i + 1]), lo = nib(s[i + 2]);
            if (hi >= 0 && lo >= 0) {
                out.push_back((char)((hi << 4) | lo));
                i += 2;
                continue;
            }
        }
        out.push_back(s[i]);
    }
    return out;
}

int64_t NowMs() {
    using namespace std::chrono;
    return (int64_t)duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count();
}

// ---------------------------------------------------------------------------
// CEF global functions loaded at runtime

using fn_api_hash_t = const char* (*)(int, int);
using fn_execute_process_t = int (*)(const cef_main_args_t*, cef_app_t*, void*);
using fn_initialize_t = int (*)(const cef_main_args_t*, const cef_settings_t*, cef_app_t*, void*);
using fn_create_browser_t = int (*)(const cef_window_info_t*, cef_client_t*, const cef_string_t*,
                                    const cef_browser_settings_t*, cef_dictionary_value_t*, cef_request_context_t*);
using fn_register_scheme_t = int (*)(const cef_string_t*, const cef_string_t*, cef_scheme_handler_factory_t*);
using fn_string_free_t = void (*)(cef_string_t*);
using fn_get_browser_by_id_t = cef_browser_t* (*)(int);

void* g_cef_handle = nullptr;
fn_api_hash_t g_api_hash = nullptr;
fn_execute_process_t g_execute_process = nullptr;
fn_initialize_t g_initialize = nullptr;
fn_create_browser_t g_create_browser = nullptr;
fn_register_scheme_t g_register_scheme = nullptr;
fn_string_free_t g_string_free = nullptr;
fn_get_browser_by_id_t g_get_browser_by_id = nullptr;

// main args built from /proc/self/cmdline
bool g_args_loaded = false;
std::vector<std::string> g_arg_storage;
std::vector<char*> g_arg_ptrs;
cef_main_args_t g_main_args{};

void LoadArgs() {
    if (g_args_loaded) return;
    g_args_loaded = true;
    std::string raw;
    FILE* f = fopen("/proc/self/cmdline", "rb");
    if (f) {
        char buf[4096];
        size_t n;
        while ((n = fread(buf, 1, sizeof(buf), f)) > 0) raw.append(buf, n);
        fclose(f);
    }
    if (raw.empty()) {
        g_arg_storage.push_back("almanac");
    } else {
        size_t i = 0;
        while (i < raw.size()) {
            size_t j = raw.find('\0', i);
            if (j == std::string::npos) j = raw.size();
            if (j > i) g_arg_storage.emplace_back(raw.data() + i, j - i);
            i = j + 1;
        }
        if (g_arg_storage.empty()) g_arg_storage.push_back("almanac");
    }
    g_arg_ptrs.reserve(g_arg_storage.size() + 1);
    for (auto& s : g_arg_storage) g_arg_ptrs.push_back(&s[0]);
    g_arg_ptrs.push_back(nullptr);
    g_main_args.argc = (int)g_arg_storage.size();
    g_main_args.argv = g_arg_ptrs.data();
}

bool IsCefSubprocess() {
    LoadArgs();
    for (int i = 1; i < g_main_args.argc; ++i) {
        if (std::strncmp(g_main_args.argv[i], "--type=", 7) == 0) return true;
    }
    return false;
}

bool FileExists(const std::string& p) {
    struct stat st;
    return stat(p.c_str(), &st) == 0 && S_ISREG(st.st_mode);
}

std::string FindCefLib() {
    const char* env_lib = getenv("ALMANAC_CEF_LIB");
    if (env_lib && *env_lib && FileExists(env_lib)) return env_lib;
    const char* env_dir = getenv("BEN_CEF_DIR");
    if (env_dir && *env_dir) {
        std::string d = env_dir;
        for (const char* sub : {"/lib/libcef.so", "/libcef.so", "/Release/libcef.so"}) {
            std::string cand = d + sub;
            if (FileExists(cand)) return cand;
        }
    }
    // Prefer a self-contained runtime package in /ben/store.
    std::string best;
    DIR* dir = opendir("/ben/store");
    if (dir) {
        while (dirent* de = readdir(dir)) {
            std::string name = de->d_name;
            if (name == "." || name == "..") continue;
            if (name.rfind("cef-runtime-", 0) != 0) continue;
            std::string cand = "/ben/store/" + name + "/lib/libcef.so";
            if (FileExists(cand) && cand > best) best = cand;
        }
        closedir(dir);
    }
    return best;
}

bool LoadCef() {
    if (g_cef_handle) return true;
    const char* dis = getenv("ALMANAC_CEF_DISABLE");
    if (dis && *dis && dis[0] != '0') return false;
    std::string lib = FindCefLib();
    if (lib.empty()) return false;
    void* h = dlopen(lib.c_str(), RTLD_NOW | RTLD_GLOBAL);
    if (!h) return false;
    g_cef_handle = h;
    g_api_hash = (fn_api_hash_t)dlsym(h, "cef_api_hash");
    g_execute_process = (fn_execute_process_t)dlsym(h, "cef_execute_process");
    g_initialize = (fn_initialize_t)dlsym(h, "cef_initialize");
    g_create_browser = (fn_create_browser_t)dlsym(h, "cef_browser_host_create_browser");
    g_register_scheme = (fn_register_scheme_t)dlsym(h, "cef_register_scheme_handler_factory");
    g_string_free = (fn_string_free_t)dlsym(h, "cef_string_userfree_utf16_free");
    g_get_browser_by_id = (fn_get_browser_by_id_t)dlsym(h, "cef_browser_host_get_browser_by_identifier");
    if (!g_api_hash || !g_execute_process || !g_initialize || !g_create_browser ||
        !g_register_scheme || !g_string_free || !g_get_browser_by_id) {
        dlclose(h);
        g_cef_handle = nullptr;
        g_api_hash = nullptr;
        g_execute_process = nullptr;
        g_initialize = nullptr;
        g_create_browser = nullptr;
        g_register_scheme = nullptr;
        g_string_free = nullptr;
        g_get_browser_by_id = nullptr;
        return false;
    }
    g_api_hash(CEF_API_VERSION, 0);
    return true;
}

// ---------------------------------------------------------------------------
// Refcounted handler base helpers

template <typename T>
void CEF_CALLBACK RcAdd(cef_base_ref_counted_t* b) {
    reinterpret_cast<T*>(b)->refs.fetch_add(1, std::memory_order_relaxed);
}
template <typename T>
int CEF_CALLBACK RcRelease(cef_base_ref_counted_t* b) {
    T* t = reinterpret_cast<T*>(b);
    if (t->refs.fetch_sub(1, std::memory_order_acq_rel) == 1) {
        delete t;
        return 1;
    }
    return 0;
}
template <typename T>
int CEF_CALLBACK RcOne(cef_base_ref_counted_t* b) {
    return reinterpret_cast<T*>(b)->refs.load(std::memory_order_relaxed) == 1;
}
template <typename T>
int CEF_CALLBACK RcAtLeastOne(cef_base_ref_counted_t* b) {
    return reinterpret_cast<T*>(b)->refs.load(std::memory_order_relaxed) >= 1;
}
template <typename T>
void InitBase(cef_base_ref_counted_t& base, size_t sz) {
    base.size = sz;
    base.add_ref = &RcAdd<T>;
    base.release = &RcRelease<T>;
    base.has_one_ref = &RcOne<T>;
    base.has_at_least_one_ref = &RcAtLeastOne<T>;
}

// ---------------------------------------------------------------------------
// App + browser process handler

struct AppCtx;
struct BphCtx {
    cef_browser_process_handler_t h;
    std::atomic<int> refs{1};
    AppCtx* app = nullptr;
};
struct AppCtx {
    cef_app_t h;
    std::atomic<int> refs{1};
    BphCtx* bph = nullptr;
};

AppCtx* g_app = nullptr;
BphCtx* g_bph = nullptr;

void CEF_CALLBACK AppBeforeCommandLine(cef_app_t*, const cef_string_t* process_type, cef_command_line_t* cmd) {
    std::string pt = process_type ? U8(process_type) : "";
    if (!pt.empty()) return;
    auto add_switch = [&](const char* name) {
        std::u16string u = U16(name);
        cef_string_t cs = CS(u);
        cmd->append_switch(cmd, &cs);
    };
    add_switch("disable-gpu");
    add_switch("disable-gpu-compositing");
    add_switch("disable-dev-shm-usage");
    add_switch("disable-background-networking");
    add_switch("disable-component-update");
    add_switch("disable-default-apps");
    add_switch("disable-extensions");
    add_switch("disable-sync");
    add_switch("no-first-run");
}

void CEF_CALLBACK AppRegisterSchemes(cef_app_t*, cef_scheme_registrar_t* registrar) {
    std::u16string scheme = U16("almanacmsg");
    cef_string_t cs = CS(scheme);
    registrar->add_custom_scheme(registrar, &cs, CEF_SCHEME_OPTION_STANDARD | CEF_SCHEME_OPTION_SECURE);
}

cef_browser_process_handler_t* CEF_CALLBACK AppGetBph(cef_app_t* a) {
    AppCtx* app = reinterpret_cast<AppCtx*>(a);
    if (!app->bph) return nullptr;
    app->bph->h.base.add_ref(&app->bph->h.base);
    return &app->bph->h;
}

void CEF_CALLBACK BphContextInitialized(cef_browser_process_handler_t*) {}

void EnsureApp() {
    if (g_app) return;
    g_app = new AppCtx();
    std::memset(&g_app->h, 0, sizeof(cef_app_t));
    g_app->refs.store(1000000);
    InitBase<AppCtx>(g_app->h.base, sizeof(cef_app_t));
    g_app->h.on_before_command_line_processing = &AppBeforeCommandLine;
    g_app->h.on_register_custom_schemes = &AppRegisterSchemes;
    g_app->h.get_browser_process_handler = &AppGetBph;
    g_bph = new BphCtx();
    std::memset(&g_bph->h, 0, sizeof(cef_browser_process_handler_t));
    g_bph->refs.store(1);
    InitBase<BphCtx>(g_bph->h.base, sizeof(cef_browser_process_handler_t));
    g_bph->h.on_context_initialized = &BphContextInitialized;
    g_bph->app = g_app;
    g_app->bph = g_bph;
}

// ---------------------------------------------------------------------------
// Renderer state

struct LinkRect {
    int x = 0, y = 0, w = 0, h = 0;
    std::string href;
};

struct BrowserClient;

struct Entry {
    int64_t id = 0;
    uint64_t key = 0;
    uint64_t base_key = 0;
    int width = 600;
    int scale = 1;
    int64_t bg_argb = 0xffffffffLL;
    std::shared_ptr<std::string> html;
    uint64_t frame = 0;

    enum State { QUEUED, LOADING, READY, FAILED } state = QUEUED;
    int target_h = 0;       // 0 until metrics arrive
    bool has_metrics = false;
    bool resize_sent = false;
    std::vector<LinkRect> metric_links;

    // Paint accumulator (BGRA).
    std::vector<uint8_t> paint_bgra;
    int paint_w = 0, paint_h = 0;
    int target_paints = 0;
    int64_t first_target_paint_ms = 0;

    // Final snapshot (CEF native BGRA pixel order, ARGB packed on LE).
    int snap_w = 0, snap_h = 0;
    std::vector<uint8_t> snap_bgra;
    std::vector<LinkRect> links;

    int browser_id = 0;
    bool browser_alive = false;
    bool browser_closed = false;
    bool closing = false;
    bool started = false;
    int64_t started_ms = 0;

    int image_slot = -1;
    bool image_registered = false;

    BrowserClient* client = nullptr;
    ~Entry();
};

std::mutex g_mu;
std::unordered_map<int64_t, std::unique_ptr<Entry>> g_entries;
std::unordered_map<uint64_t, int64_t> g_keys;
std::deque<int64_t> g_queue;
int64_t g_next_id = 1;
int64_t g_active_browsers = 0;
constexpr int MAX_ACTIVE_BROWSERS = 2;
constexpr size_t MAX_CACHE_BYTES = 32u * 1024u * 1024u;
constexpr size_t MAX_CACHE_ENTRIES = 48;
constexpr int WEB_IMAGE_SLOTS = 8;
int g_slot_owner[WEB_IMAGE_SLOTS] = {0};
int g_next_image_slot = 0;
size_t g_cache_bytes = 0;
std::atomic<uint64_t> g_revision{0};
uint64_t g_frame = 0;
bool g_cef_ready = false;
bool g_cef_failed = false;

uint64_t HashRenderBase(const char* html, size_t len, int64_t bg) {
    uint64_t h = 1469598103934665603ull;
    auto mix = [&](uint8_t b) { h ^= b; h *= 1099511628211ull; };
    for (int i = 0; i < 8; ++i) mix((uint8_t)((bg >> (i * 8)) & 255));
    for (size_t i = 0; i < len; ++i) mix((uint8_t)html[i]);
    h ^= h >> 33;
    h *= 0xff51afd7ed558ccdull;
    h ^= h >> 33;
    h *= 0xc4ceb9fe1a85ec53ull;
    h ^= h >> 33;
    return h;
}

uint64_t HashRenderKey(uint64_t base, int width, int scale) {
    uint64_t h = base ^ ((uint64_t)(unsigned)width * 0x9e3779b97f4a7c15ull) ^ ((uint64_t)(unsigned)scale * 0x517cc1b727220a95ull);
    h ^= h >> 33;
    h *= 0xff51afd7ed558ccdull;
    h ^= h >> 33;
    h *= 0xc4ceb9fe1a85ec53ull;
    h ^= h >> 33;
    return h;
}

// Clear cached render entries that were not used by the current frame when
// the cache exceeds its entry or byte budget.
void EvictLocked() {
    if (g_entries.size() <= MAX_CACHE_ENTRIES && g_cache_bytes <= MAX_CACHE_BYTES) return;
    std::vector<int64_t> victims;
    for (auto& kv : g_entries) {
        Entry* e = kv.second.get();
        if (e->frame < g_frame && (e->state == Entry::READY || e->state == Entry::FAILED) &&
            !e->browser_alive && e->browser_id == 0) {
            victims.push_back(e->id);
        }
    }
    std::sort(victims.begin(), victims.end(), [](int64_t a, int64_t b) { return a < b; });
    for (int64_t id : victims) {
        auto it = g_entries.find(id);
        if (it == g_entries.end()) continue;
        Entry* e = it->second.get();
        g_cache_bytes -= e->snap_bgra.size();
        if (e->image_slot >= 0 && e->image_slot < WEB_IMAGE_SLOTS && g_slot_owner[e->image_slot] == e->id)
            g_slot_owner[e->image_slot] = 0;
        g_keys.erase(e->key);
        g_entries.erase(it);
        if (g_entries.size() <= MAX_CACHE_ENTRIES && g_cache_bytes <= MAX_CACHE_BYTES) break;
    }
}

// ---------------------------------------------------------------------------
// Per-browser CEF handlers

struct BrowserClient;
struct RenderH {
    cef_render_handler_t h;
    std::atomic<int> refs{1};
    BrowserClient* owner = nullptr;
};
struct DisplayH {
    cef_display_handler_t h;
    std::atomic<int> refs{1};
    BrowserClient* owner = nullptr;
};
struct LifeH {
    cef_life_span_handler_t h;
    std::atomic<int> refs{1};
    BrowserClient* owner = nullptr;
};
struct LoadH {
    cef_load_handler_t h;
    std::atomic<int> refs{1};
    BrowserClient* owner = nullptr;
};
struct BrowserClient {
    cef_client_t h;
    std::atomic<int> refs{1};
    int64_t entry_id = 0;
    RenderH* render = nullptr;
    DisplayH* display = nullptr;
    LifeH* life = nullptr;
    LoadH* load = nullptr;
    ~BrowserClient() {
        if (render) render->h.base.release(&render->h.base);
        if (display) display->h.base.release(&display->h.base);
        if (life) life->h.base.release(&life->h.base);
        if (load) load->h.base.release(&load->h.base);
    }
};

Entry::~Entry() {
    if (client) {
        client->h.base.release(&client->h.base);
        client = nullptr;
    }
}

Entry* FindEntryLocked(int64_t id) {
    auto it = g_entries.find(id);
    return it == g_entries.end() ? nullptr : it->second.get();
}

std::string MeasureScript() {
    return
        "(function(){try{"
        "var b=document.body;var h=0;"
        "if(b){var r=b.getBoundingClientRect();h=Math.ceil(r.height);if(b.scrollHeight>h)h=b.scrollHeight;}"
        "if(h<1)h=1;"
        "var out=[];var as=document.querySelectorAll('a[href]');"
        "for(var i=0;i<as.length&&out.length<256;i++){"
        "var a=as[i],q=a.getBoundingClientRect();"
        "if(q.width>1&&q.height>1){"
        "var href=a.getAttribute('href')||'';"
        "out.push(Math.round(q.left)+','+Math.round(q.top+window.scrollY)+','+Math.round(q.width)+','+Math.round(q.height)+','+encodeURIComponent(href));"
        "}}"
        "document.title='ALM|'+h+'|'+out.join('|');"
        "}catch(e){document.title='ALMERR|'+e;}})();";
}

void ParseMetricTitle(Entry* e, const std::string& t) {
    if (t.rfind("ALMERR|", 0) == 0) {
        e->state = Entry::FAILED;
        e->html.reset();
        g_revision.fetch_add(1);
        return;
    }
    if (t.rfind("ALM|", 0) != 0) return;
    size_t p = t.find('|', 4);
    if (p == std::string::npos) return;
    int h = std::atoi(t.substr(4, p - 4).c_str());
    int sc = e->scale > 0 ? e->scale : 1;
    int max_h = 8000 / sc;
    if (h < 1) h = 1;
    if (h > max_h) h = max_h;
    std::vector<LinkRect> links;
    size_t pos = p + 1;
    while (pos < t.size() && links.size() < 256) {
        size_t next = t.find('|', pos);
        if (next == std::string::npos) next = t.size();
        std::string item = t.substr(pos, next - pos);
        pos = next + 1;
        if (item.empty()) continue;
        // x,y,w,h,encoded_href
        size_t c1 = item.find(','); if (c1 == std::string::npos) continue;
        size_t c2 = item.find(',', c1 + 1); if (c2 == std::string::npos) continue;
        size_t c3 = item.find(',', c2 + 1); if (c3 == std::string::npos) continue;
        size_t c4 = item.find(',', c3 + 1); if (c4 == std::string::npos) continue;
        LinkRect lr;
        lr.x = std::atoi(item.substr(0, c1).c_str());
        lr.y = std::atoi(item.substr(c1 + 1, c2 - c1 - 1).c_str());
        lr.w = std::atoi(item.substr(c2 + 1, c3 - c2 - 1).c_str());
        lr.h = std::atoi(item.substr(c3 + 1, c4 - c3 - 1).c_str());
        lr.href = PercentDecode(item.substr(c4 + 1));
        if (!lr.href.empty()) links.push_back(std::move(lr));
    }
    e->target_h = h;
    e->metric_links = std::move(links);
    e->has_metrics = true;
}

void CEF_CALLBACK RhGetViewRect(cef_render_handler_t* self, cef_browser_t*, cef_rect_t* r) {
    int w = 600, h = 240;
    {
        std::lock_guard<std::mutex> lk(g_mu);
        BrowserClient* c = reinterpret_cast<RenderH*>(self)->owner;
        Entry* e = c ? FindEntryLocked(c->entry_id) : nullptr;
        if (e) {
            w = e->width;
            h = e->target_h > 0 ? e->target_h : 240;
        }
    }
    r->x = 0;
    r->y = 0;
    r->width = w > 0 ? w : 1;
    r->height = h > 0 ? h : 1;
}

int CEF_CALLBACK RhGetScreenInfo(cef_render_handler_t* self, cef_browser_t*, cef_screen_info_t* si) {
    int w = 600, h = 240, sc = 1;
    {
        std::lock_guard<std::mutex> lk(g_mu);
        BrowserClient* c = reinterpret_cast<RenderH*>(self)->owner;
        Entry* e = c ? FindEntryLocked(c->entry_id) : nullptr;
        if (e) {
            w = e->width;
            h = e->target_h > 0 ? e->target_h : 240;
            sc = e->scale > 0 ? e->scale : 1;
        }
    }
    si->device_scale_factor = (float)sc;
    si->depth = 32;
    si->depth_per_component = 8;
    si->is_monochrome = 0;
    si->rect.x = 0;
    si->rect.y = 0;
    si->rect.width = w;
    si->rect.height = h;
    si->available_rect = si->rect;
    return 1;
}

int CEF_CALLBACK RhGetScreenPoint(cef_render_handler_t*, cef_browser_t*, int vx, int vy, int* sx, int* sy) {
    if (sx) *sx = vx;
    if (sy) *sy = vy;
    return 1;
}

void CEF_CALLBACK RhOnPaint(cef_render_handler_t* self, cef_browser_t*, cef_paint_element_type_t type,
                            size_t dirty_count, const cef_rect_t* dirty_rects, const void* buffer,
                            int width, int height) {
    (void)dirty_count;
    (void)dirty_rects;
    if (type != PET_VIEW || !buffer || width <= 0 || height <= 0) return;
    std::lock_guard<std::mutex> lk(g_mu);
    BrowserClient* c = reinterpret_cast<RenderH*>(self)->owner;
    Entry* e = c ? FindEntryLocked(c->entry_id) : nullptr;
    if (!e || e->state != Entry::LOADING) return;
    int sc = e->scale > 0 ? e->scale : 1;
    int exp_w = e->width * sc;
    int exp_h = e->target_h * sc;
    if (e->target_h > 0 && (height != exp_h || width != exp_w)) return;
    size_t bytes = (size_t)width * (size_t)height * 4u;
    e->paint_bgra.resize(bytes);
    std::memcpy(e->paint_bgra.data(), buffer, bytes);
    e->paint_w = width;
    e->paint_h = height;
    if (e->target_h > 0 && height == exp_h && e->has_metrics) {
        if (e->target_paints == 0) e->first_target_paint_ms = NowMs();
        e->target_paints++;
    }
}

void CEF_CALLBACK DisplayOnTitle(cef_display_handler_t* self, cef_browser_t*, const cef_string_t* title) {
    std::string t = U8(title);
    if (t.rfind("ALM|", 0) != 0 && t.rfind("ALMERR|", 0) != 0) return;
    std::lock_guard<std::mutex> lk(g_mu);
    BrowserClient* c = reinterpret_cast<DisplayH*>(self)->owner;
    Entry* e = c ? FindEntryLocked(c->entry_id) : nullptr;
    if (!e || e->state != Entry::LOADING) return;
    ParseMetricTitle(e, t);
}

void CEF_CALLBACK LifeAfterCreated(cef_life_span_handler_t* self, cef_browser_t* browser) {
    std::lock_guard<std::mutex> lk(g_mu);
    BrowserClient* c = reinterpret_cast<LifeH*>(self)->owner;
    Entry* e = c ? FindEntryLocked(c->entry_id) : nullptr;
    if (!e) return;
    e->browser_id = browser->get_identifier(browser);
    e->browser_alive = true;
}

void CEF_CALLBACK LifeBeforeClose(cef_life_span_handler_t* self, cef_browser_t* browser) {
    (void)browser;
    std::lock_guard<std::mutex> lk(g_mu);
    BrowserClient* c = reinterpret_cast<LifeH*>(self)->owner;
    Entry* e = c ? FindEntryLocked(c->entry_id) : nullptr;
    if (!e) return;
    e->browser_id = 0;
    e->browser_alive = false;
    e->browser_closed = true;
    e->closing = false;
    if (e->state == Entry::LOADING) {
        // Browser vanished unexpectedly.
        e->state = Entry::FAILED;
        e->html.reset();
        if (g_active_browsers > 0) g_active_browsers--;
        g_revision.fetch_add(1);
    }
}

int CEF_CALLBACK LifeDoClose(cef_life_span_handler_t*, cef_browser_t*) { return 0; }

void CEF_CALLBACK LoadOnEnd(cef_load_handler_t* self, cef_browser_t*, cef_frame_t* frame, int http_code) {
    (void)http_code;
    if (!frame) return;
    if (!frame->is_main(frame)) return;
    std::string code = MeasureScript();
    std::u16string ucode = U16(code);
    std::u16string empty;
    cef_string_t cs_code = CS(ucode);
    cef_string_t cs_url = CS(empty);
    frame->execute_java_script(frame, &cs_code, &cs_url, 0);
}

void CEF_CALLBACK LoadOnError(cef_load_handler_t* self, cef_browser_t*, cef_frame_t* frame,
                              cef_errorcode_t code, const cef_string_t*, const cef_string_t*) {
    if (code == ERR_ABORTED) return;
    if (!frame || !frame->is_main(frame)) return;
    std::lock_guard<std::mutex> lk(g_mu);
    BrowserClient* c = reinterpret_cast<LoadH*>(self)->owner;
    Entry* e = c ? FindEntryLocked(c->entry_id) : nullptr;
    if (!e || e->state != Entry::LOADING || e->closing) return;
    e->state = Entry::FAILED;
    e->html.reset();
    g_revision.fetch_add(1);
}

cef_display_handler_t* CEF_CALLBACK ClientGetDisplay(cef_client_t* c) {
    BrowserClient* cl = reinterpret_cast<BrowserClient*>(c);
    cl->display->h.base.add_ref(&cl->display->h.base);
    return &cl->display->h;
}
cef_render_handler_t* CEF_CALLBACK ClientGetRender(cef_client_t* c) {
    BrowserClient* cl = reinterpret_cast<BrowserClient*>(c);
    cl->render->h.base.add_ref(&cl->render->h.base);
    return &cl->render->h;
}
cef_life_span_handler_t* CEF_CALLBACK ClientGetLife(cef_client_t* c) {
    BrowserClient* cl = reinterpret_cast<BrowserClient*>(c);
    cl->life->h.base.add_ref(&cl->life->h.base);
    return &cl->life->h;
}
cef_load_handler_t* CEF_CALLBACK ClientGetLoad(cef_client_t* c) {
    BrowserClient* cl = reinterpret_cast<BrowserClient*>(c);
    cl->load->h.base.add_ref(&cl->load->h.base);
    return &cl->load->h;
}

// ---------------------------------------------------------------------------
// Custom scheme handler: almanacmsg://msg/<entry-id>

struct ResourceHandler {
    cef_resource_handler_t h;
    std::atomic<int> refs{1};
    std::shared_ptr<std::string> data;
    size_t pos = 0;
};

struct SchemeFactory {
    cef_scheme_handler_factory_t h;
    std::atomic<int> refs{1};
};
SchemeFactory* g_factory = nullptr;

int CEF_CALLBACK ResOpen(cef_resource_handler_t*, cef_request_t*, int* handle_request,
                         cef_callback_t*) {
    if (handle_request) *handle_request = 1;
    return 1;
}

void CEF_CALLBACK ResHeaders(cef_resource_handler_t* self, cef_response_t* response,
                             int64_t* response_length, cef_string_t*) {
    ResourceHandler* r = reinterpret_cast<ResourceHandler*>(self);
    std::u16string mime = U16("text/html");
    cef_string_t cs = CS(mime);
    response->set_mime_type(response, &cs);
    response->set_status(response, 200);
    if (response_length) *response_length = (int64_t)r->data->size();
}

int CEF_CALLBACK ResRead(cef_resource_handler_t* self, void* out, int bytes_to_read,
                         int* bytes_read, cef_resource_read_callback_t*) {
    ResourceHandler* r = reinterpret_cast<ResourceHandler*>(self);
    if (!out || bytes_to_read <= 0 || r->pos >= r->data->size()) {
        if (bytes_read) *bytes_read = 0;
        return 0;
    }
    size_t take = r->data->size() - r->pos;
    if (take > (size_t)bytes_to_read) take = (size_t)bytes_to_read;
    std::memcpy(out, r->data->data() + r->pos, take);
    r->pos += take;
    if (bytes_read) *bytes_read = (int)take;
    return 1;
}

int CEF_CALLBACK ResSkip(cef_resource_handler_t* self, int64_t bytes_to_skip,
                         int64_t* bytes_skipped, cef_resource_skip_callback_t*) {
    ResourceHandler* r = reinterpret_cast<ResourceHandler*>(self);
    size_t rem = r->data->size() - r->pos;
    size_t take = (size_t)((bytes_to_skip > 0 && (size_t)bytes_to_skip < rem) ? bytes_to_skip : (int64_t)rem);
    r->pos += take;
    if (bytes_skipped) *bytes_skipped = (int64_t)take;
    return 1;
}

void CEF_CALLBACK ResCancel(cef_resource_handler_t*) {}

cef_resource_handler_t* CEF_CALLBACK FactoryCreate(cef_scheme_handler_factory_t*,
                                                   cef_browser_t*, cef_frame_t*,
                                                   const cef_string_t*,
                                                   cef_request_t* request) {
    if (!request) return nullptr;
    cef_string_t* url_str = request->get_url(request);
    std::string url = U8(url_str);
    if (url_str) g_string_free(url_str);
    size_t slash = url.find_last_of('/');
    if (slash == std::string::npos) return nullptr;
    int64_t id = 0;
    for (size_t i = slash + 1; i < url.size(); ++i) {
        if (url[i] < '0' || url[i] > '9') return nullptr;
        id = id * 10 + (url[i] - '0');
        if (id > 1000000000LL) return nullptr;
    }
    std::shared_ptr<std::string> html;
    {
        std::lock_guard<std::mutex> lk(g_mu);
        Entry* e = FindEntryLocked(id);
        if (!e || !e->html) return nullptr;
        html = e->html;
    }
    ResourceHandler* r = new ResourceHandler();
    r->refs.store(1);
    InitBase<ResourceHandler>(r->h.base, sizeof(cef_resource_handler_t));
    r->h.open = &ResOpen;
    r->h.get_response_headers = &ResHeaders;
    r->h.read = &ResRead;
    r->h.skip = &ResSkip;
    r->h.cancel = &ResCancel;
    r->data = html;
    return &r->h;
}

// ---------------------------------------------------------------------------
// Browser lifecycle

void StartBrowser(int64_t id) {
    int width = 600;
    int64_t bg = 0xffffffffLL;
    std::shared_ptr<std::string> html;
    {
        std::lock_guard<std::mutex> lk(g_mu);
        Entry* e = FindEntryLocked(id);
        if (!e || e->state != Entry::QUEUED) return;
        e->state = Entry::LOADING;
        e->started = true;
        e->started_ms = NowMs();
        width = e->width;
        bg = e->bg_argb;
        html = e->html;
    }
    BrowserClient* client = new BrowserClient();
    std::memset(&client->h, 0, sizeof(cef_client_t));
    client->refs.store(1);
    client->entry_id = id;
    InitBase<BrowserClient>(client->h.base, sizeof(cef_client_t));
    client->h.get_display_handler = &ClientGetDisplay;
    client->h.get_render_handler = &ClientGetRender;
    client->h.get_life_span_handler = &ClientGetLife;
    client->h.get_load_handler = &ClientGetLoad;

    client->render = new RenderH();
    std::memset(&client->render->h, 0, sizeof(cef_render_handler_t));
    client->render->refs.store(1);
    client->render->owner = client;
    InitBase<RenderH>(client->render->h.base, sizeof(cef_render_handler_t));
    client->render->h.get_view_rect = &RhGetViewRect;
    client->render->h.get_screen_info = &RhGetScreenInfo;
    client->render->h.get_screen_point = &RhGetScreenPoint;
    client->render->h.on_paint = &RhOnPaint;

    client->display = new DisplayH();
    std::memset(&client->display->h, 0, sizeof(cef_display_handler_t));
    client->display->refs.store(1);
    client->display->owner = client;
    InitBase<DisplayH>(client->display->h.base, sizeof(cef_display_handler_t));
    client->display->h.on_title_change = &DisplayOnTitle;

    client->life = new LifeH();
    std::memset(&client->life->h, 0, sizeof(cef_life_span_handler_t));
    client->life->refs.store(1);
    client->life->owner = client;
    InitBase<LifeH>(client->life->h.base, sizeof(cef_life_span_handler_t));
    client->life->h.on_after_created = &LifeAfterCreated;
    client->life->h.on_before_close = &LifeBeforeClose;
    client->life->h.do_close = &LifeDoClose;

    client->load = new LoadH();
    std::memset(&client->load->h, 0, sizeof(cef_load_handler_t));
    client->load->refs.store(1);
    client->load->owner = client;
    InitBase<LoadH>(client->load->h.base, sizeof(cef_load_handler_t));
    client->load->h.on_load_end = &LoadOnEnd;
    client->load->h.on_load_error = &LoadOnError;

    cef_window_info_t wi;
    std::memset(&wi, 0, sizeof(wi));
    wi.size = sizeof(wi);
    wi.bounds.x = 0;
    wi.bounds.y = 0;
    wi.bounds.width = width;
    wi.bounds.height = 240;
    wi.windowless_rendering_enabled = 1;
    wi.shared_texture_enabled = 0;
    wi.external_begin_frame_enabled = 0;
    wi.runtime_style = CEF_RUNTIME_STYLE_ALLOY;

    cef_browser_settings_t bs;
    std::memset(&bs, 0, sizeof(bs));
    bs.size = sizeof(bs);
    bs.windowless_frame_rate = 30;
    bs.background_color = (cef_color_t)(0xff000000u | (uint32_t)(bg & 0xffffff));

    std::u16string url = U16("almanacmsg://msg/" + std::to_string(id));
    cef_string_t cs_url = CS(url);
    {
        std::lock_guard<std::mutex> lk(g_mu);
        Entry* e = FindEntryLocked(id);
        if (e) e->client = client;
    }
    int ok = g_create_browser(&wi, &client->h, &cs_url, &bs, nullptr, nullptr);
    if (!ok) {
        {
            std::lock_guard<std::mutex> lk(g_mu);
            Entry* e = FindEntryLocked(id);
            if (e) {
                if (e->client == client) e->client = nullptr;
                e->state = Entry::FAILED;
                e->html.reset();
                g_revision.fetch_add(1);
            }
            g_active_browsers--;
        }
        // Entry no longer owns this reference; destroy the failed client.
        client->h.base.release(&client->h.base);
    }
}

void FinalizeEntryLocked(Entry* e) {
    int w = e->paint_w;
    int h = e->paint_h;
    if (w <= 0 || h <= 0 || e->paint_bgra.size() < (size_t)w * (size_t)h * 4u) {
        e->state = Entry::FAILED;
        e->html.reset();
        g_revision.fetch_add(1);
        return;
    }
    e->snap_w = w;
    e->snap_h = h;
    e->snap_bgra = std::move(e->paint_bgra);
    e->paint_bgra.clear();
    e->links = std::move(e->metric_links);
    e->metric_links.clear();
    e->state = Entry::READY;
    e->html.reset();
    int slot = g_next_image_slot;
    g_next_image_slot = (g_next_image_slot + 1) % WEB_IMAGE_SLOTS;
    int prev = g_slot_owner[slot];
    if (prev != 0 && prev != e->id) {
        Entry* pe = FindEntryLocked(prev);
        if (pe) pe->image_registered = false;
    }
    g_slot_owner[slot] = e->id;
    e->image_slot = slot;
    e->image_registered = false;
    g_cache_bytes += e->snap_bgra.size();
    g_revision.fetch_add(1);
}

void PumpImpl() {
    if (!g_cef_ready) return;
    struct Req { int64_t id; int browser_id; };
    std::vector<Req> resize_reqs;
    std::vector<Req> close_reqs;
    std::vector<int64_t> starts;
    std::vector<cef_base_ref_counted_t*> release_clients;

    {
        std::lock_guard<std::mutex> lk(g_mu);
        int64_t now = NowMs();
        for (auto& kv : g_entries) {
            Entry* e = kv.second.get();
            if (e->client && e->browser_closed) {
                release_clients.push_back(&reinterpret_cast<BrowserClient*>(e->client)->h.base);
                e->client = nullptr;
            }
            if (e->state == Entry::LOADING) {
                if (e->browser_id != 0 && e->has_metrics && !e->resize_sent) {
                    e->resize_sent = true;
                    resize_reqs.push_back({e->id, e->browser_id});
                }
                if (e->browser_id != 0 && e->has_metrics && e->target_h > 0 && e->target_paints >= 1) {
                    bool due = e->target_paints >= 2 || (now - e->first_target_paint_ms >= 45);
                    if (due) {
                        FinalizeEntryLocked(e);
                    }
                }
                if (e->state == Entry::LOADING && e->started && (now - e->started_ms > 8000)) {
                    e->state = Entry::FAILED;
                    e->html.reset();
                    g_revision.fetch_add(1);
                }
                if (e->state != Entry::LOADING && e->browser_id != 0 && !e->closing) {
                    e->closing = true;
                    close_reqs.push_back({e->id, e->browser_id});
                    if (g_active_browsers > 0) g_active_browsers--;
                }
            } else if ((e->state == Entry::READY || e->state == Entry::FAILED) &&
                       e->browser_id != 0 && !e->closing) {
                e->closing = true;
                close_reqs.push_back({e->id, e->browser_id});
                if (g_active_browsers > 0) g_active_browsers--;
            }
        }
        while (g_active_browsers < MAX_ACTIVE_BROWSERS && !g_queue.empty()) {
            int64_t id = g_queue.front();
            g_queue.pop_front();
            Entry* e = FindEntryLocked(id);
            if (!e || e->state != Entry::QUEUED) continue;
            g_active_browsers++;
            starts.push_back(id);
        }
    }

    auto with_host = [&](int browser_id, const std::function<void(cef_browser_host_t*)>& fn) {
        if (!g_get_browser_by_id || browser_id == 0) return;
        cef_browser_t* b = g_get_browser_by_id(browser_id);
        if (!b) return;
        if (b->is_valid(b)) {
            cef_browser_host_t* host = b->get_host(b);
            if (host) {
                fn(host);
                host->base.release(&host->base);
            }
        }
        b->base.release(&b->base);
    };
    for (auto& req : resize_reqs) {
        with_host(req.browser_id, [](cef_browser_host_t* host) {
            host->was_resized(host);
            host->invalidate(host, PET_VIEW);
        });
    }
    for (auto& req : close_reqs) {
        with_host(req.browser_id, [](cef_browser_host_t* host) {
            host->close_browser(host, 1);
        });
    }
    for (int64_t id : starts) StartBrowser(id);
    for (auto* base : release_clients) base->release(base);
}

// ---------------------------------------------------------------------------
// CEF initialization

bool EnsureCefReady() {
    if (g_cef_ready) return true;
    if (g_cef_failed) return false;
    if (!LoadCef()) {
        g_cef_failed = true;
        return false;
    }
    EnsureApp();
    cef_settings_t st;
    std::memset(&st, 0, sizeof(st));
    st.size = sizeof(st);
    st.no_sandbox = 1;
    st.multi_threaded_message_loop = 1;
    st.windowless_rendering_enabled = 1;
    st.background_color = 0xffffffffu;
    st.log_severity = LOGSEVERITY_DISABLE;
    std::string cache_dir;
    const char* cenv = getenv("ALMANAC_CEF_CACHE_DIR");
    const char* xdg = getenv("XDG_CACHE_HOME");
    const char* home = getenv("HOME");
    if (cenv && *cenv) cache_dir = cenv;
    else if (xdg && *xdg) cache_dir = std::string(xdg) + "/almanac/cef";
    else if (home && *home) cache_dir = std::string(home) + "/.cache/almanac/cef";
    else cache_dir = "/tmp/almanac-cef";
    std::u16string ucache = U16(cache_dir);
    st.root_cache_path = CS(ucache);
    g_app->h.base.add_ref(&g_app->h.base);
    if (!g_initialize(&g_main_args, &st, &g_app->h, nullptr)) {
        g_cef_failed = true;
        return false;
    }
    g_factory = new SchemeFactory();
    g_factory->refs.store(1000000);
    InitBase<SchemeFactory>(g_factory->h.base, sizeof(cef_scheme_handler_factory_t));
    g_factory->h.create = &FactoryCreate;
    std::u16string scheme = U16("almanacmsg");
    cef_string_t cs_scheme = CS(scheme);
    g_register_scheme(&cs_scheme, nullptr, &g_factory->h);
    g_cef_ready = true;
    return true;
}

} // namespace

// ---------------------------------------------------------------------------
// Exported C API for BenLang

extern "C" {

int32_t almanac_web_process_check() {
    LoadArgs();
    if (!IsCefSubprocess()) return -1;
    if (!LoadCef()) return 1;
    EnsureApp();
    g_app->h.base.add_ref(&g_app->h.base);
    int r = g_execute_process(&g_main_args, &g_app->h, nullptr);
    if (r >= 0) return (int32_t)r;
    return -1;
}

int32_t almanac_web_init() {
    return EnsureCefReady() ? 1 : 0;
}

void almanac_web_begin_frame() {
    std::lock_guard<std::mutex> lk(g_mu);
    g_frame++;
    EvictLocked();
}

int64_t almanac_web_render_scaled(const char* html, int64_t width, int64_t scale, int64_t bg_argb) {
    if (!html || width <= 0) return 0;
    if (!EnsureCefReady()) return -1;
    int w = (int)width;
    if (w < 40) w = 40;
    if (w > 4000) w = 4000;
    int sc = (int)scale;
    if (sc < 1) sc = 1;
    if (sc > 4) sc = 4;
    if (bg_argb == 0) bg_argb = 0xffffffffLL;
    size_t html_len = std::strlen(html);
    uint64_t base_key = HashRenderBase(html, html_len, bg_argb);
    uint64_t key = HashRenderKey(base_key, w, sc);
    int64_t handle = 0;
    {
        std::lock_guard<std::mutex> lk(g_mu);
        auto kit = g_keys.find(key);
        if (kit != g_keys.end()) {
            Entry* e = FindEntryLocked(kit->second);
            if (e && e->state != Entry::FAILED) {
                e->frame = g_frame;
                handle = e->id;
            } else if (e) {
                e->frame = g_frame;
                return e->id;
            }
        }
        if (handle == 0) {
            // Drop older queued renders for the same document (e.g. while a
            // split is dragged and the pane width changes every frame).
            std::vector<int64_t> drop;
            for (auto& kv : g_entries) {
                Entry* x = kv.second.get();
                if (x->base_key == base_key && x->state == Entry::QUEUED && x->key != key) {
                    drop.push_back(x->id);
                }
            }
            for (int64_t did : drop) {
                auto dit = g_entries.find(did);
                if (dit == g_entries.end()) continue;
                g_keys.erase(dit->second->key);
                g_entries.erase(dit);
            }
            auto e = std::make_unique<Entry>();
            e->id = g_next_id++;
            e->key = key;
            e->base_key = base_key;
            e->width = w;
            e->scale = sc;
            e->bg_argb = bg_argb;
            e->frame = g_frame;
            e->html = std::make_shared<std::string>(html, html_len);
            e->state = Entry::QUEUED;
            handle = e->id;
            g_entries[e->id] = std::move(e);
            g_keys[key] = handle;
            g_queue.push_back(handle);
        }
        EvictLocked();
    }
    PumpImpl();
    return handle;
}

int64_t almanac_web_render(const char* html, int64_t width, int64_t bg_argb) {
    return almanac_web_render_scaled(html, width, 1, bg_argb);
}

int64_t almanac_web_state(int64_t handle) {
    std::lock_guard<std::mutex> lk(g_mu);
    Entry* e = FindEntryLocked(handle);
    if (!e) return -1;
    if (e->state == Entry::READY) return 1;
    if (e->state == Entry::FAILED) return -1;
    return 0;
}

int64_t almanac_web_width(int64_t handle) {
    std::lock_guard<std::mutex> lk(g_mu);
    Entry* e = FindEntryLocked(handle);
    return e ? (int64_t)e->snap_w : 0;
}

int64_t almanac_web_height(int64_t handle) {
    std::lock_guard<std::mutex> lk(g_mu);
    Entry* e = FindEntryLocked(handle);
    return e ? (int64_t)e->snap_h : 0;
}

int64_t almanac_web_scale(int64_t handle) {
    std::lock_guard<std::mutex> lk(g_mu);
    Entry* e = FindEntryLocked(handle);
    return (e && e->scale > 0) ? (int64_t)e->scale : 1;
}

int64_t almanac_web_pixels(int64_t handle) {
    std::lock_guard<std::mutex> lk(g_mu);
    Entry* e = FindEntryLocked(handle);
    if (!e || e->state != Entry::READY || e->snap_bgra.empty()) return 0;
    return (int64_t)(uintptr_t)e->snap_bgra.data();
}

int64_t almanac_web_image_slot(int64_t handle) {
    std::lock_guard<std::mutex> lk(g_mu);
    Entry* e = FindEntryLocked(handle);
    if (!e || e->state != Entry::READY || e->image_slot < 0) return -1;
    return (int64_t)e->image_slot;
}

int64_t almanac_web_image_registered(int64_t handle) {
    std::lock_guard<std::mutex> lk(g_mu);
    Entry* e = FindEntryLocked(handle);
    if (!e || e->state != Entry::READY) return 0;
    return e->image_registered ? 1 : 0;
}

void almanac_web_image_mark_registered(int64_t handle) {
    std::lock_guard<std::mutex> lk(g_mu);
    Entry* e = FindEntryLocked(handle);
    if (!e || e->state != Entry::READY) return;
    int slot = e->image_slot;
    if (slot >= 0 && slot < WEB_IMAGE_SLOTS) {
        int prev = g_slot_owner[slot];
        if (prev != 0 && prev != e->id) {
            Entry* pe = FindEntryLocked(prev);
            if (pe) pe->image_registered = false;
        }
        g_slot_owner[slot] = e->id;
    }
    e->image_registered = true;
}

int64_t almanac_web_link_at(int64_t handle, int64_t x, int64_t y) {
    std::lock_guard<std::mutex> lk(g_mu);
    Entry* e = FindEntryLocked(handle);
    if (!e || e->state != Entry::READY) return 0;
    for (auto& l : e->links) {
        if (x >= l.x && y >= l.y && x < l.x + l.w && y < l.y + l.h) {
            return (int64_t)(uintptr_t)l.href.c_str();
        }
    }
    return 0;
}

int64_t almanac_web_revision() {
    return (int64_t)g_revision.load(std::memory_order_relaxed);
}

int64_t almanac_web_pump() {
    PumpImpl();
    return (int64_t)g_revision.load(std::memory_order_relaxed);
}

int64_t almanac_web_pending_current() {
    std::lock_guard<std::mutex> lk(g_mu);
    int64_t n = 0;
    for (auto& kv : g_entries) {
        Entry* e = kv.second.get();
        if (e->frame == g_frame && (e->state == Entry::QUEUED || e->state == Entry::LOADING)) n++;
    }
    return n;
}

void almanac_web_wait_current(int64_t timeout_ms) {
    int64_t start = NowMs();
    for (;;) {
        PumpImpl();
        if (almanac_web_pending_current() == 0) return;
        if (NowMs() - start >= timeout_ms) return;
        usleep(10000);
    }
}

} // extern "C"
