#include "plugin.h"
#include <fstream>
#include <string>

static std::ofstream logFile;
static duint targetAddr = 0;
static bool tracing = false;
static bool targetlessMode = false;

static std::string joinArgs(int argc, char** argv, int start)
{
    std::string result;
    for (int i = start; i < argc; ++i)
    {
        if (i > start)
            result += ' ';
        result += argv[i];
    }
    return result;
}

static void closeLog()
{
    if (logFile.is_open())
        logFile.close();
}

static void stopTrace()
{
    tracing = false;
    targetlessMode = false;
    targetAddr = 0;
    closeLog();
}

static void logInstruction(duint cip)
{
    DbgDisasmFastAt(cip, nullptr);

    DISASM_INSTR instr = {};
    DbgDisasmAt(cip, &instr);

    char line[512];
    sprintf_s(line, "0x%p  %s\n", (void*)cip, instr.instruction);
    logFile << line;
    logFile.flush();
}

static bool beginTrace(const std::string& filepath, duint target, bool streamMode)
{
    if (tracing)
    {
        dputs("停止上一次跟踪");
        stopTrace();
    }

    logFile.open(filepath, std::ios::out | std::ios::trunc);
    if (!logFile.is_open())
    {
        dputs("日志文件打开失败");
        return false;
    }

    tracing = true;
    targetlessMode = streamMode;
    targetAddr = target;

    if (targetlessMode)
        dprintf("开始无目标跟踪，日志: %s（使用 TraceStop 停止）\n", filepath.c_str());
    else
        dprintf("开始跟踪，目标地址: 0x%p，日志: %s\n", (void*)targetAddr, filepath.c_str());

    DbgCmdExecDirect("StepInto");
    return true;
}

static bool cbTraceStop(int argc, char** argv)
{
    (void)argc;
    (void)argv;

    if (!tracing)
    {
        dputs("当前没有进行中的跟踪");
        return false;
    }

    stopTrace();
    dputs("跟踪已停止");
    return true;
}

// 注册命令：TraceLog addr, filepath
// 例：TraceLog 0x005F2692, C:\trace.txt
static bool cbTraceLog(int argc, char** argv)
{
    if (argc < 3)
    {
        dputs("用法: TraceLog addr, filepath");
        return false;
    }

    bool ok = false;
    const duint target = DbgEval(argv[1], &ok);
    if (!ok)
    {
        dputs("地址解析失败");
        return false;
    }

    const std::string filepath = joinArgs(argc, argv, 2);
    return beginTrace(filepath, target, false);
}

// 注册命令：TraceStream filepath
// 例：TraceStream C:\vmp_trace.txt
static bool cbTraceStream(int argc, char** argv)
{
    if (argc < 2)
    {
        dputs("用法: TraceStream filepath");
        return false;
    }

    const std::string filepath = joinArgs(argc, argv, 1);
    return beginTrace(filepath, 0, true);
}

static void handleStepped(duint cip)
{
    if (!targetlessMode && cip == targetAddr)
    {
        if (!DbgValFromString("mod.system(cip)") && logFile.is_open())
            logInstruction(cip);

        stopTrace();
        dputs("到达目标地址，跟踪结束，日志已保存");
        return;
    }

    const duint isSystem = DbgValFromString("mod.system(cip)");

    if (isSystem)
        DbgCmdExecDirect("StepOver");
    else
    {
        if (logFile.is_open())
            logInstruction(cip);

        DbgCmdExecDirect("StepInto");
    }
}

// 导出回调，x64dbg 自动注册，勿再调用 _plugin_registercallback
PLUG_EXPORT void CBSTEPPED(CBTYPE, PLUG_CB_STEPPED*)
{
    if (!tracing)
        return;

    handleStepped(DbgValFromString("cip"));
}

bool pluginInit(PLUG_INITSTRUCT* initStruct)
{
    (void)initStruct;

    _plugin_registercommand(pluginHandle, "TraceLog", cbTraceLog, true);
    _plugin_registercommand(pluginHandle, "TraceStream", cbTraceStream, true);
    _plugin_registercommand(pluginHandle, "TraceStop", cbTraceStop, true);
    dputs("加载成功，命令: TraceLog addr, filepath | TraceStream filepath | TraceStop");
    return true;
}

void pluginStop()
{
    stopTrace();
    _plugin_unregistercommand(pluginHandle, "TraceLog");
    _plugin_unregistercommand(pluginHandle, "TraceStream");
    _plugin_unregistercommand(pluginHandle, "TraceStop");
}

void pluginSetup()
{
}
