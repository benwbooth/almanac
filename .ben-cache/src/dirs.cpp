#include "ben_common.hpp"

ben::Option<ben::String> dirs__home_dir() {
  BEN_TRACE_FN("dirs__home_dir", "/home/ben/src/benos/benlang/stdlib/dirs.ben", 4);
  BEN_TRACE_LINE(5);
  auto h = env__get_env_or(ben::String("HOME"), ben::String(""));
  BEN_TRACE_LINE(6);
  if (h.empty()) {
    return ben::None;
  }
  BEN_TRACE_LINE(8);
  return ben::some(h);
}

ben::Option<ben::String> dirs__config_dir() {
  BEN_TRACE_FN("dirs__config_dir", "/home/ben/src/benos/benlang/stdlib/dirs.ben", 10);
  BEN_TRACE_LINE(11);
  auto xdg = env__get_env_or(ben::String("XDG_CONFIG_HOME"), ben::String(""));
  BEN_TRACE_LINE(12);
  if ((!xdg.empty())) {
    return ben::some(xdg);
  }
  BEN_TRACE_LINE(14);
  auto h = env__get_env_or(ben::String("HOME"), ben::String(""));
  BEN_TRACE_LINE(15);
  if (h.empty()) {
    return ben::None;
  }
  BEN_TRACE_LINE(17);
  return ben::some((ben::to_str(h) + ben::String("/.config")));
}

ben::Option<ben::String> dirs__cache_dir() {
  BEN_TRACE_FN("dirs__cache_dir", "/home/ben/src/benos/benlang/stdlib/dirs.ben", 19);
  BEN_TRACE_LINE(20);
  auto xdg = env__get_env_or(ben::String("XDG_CACHE_HOME"), ben::String(""));
  BEN_TRACE_LINE(21);
  if ((!xdg.empty())) {
    return ben::some(xdg);
  }
  BEN_TRACE_LINE(23);
  auto h = env__get_env_or(ben::String("HOME"), ben::String(""));
  BEN_TRACE_LINE(24);
  if (h.empty()) {
    return ben::None;
  }
  BEN_TRACE_LINE(26);
  return ben::some((ben::to_str(h) + ben::String("/.cache")));
}

ben::Option<ben::String> dirs__data_dir() {
  BEN_TRACE_FN("dirs__data_dir", "/home/ben/src/benos/benlang/stdlib/dirs.ben", 28);
  BEN_TRACE_LINE(29);
  auto xdg = env__get_env_or(ben::String("XDG_DATA_HOME"), ben::String(""));
  BEN_TRACE_LINE(30);
  if ((!xdg.empty())) {
    return ben::some(xdg);
  }
  BEN_TRACE_LINE(32);
  auto h = env__get_env_or(ben::String("HOME"), ben::String(""));
  BEN_TRACE_LINE(33);
  if (h.empty()) {
    return ben::None;
  }
  BEN_TRACE_LINE(35);
  return ben::some((ben::to_str(h) + ben::String("/.local/share")));
}

ben::Option<ben::String> dirs__data_local_dir() {
  BEN_TRACE_FN("dirs__data_local_dir", "/home/ben/src/benos/benlang/stdlib/dirs.ben", 37);
  BEN_TRACE_LINE(38);
  return dirs__data_dir();
}

