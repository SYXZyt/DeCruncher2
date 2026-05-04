#pragma once

#ifdef _WIN32
    #ifdef DECRUNCH_EXPORTS
        #define DECRUNCH_API __declspec(dllexport)
    #else
        #define DECRUNCH_API __declspec(dllimport)
    #endif
#else
    #define DECRUNCH_API
#endif

#define DECRUNCH_BEGIN extern "C" {
#define DECRUNCH_END }