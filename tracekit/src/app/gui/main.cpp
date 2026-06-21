#include <QApplication>
#include "mainwindow.h"
#include "infra/LogService.h"

using namespace tracekit;
void initLogging();

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);
    initLogging();
    MainWindow w;
    w.show();

    return app.exec();
}
void initLogging()
{
#ifdef NDEBUG
    infra::LogService::init(
        L"tracekit",
        false,           // 控制台输出禁用
        true,            // 文件输出启用
        2 * 1024 * 1024, // 每个文件最大 2MB
        7,               // 保留最近 7 个日志文件
        L""              // 使用系统临时目录
    );
#else
    infra::LogService::init(
        L"tracekit",
        true,            // 控制台输出启用
        true,            // 文件输出启用
        2 * 1024 * 1024,
        7,
        L""
    );
#endif
}
