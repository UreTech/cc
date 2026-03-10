#pragma once
typedef unsigned char u8;
typedef signed char s8;

#define S8_MIN         (-127i8 - 1)
#define S16_MIN        (-32767i16 - 1)
#define S32_MIN        (-2147483647i32 - 1)
#define S64_MIN        (-9223372036854775807i64 - 1)
#define S8_MAX         127i8
#define S16_MAX        32767i16
#define S32_MAX        2147483647i32
#define S64_MAX        9223372036854775807i64
#define U8_MAX        0xffui8
#define U16_MAX       0xffffui16
#define U32_MAX       0xffffffffui32
#define U64_MAX       0xffffffffffffffffui64

# define M_PI           3.14159265358979323846

#define CC_NULL (0ULL)

typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef unsigned long long u64;
typedef signed long long s64;
typedef u64 lsize; // long 64bit size
typedef u32 ssize; // short 32bit size
typedef float f32;
typedef double f64;

#include<iostream>

// OUTPUT MACROS
#define COMPILER_DBG_OUT // for LOG_DEBUG output

#define RESET   "\033[0m" 
#define BLACK   "\033[30m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define WHITE   "\033[37m"

#define BRIGHT_BLACK   "\033[90m"
#define BRIGHT_RED     "\033[91m"
#define BRIGHT_GREEN   "\033[92m"
#define BRIGHT_YELLOW  "\033[93m"
#define BRIGHT_BLUE    "\033[94m"
#define BRIGHT_MAGENTA "\033[95m"
#define BRIGHT_CYAN    "\033[96m"
#define BRIGHT_WHITE   "\033[97m"

#define LOG_INFO(msg)   std::cout << "[" << CYAN << "INFO" << RESET << "]: " << msg << std::endl;
#define LOG_WARN(msg)   std::cout << "[" << YELLOW << "WARN" << RESET << "]: " << msg << std::endl;
#define LOG_ERROR(msg)   std::cout << "[" << RED << "ERROR" << RESET << "]: " << msg << std::endl;
#define LOG_ABORT(msg)   std::cout << "[" << BRIGHT_RED << "ABORT" << RESET << "]: " << msg << std::endl;
#ifdef COMPILER_DBG_OUT
#define LOG_DEBUG(msg)   std::cout << "[" << BRIGHT_MAGENTA << "DEBUG" << RESET << "]: " << msg << std::endl;
#else
#define LOG_DEBUG(msg)
#endif // COMPILER_DBG_OUT