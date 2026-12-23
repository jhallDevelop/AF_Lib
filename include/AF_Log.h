/*
===============================================================================
AF_LOG_H definitions

Definition of logging helper functions for the game
Calls vfprintf but adds some colour to text output
===============================================================================
*/
#ifndef AF_LOG_H
#define AF_LOG_H


#include "AF_Lib_API.h"
#include <stdio.h>

#include <stdarg.h>

#ifdef DEBUG
#define LOG_TO_CONSOLE = 1
#else
#define LOG_TO_CONSOLE = 0
#endif

// ANSI escape codes for colors
#define COLOR_RESET   "\033[0m"
#define COLOR_RED     "\033[31m"
#define COLOR_YELLOW  "\033[33m"
#define COLOR_GREEN   "\033[32m"
#define COLOR_CYAN    "\033[36m"


#ifdef __cplusplus
extern "C" {
#endif

#if defined(__clang__) || defined(__GNUC__)
#define AF_LOG_FORMAT_ATTR __attribute__((format(printf, 1, 2)))
#else
#define AF_LOG_FORMAT_ATTR
#endif

// Log to console a generic message
AF_LIB_API void AF_Log(const char* _message,...) AF_LOG_FORMAT_ATTR;

// Log to console game specific message
void AF_Game_Log(const char* _message,...) AF_LOG_FORMAT_ATTR;

// Log to console warning message
AF_LIB_API void AF_Log_Warning(const char* _message,...) AF_LOG_FORMAT_ATTR;

// Log to console error message
AF_LIB_API void AF_Log_Error(const char* _message,...) AF_LOG_FORMAT_ATTR;

#ifdef __cplusplus
}
#endif


#endif // AF_LOG_H
