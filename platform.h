#pragma once

#ifndef PLATFORM_H
#define PLATFORM_H

#if defined(__APPLE__) && defined(__MACH__)
  #define OS_APPLE 1
#else
  #define OS_APPLE 0
#endif

#if defined(__unix__) || defined(__unix) || defined(unix)
  #define OS_UNIX 1
#else
  #define OS_UNIX 0
#endif

#if OS_APPLE || OS_UNIX
  #define OS_POSIX 1
#else
  #define OS_POSIX 0
#endif

#endif // PLATFORM_H
