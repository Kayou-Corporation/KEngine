#pragma once

#include "Platform.hpp"

#define KAYOU_GLOBAL Kayou

#define USING_KAYOU using namespace KAYOU_GLOBAL;

#define BEGIN_NAMESPACE_KAYOU namespace KAYOU_GLOBAL {
#define END_NAMESPACE_KAYOU } /* namespace KAYOU_GLOBAL */

#define CORE_NAMESPACE Core

#define BEGIN_NAMESPACE_CORE BEGIN_NAMESPACE_KAYOU namespace CORE_NAMESPACE {
#define END_NAMESPACE_CORE } /* namespace CORE_NAMESPACE */ END_NAMESPACE_KAYOU

#define MAIN_SHADERS_DIRECTORY "Engine/Assets/Shaders/"
#define CUSTOM_SHADERS_DIRECTORY ""

#if defined(KCOMPILER_CLANG)
#define DO_PRAGMA(x) _Pragma(#x)
// Some warning flags might need to be added, see the flag in the output to add it here
#define DISABLE_WARNINGS \
        DO_PRAGMA(clang diagnostic push) \
        DO_PRAGMA(clang diagnostic ignored "-Wnullability-extension") \
        DO_PRAGMA(clang diagnostic ignored "-Wunused-private-field") \
        DO_PRAGMA(clang diagnostic ignored "-Wunused-parameter") \
        DO_PRAGMA(clang diagnostic ignored "-Wunused-variable") \
        DO_PRAGMA(clang diagnostic ignored "-Wmissing-field-initializers") \
        DO_PRAGMA(clang diagnostic ignored "-Wnullability-completeness")

#define RESTORE_WARNINGS DO_PRAGMA(clang diagnostic pop)

#elif defined(KCOMPILER_GCC)
#define DO_PRAGMA(x) _Pragma(#x)
// Some warning flags might need to be added, see the flag in the output to add it here
#define DISABLE_WARNINGS \
DO_PRAGMA(GCC diagnostic push) \
DO_PRAGMA(GCC diagnostic ignored "-Wunused-parameter") \
DO_PRAGMA(GCC diagnostic ignored "-Wunused-variable") \
DO_PRAGMA(GCC diagnostic ignored "-Wmissing-field-initializers") \
DO_PRAGMA(GCC diagnostic ignored "-Wuninitialized") \
DO_PRAGMA(GCC diagnostic ignored "-Wmaybe-uninitialized") \
DO_PRAGMA(GCC diagnostic ignored "-Winit-self")

#define RESTORE_WARNINGS DO_PRAGMA(GCC diagnostic pop)

#elif defined(KCOMPILER_MSVC)
// Some warning flags might need to be added, see the flag in the output to add it here
#define DISABLE_WARNINGS __pragma(warning(push)) __pragma(warning(disable: 4100 4189 4244 4267 4456 4700 4701 4703 4996 4324 4127 26440))
#define RESTORE_WARNINGS __pragma(warning(pop))
#else
#define DISABLE_WARNINGS
#define RESTORE_WARNINGS
#endif

#include "stdint.h"

BEGIN_NAMESPACE_CORE

enum class RendererAPI : uint8_t
{
    Vulkan = 0,
#ifdef KWINDOWS
    D3D12,
#endif
};

END_NAMESPACE_CORE