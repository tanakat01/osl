#ifndef _OSL_CONFIG_H
#define _OSL_CONFIG_H

/**
 * @def OSL_WORDSIZE_64_IN_32
 * 32bit 環境で 64bit 変数を使う
 */
// #define OSL_WORDSIZE_64_IN_32

/**
 * @def OSL_WORDSIZE
 * 内部データに64bitの整数を使うか32bitの整数を使うかを制御
 */
#if (__WORDSIZE == 64) || defined (OSL_WORDSIZE_64_IN_32)
#  define OSL_WORDSIZE 64
#else
#  define OSL_WORDSIZE 32
#endif

#endif
