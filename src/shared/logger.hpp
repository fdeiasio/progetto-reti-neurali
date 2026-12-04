#pragma once

#include <cstdarg>
#include <cstdio>

namespace logger {

[[gnu::format(printf, 1, 2)]] inline void Info(const char* format, ...) {
    va_list args;
    va_start(args, format);
    std::vfprintf(stdout, format, args);
    va_end(args);
    std::fputc('\n', stdout);
}

[[gnu::format(printf, 1, 2)]] inline void Error(const char* format, ...) {
    va_list args;
    va_start(args, format);
    std::vfprintf(stderr, format, args);
    va_end(args);
    std::fputc('\n', stderr);
}

}  // namespace logger
