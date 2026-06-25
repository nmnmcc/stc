#ifndef STC_SDCC_COMPAT_H
#define STC_SDCC_COMPAT_H

#if defined(__clang__) && !defined(__SDCC)
#include <stdbool.h>
#include <lint.h>

#ifndef __sfr16
#define __sfr16 volatile unsigned short
#endif

#ifndef __sfr32
#define __sfr32 volatile unsigned long
#endif

#define __banked
#define __far22
#define __far24
#define __nonbanked
#define __reentrant
#define __SDCC_NONBANKED

#define __asm do {
#define __endasm } while (0)
#define nop ((void)0);
#endif

#endif
