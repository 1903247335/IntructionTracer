set(PLUGINSDK_DIR "${CMAKE_CURRENT_SOURCE_DIR}/pluginsdk")

if(CMAKE_SIZEOF_VOID_P EQUAL 8)
    set(X64DBG_LIB_NAMES x64dbg x64bridge)
else()
    set(X64DBG_LIB_NAMES x32dbg x32bridge)
endif()

foreach(lib_name IN LISTS X64DBG_LIB_NAMES)
    if(NOT EXISTS "${PLUGINSDK_DIR}/${lib_name}.lib")
        message(FATAL_ERROR
            "缺少 ${lib_name}.lib，请将其放入 ${PLUGINSDK_DIR}\n"
            "可从 x64dbg 开发包获取: https://github.com/x64dbg/x64dbg/wiki/Plugins")
    endif()
endforeach()

add_library(InstructionTracer SHARED
    plugin.cpp
    pluginmain.cpp
    plugin.h
    pluginmain.h
)

target_include_directories(InstructionTracer PRIVATE ${PLUGINSDK_DIR})
target_link_directories(InstructionTracer PRIVATE ${PLUGINSDK_DIR})
target_link_libraries(InstructionTracer PRIVATE ${X64DBG_LIB_NAMES})

if(CMAKE_SIZEOF_VOID_P EQUAL 8)
    set_target_properties(InstructionTracer PROPERTIES SUFFIX ".dp64")
else()
    set_target_properties(InstructionTracer PROPERTIES SUFFIX ".dp32")
endif()

if(CMAKE_VERSION VERSION_GREATER 3.12)
    set_property(TARGET InstructionTracer PROPERTY CXX_STANDARD 20)
endif()

# x64dbg 日志要求 UTF-8，MSVC 默认按系统代码页(GBK)解析源文件
if(MSVC)
    target_compile_options(InstructionTracer PRIVATE /utf-8)
endif()
