#ifndef _OSL_CONFIG_H
#define _OSL_CONFIG_H

#if __WORDSIZE == 64
#  define OSL_WORDSIZE 64
#else
#  define OSL_WORDSIZE 32
#endif

#endif
