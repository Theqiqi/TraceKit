#pragma once
#include <string>
#include <fstream>
#include <mutex>
#include <vector>

namespace tracekit::infra {

    class LogService {
    public:
        enum class Level { Debug, Info, Warn, Error };

        // 初始化日志系统
        static void init(const std::wstring& baseName,
            bool enableConsole = true,
            bool enableFile = true,
            size_t maxFileSize = 5 * 1024 * 1024, // 5MB
            int maxFiles = 5,
            const std::wstring& dir = L"");

        // 开关
        static void enable(bool on);

        // 写日志
        static void write(Level level, const std::wstring& msg);

    private:
        static std::wofstream fileStream;
        static std::mutex mtx;
        static bool consoleEnabled;
        static bool fileEnabled;
        static bool enabled;
        static std::wstring logDir;
        static std::wstring baseName;
        static size_t maxFileSize;
        static int maxFiles;

        static const wchar_t* levelToString(Level level);
        static std::wstring makeLogFileName();
        static void rotateLogs();
    };

} // namespace tracekit::infra

// 宏封装
#define LOG_DEBUG(msg) tracekit::infra::LogService::write(tracekit::infra::LogService::Level::Debug, msg)
#define LOG_INFO(msg)  tracekit::infra::LogService::write(tracekit::infra::LogService::Level::Info, msg)
#define LOG_WARN(msg)  tracekit::infra::LogService::write(tracekit::infra::LogService::Level::Warn, msg)
#define LOG_ERROR(msg) tracekit::infra::LogService::write(tracekit::infra::LogService::Level::Error, msg)
