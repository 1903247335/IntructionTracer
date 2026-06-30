#pragma once

#ifndef PLUGIN_NAME
#define PLUGIN_NAME "InstructionTracer"
#endif

#define PLUGIN_VERSION 1

#include "pluginsdk/bridgemain.h"
#include "pluginsdk/_plugins.h"

#define dprintf(x, ...) _plugin_logprintf("[" PLUGIN_NAME "] " x, __VA_ARGS__)
#define dputs(x)        _plugin_logprintf("[" PLUGIN_NAME "] %s\n", x)
#define PLUG_EXPORT     extern "C" __declspec(dllexport)

extern int pluginHandle;
extern HWND hwndDlg;
extern int hMenu;
