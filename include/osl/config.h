#ifndef _OSL_CONFIG_H
#define _OSL_CONFIG_H

#if __WORDSIZE == 64
#  define FAST_INT64 1
#else
#  define FAST_INT64 0
#endif

#endif
