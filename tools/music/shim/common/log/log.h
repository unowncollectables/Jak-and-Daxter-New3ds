#pragma once
// lg:: as far as OpenGOAL's sound code uses it, for the host comparison
#include <cstdio>
#include <string>

#include "fmt/format.h"
namespace lg {
template <typename... A> void error(const std::string& f, A&&... a) { fmt::print(stderr, "{}\n", fmt::vformat(f, fmt::make_format_args(a...))); }
template <typename... A> void warn(const std::string& f, A&&... a) { fmt::print(stderr, "{}\n", fmt::vformat(f, fmt::make_format_args(a...))); }
template <typename... A> void info(const std::string&, A&&...) {}
template <typename... A> void debug(const std::string&, A&&...) {}
}  // namespace lg
