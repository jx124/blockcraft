#pragma once

#include <format>
#include <iostream>
#include <source_location>
#include <string_view>
#include <syncstream>
#include <utility>

enum class LogLevel {
    Trace,
    Debug,
    Info,
    Warn,
    Error,
    Fatal
};

namespace color {

inline constexpr std::string_view reset   = "\033[0m";
inline constexpr std::string_view gray    = "\033[90m";
inline constexpr std::string_view cyan    = "\033[36m";
inline constexpr std::string_view green   = "\033[32m";
inline constexpr std::string_view yellow  = "\033[33m";
inline constexpr std::string_view red     = "\033[31m";
inline constexpr std::string_view bold_red = "\033[1;31m";

} // namespace color

constexpr std::string_view filename(std::string_view path) {
    const std::string_view::size_type pos = path.find_last_of("/\\");

    return pos == std::string_view::npos
        ? path
        : path.substr(pos + 1);
}

constexpr std::string_view level_name(LogLevel level) noexcept {
    switch (level) {
        case LogLevel::Trace: return "TRACE";
        case LogLevel::Debug: return "DEBUG";
        case LogLevel::Info:  return "INFO";
        case LogLevel::Warn:  return "WARN";
        case LogLevel::Error: return "ERROR";
        case LogLevel::Fatal: return "FATAL";
    }

    return "UNKNOWN";
}

constexpr std::string_view level_color(LogLevel level) noexcept {
    switch (level) {
        case LogLevel::Trace: return color::gray;
        case LogLevel::Debug: return color::cyan;
        case LogLevel::Info:  return color::green;
        case LogLevel::Warn:  return color::yellow;
        case LogLevel::Error: return color::red;
        case LogLevel::Fatal: return color::bold_red;
    }

    return color::reset;
}

template <typename... Args>
void write(
    LogLevel level,
    const std::source_location& loc,
    std::format_string<Args...> fmt,
    Args&&... args
) {
    std::osyncstream(std::clog) << std::format(
        "{}[{:5}]{} {}{}:{}{} | {}\n",
        level_color(level),
        level_name(level),
        color::reset,
        color::gray,
        filename(loc.file_name()),
        loc.line(),
        color::reset,
        std::format(fmt, std::forward<Args>(args)...)
    );
}

#define LOG_WRITE(level, ...)            \
    write(            \
        LogLevel::level, \
        std::source_location::current(), \
        __VA_ARGS__                      \
    )

#ifndef NDEBUG
    #define LOG_TRACE(...) LOG_WRITE(Trace, __VA_ARGS__)
    #define LOG_DEBUG(...) LOG_WRITE(Debug, __VA_ARGS__)
#else
    #define LOG_TRACE(...) ((void)0)
    #define LOG_DEBUG(...) ((void)0)
#endif

#define LOG_INFO(...)  LOG_WRITE(Info,  __VA_ARGS__)
#define LOG_WARN(...)  LOG_WRITE(Warn,  __VA_ARGS__)
#define LOG_ERROR(...) LOG_WRITE(Error, __VA_ARGS__)
#define LOG_FATAL(...) LOG_WRITE(Fatal, __VA_ARGS__)
