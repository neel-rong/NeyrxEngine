#pragma once


#if defined(_WIN32)
#define NX_PLATFORM_WINDOWS 1
#define NX_PLATFORM_LINUX 0
#elif defined (__linux__)
#define NX_PLATFORM_WINDOWS 0
#define NX_PLATFORM_LINUX 1
#else
#error "Neyrx: Unsupported Platform"
#endif