/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

#include <NeoWPF/Diagnostics/Logger.h>
#include <NeoWPF/Platform/PlatformUtils.h>
#include <cstdio>
#include <cstdarg>
#include <cstring>
#include <atomic>
#include <array>
#include <condition_variable>
#include <cstdlib>
#include <deque>
#include <mutex>
#include <string>
#include <thread>
#ifdef _WIN32
// neolint-disable-next-line neowpf-platform-dependency-isolation: Windows SDK access is guarded by _WIN32.
#include <windows.h>
#endif

namespace NeoWPF::Diagnostics {

static std::atomic<uint64_t> s_logCounter{0};

static std::array<std::atomic<uint8_t>, static_cast<size_t>(Category::Count)> s_levels{};
static std::array<std::atomic<bool>, static_cast<size_t>(Category::Count)> s_levelOverrides{};
static std::atomic<uint8_t> s_globalLevel{static_cast<uint8_t>(Level::Off)};
static std::atomic<OutputHandler> s_outputHandler{nullptr};

struct LoggerState {
    std::mutex mutex;
    std::condition_variable condition;
    std::deque<std::string> messages;
    std::thread worker;
    bool stopping = false;
};

static LoggerState& GetLoggerState()
{
    static auto* state = new LoggerState();
    return *state;
}

static void WriteOutput(std::string message)
{
    if (const auto handler = s_outputHandler.load(std::memory_order_acquire)) {
        handler(message.c_str());
        return;
    }

// neolint-disable-next-line neowpf-platform-code-location: a logger contract is not worth adding for this small Windows-only block.
#ifdef _WIN32
    // neolint-disable-next-line neowpf-platform-dependency-isolation: Windows console output is guarded by _WIN32.
    const HANDLE consoleHandle = ::GetStdHandle(STD_ERROR_HANDLE);
    DWORD consoleMode = 0;
    if (consoleHandle != INVALID_HANDLE_VALUE && // neolint-disable-line neowpf-platform-dependency-isolation: Windows console output is guarded by _WIN32.
        consoleHandle != nullptr &&
        ::GetConsoleMode(consoleHandle, &consoleMode)) {
        DWORD written = 0;
        ::WriteConsoleA(consoleHandle, message.data(), static_cast<DWORD>(message.size()), &written, nullptr);
    } else {
        fputs(message.c_str(), stderr);
        fflush(stderr);
    }
    ::OutputDebugStringA(message.c_str());
#else
    fputs(message.c_str(), stderr);
    fflush(stderr);
#endif
}

void SetOutputHandler(OutputHandler handler) noexcept
{
    s_outputHandler.store(handler, std::memory_order_release);
}

static void EnsureWorker()
{
    auto& state = GetLoggerState();
    static std::once_flag startFlag;
    std::call_once(startFlag, [&state] {
        state.worker = std::thread([&state] {
            for (;;) {
                std::string message;
                {
                    std::unique_lock<std::mutex> lock(state.mutex);
                    state.condition.wait(lock, [&state] {
                        return state.stopping || !state.messages.empty();
                    });
                    if (state.messages.empty() && state.stopping) {
                        return;
                    }
                    message = std::move(state.messages.front());
                    state.messages.pop_front();
                }
                WriteOutput(std::move(message));
            }
        });
        std::atexit([] { ShutdownLogger(); });
    });
}

static void Output(const char* prefix, const char* fmt, va_list ap)
{
    va_list ap_copy;
    va_copy(ap_copy, ap);
    const int messageLength = std::vsnprintf(nullptr, 0, fmt, ap_copy);
    va_end(ap_copy);

    if (messageLength < 0) {
        return;
    }

    const uint64_t logId = ++s_logCounter;
    char idBuffer[32];
    const int idLength = snprintf(idBuffer, sizeof(idBuffer), "[%llu] ",
        static_cast<unsigned long long>(logId));

    std::string message(static_cast<size_t>(idLength) + strlen(prefix) + 2 + static_cast<size_t>(messageLength) + 1, '\0');
    int written = snprintf(message.data(), message.size(), "[%llu] %s: ",
        static_cast<unsigned long long>(logId), prefix);
    if (written < 0) {
        return;
    }

    va_list formatArguments;
    va_copy(formatArguments, ap);
    const int bodyWritten = std::vsnprintf(message.data() + written,
        message.size() - static_cast<size_t>(written), fmt, formatArguments);
    va_end(formatArguments);
    if (bodyWritten < 0) {
        return;
    }
    message.resize(static_cast<size_t>(written) + static_cast<size_t>(bodyWritten));
    message.push_back('\n');

    EnsureWorker();
    auto& state = GetLoggerState();
    {
        std::lock_guard<std::mutex> lock(state.mutex);
        if (state.stopping) {
            return;
        }
        state.messages.push_back(std::move(message));
    }
    state.condition.notify_one();
}

void ShutdownLogger() noexcept
{
    auto& state = GetLoggerState();
    {
        std::lock_guard<std::mutex> lock(state.mutex);
        state.stopping = true;
    }
    state.condition.notify_all();
    if (state.worker.joinable()) {
        state.worker.join();
    }
}

/* @note
*  When to use the non-categorized logging functions? 
*  You shouldn't use them for general debugging such as layout or spammy information.
*  Reserve it for important information such as core start-up failing and other things that should get logged
*  regardless if logging is turned off or on.
*/

void LogInfo(const char* fmt, ...)
{
    if (static_cast<Level>(s_globalLevel.load(std::memory_order_relaxed)) == Level::Off) return;
    va_list ap;
    va_start(ap, fmt);
    Output("INFO", fmt, ap);
    va_end(ap);
}

void LogWarn(const char* fmt, ...)
{
    if (static_cast<Level>(s_globalLevel.load(std::memory_order_relaxed)) == Level::Off) return;
    va_list ap;
    va_start(ap, fmt);
    Output("WARN", fmt, ap);
    va_end(ap);
}

void Catastrophic(const char* fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    Output("ERROR", fmt, ap);
    va_end(ap);
}

bool IsLevelEnabled(Category cat, Level level) noexcept {
    const size_t index = static_cast<size_t>(cat);
    const Level catLevel = static_cast<Level>(s_levels[index].load(std::memory_order_relaxed));
    const bool hasOverride = s_levelOverrides[index].load(std::memory_order_relaxed);
    if (hasOverride) {
        return static_cast<uint8_t>(catLevel) >= static_cast<uint8_t>(level);
    }
    const Level global = static_cast<Level>(s_globalLevel.load(std::memory_order_relaxed));
    return static_cast<uint8_t>(global) >= static_cast<uint8_t>(level);
}

void SetLevel(Category cat, Level level) noexcept {
    const size_t index = static_cast<size_t>(cat);
    s_levels[index].store(static_cast<uint8_t>(level), std::memory_order_relaxed);
    s_levelOverrides[index].store(true, std::memory_order_relaxed);
}

Level GetLevel(Category cat) noexcept {
    return static_cast<Level>(s_levels[static_cast<size_t>(cat)].load(std::memory_order_relaxed));
}

void SetGlobalLevel(Level level) noexcept {
    s_globalLevel.store(static_cast<uint8_t>(level), std::memory_order_relaxed);
}

Level GetGlobalLevel() noexcept {
    return static_cast<Level>(s_globalLevel.load(std::memory_order_relaxed));
}

bool SetLevelByName(std::string_view name, Level level) noexcept {
    static constexpr std::pair<std::string_view, Category> kMap[] = {
        {"visual",          Category::Visual},
        {"gridlayout",      Category::GridLayout},
        {"contentpresenter",Category::ContentPresenter},
        {"control",         Category::Control},
        {"application",     Category::Application},
        {"platform",        Category::Platform},
        {"hittest",         Category::HitTest},
        {"virtualization",  Category::Virtualization},
        {"textbox",         Category::TextBox},
        {"textrendering",   Category::TextRendering},
        {"xamlparser",      Category::XamlParser},
        {"listbox",         Category::ListBox},
        {"combobox",        Category::ComboBox},
        {"popup",           Category::Popup},
        {"itemscontrol",    Category::ItemsControl},
        {"clipboard",       Category::Clipboard},
        {"renderer",        Category::Renderer},
        {"files",           Category::Files},
        {"input",           Category::Input},
    };

    const auto n = NeoWPF::Platform::ToLower(std::string(name));
    for (const auto& [key, cat] : kMap) {
        if (n == key) {
            SetLevel(cat, level);
            return true;
        }
    }
    return false;
}


void Log(Category cat, Level level, const char* fmt, ...)
{
    if (!IsLevelEnabled(cat, level)) return;
    va_list ap;
    va_start(ap, fmt);
    const char* prefix = (level == Level::Info) ? "INFO" : (level == Level::Debug) ? "DEBUG" : "TRACE";
    Output(prefix, fmt, ap);
    va_end(ap);
}

}