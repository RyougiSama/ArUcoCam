#pragma once

#ifdef DEBUG_MODE
#    include <print> // IWYU pragma: keep
#    define LOG_DEBUG(msg, ...) std::println("[DEBUG] " msg, ##__VA_ARGS__)
#    define LOG_INFO(msg, ...) std::println("[INFO] " msg, ##__VA_ARGS__)
#    define LOG_ERROR(msg, ...) std::println(stderr, "[ERROR] " msg, ##__VA_ARGS__)
#else
#    define LOG_DEBUG(msg, ...)
#    define LOG_INFO(msg, ...)
#    define LOG_ERROR(msg, ...)
#endif
