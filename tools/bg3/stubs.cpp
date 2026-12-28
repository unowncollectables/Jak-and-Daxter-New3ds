// Minimal stand-ins for OpenGOAL's logging and assert runtime, so its tfrag3
// serializer and zstd helpers link into this small host tool.
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <string_view>
#include "common/util/Assert.h"
#include "common/log/log.h"
void private_assert_failed(const char* expr, const char* file, int line, const char* function,
                           const char* msg) {
  fprintf(stderr, "ASSERT %s %s:%d %s %s\n", expr, file, line, function, msg);
  abort();
}
void private_assert_failed(const char* expr, const char* file, int line, const char* function,
                           const std::string_view& msg) {
  fprintf(stderr, "ASSERT %s %s:%d %s %.*s\n", expr, file, line, function, (int)msg.size(),
          msg.data());
  abort();
}
namespace lg {
namespace internal {
void log_message(level, LogTime&, const char* message) { fputs(message, stderr); }
void log_print(const char* message) { fputs(message, stderr); }
void log_vprintf(const char* format, va_list a) { vfprintf(stderr, format, a); }
}  // namespace internal
}  // namespace lg
