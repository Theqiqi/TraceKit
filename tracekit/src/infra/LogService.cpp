#include "LogService.h"
#include <iostream>
#include <chrono>
#include <iomanip>
#include <sstream>
#include <filesystem>

namespace fs = std::filesystem;
namespace tracekit::infra {

    std::wofstream LogService::fileStream;
    std::mutex LogService::mtx;
    bool LogService::consoleEnabled = true;
    bool LogService::fileEnabled = true;
    bool LogService::enabled = true;
    std::wstring LogService::logDir = L".";
    std::wstring LogService::baseName = L"tracekit";
    size_t LogService::maxFileSize = 5 * 1024 * 1024;
    int LogService::maxFiles = 5;

    void LogService::init(const std::wstring& base,
        bool enableConsole,
        bool enableFile,
        size_t maxSize,
        int maxCount,
        const std::wstring& dir) {
        std::lock_guard<std::mutex> lock(mtx);
        baseName = base;
        consoleEnabled = enableConsole;
        fileEnabled = enableFile;
        maxFileSize = maxSize;
        maxFiles = maxCount;
        logDir = dir.empty() ? fs::temp_directory_path().wstring() : dir;

        rotateLogs();
        fileStream.open(makeLogFileName(), std::ios::out | std::ios::app);
    }

    void LogService::enable(bool on) {
        std::lock_guard<std::mutex> lock(mtx);
        enabled = on;
    }

    void LogService::write(Level level, const std::wstring& msg) {
        if (!enabled) return;
        std::lock_guard<std::mutex> lock(mtx);

        // 时间戳
        auto now = std::chrono::system_clock::now();
        auto t = std::chrono::system_clock::to_time_t(now);
        std::tm tm{};
#ifdef _WIN32
        localtime_s(&tm, &t);
#else
        localtime_r(&t, &tm);
#endif

        std::wstringstream ss;
        ss << std::put_time(&tm, L"%Y-%m-%d %H:%M:%S")
            << L" [" << levelToString(level) << L"] "
            << msg << std::endl;

        if (consoleEnabled) {
            std::wcout << ss.str();
        }

        if (fileEnabled && fileStream.is_open()) {
            fileStream << ss.str();
            fileStream.flush();
            if (fileStream.tellp() >= static_cast<std::streampos>(maxFileSize)) {
                fileStream.close();
                rotateLogs();
                fileStream.open(makeLogFileName(), std::ios::out | std::ios::app);
            }
        }
    }

    const wchar_t* LogService::levelToString(Level level) {
        switch (level) {
        case Level::Debug: return L"DEBUG";
        case Level::Info:  return L"INFO";
        case Level::Warn:  return L"WARN";
        case Level::Error: return L"ERROR";
        default:           return L"UNKNOWN";
        }
    }

    std::wstring LogService::makeLogFileName() {
        auto now = std::chrono::system_clock::now();
        auto t = std::chrono::system_clock::to_time_t(now);
        std::tm tm{};
#ifdef _WIN32
        localtime_s(&tm, &t);
#else
        localtime_r(&t, &tm);
#endif

        std::wstringstream ss;
        ss << logDir << L"/" << baseName
            << L"_" << std::put_time(&tm, L"%Y-%m-%d")
            << L".log";
        return ss.str();
    }

    void LogService::rotateLogs() {
        std::vector<fs::path> logs;
        for (auto& p : fs::directory_iterator(logDir)) {
            if (p.path().filename().wstring().find(baseName) != std::wstring::npos) {
                logs.push_back(p.path());
            }
        }
        std::sort(logs.begin(), logs.end(),
            [](const fs::path& a, const fs::path& b) {
                return fs::last_write_time(a) > fs::last_write_time(b);
            });
        while (logs.size() >= static_cast<size_t>(maxFiles)) {
            fs::remove(logs.back());
            logs.pop_back();
        }
    }

} // namespace tracekit::infra
