#ifndef _MASK_H
#define _MASK_H
#include "osl/bitOp.h"
#include <stdint.h>
#include <cassert>
#include <iosfwd>

namespace osl
{

#if __WORDSIZE == 64
#  define FAST_INT64
#endif
#ifdef FAST_INT64
  enum mask_t{
    MASK_T_MAX=0xffffffffffffffffuLL,
  };
  typedef unsigned long long int mask_int_t;
#else
  enum mask_t{
    // 0x7fffffffuL ではビット演算で最上位ビットが落ちる
    // MASK_T_MAX=0x7fffffffuL,
    MASK_T_MAX=0xffffffffuL,	
  };
  typedef unsigned int mask_int_t;
#endif
  inline int bsf(mask_t m){
    return bsf(static_cast<mask_int_t>(m));
  }
  /**
   * non-zeroのmaskのsetされているビットをLSBから探し，その番号を返す
   * 副作用としてmaskの対応するビットをクリアする
   * @param mask - 対象とするデータ(non-zero)
   * @return - どのビットか
   */
  inline int getOne(mask_t &mask){
    assert(mask!=(mask_t)0);
    int num=bsf(mask);
    mask=static_cast<mask_t>(static_cast<mask_int_t>(mask)
			     & (static_cast<mask_int_t>(mask)-1));
    return num;
  }
  /**
   * non-zeroのmaskが複数ビットセットされているかどうかを返す.
   * @param mask - 対象とするデータ(non-zero)
   * @return - 複数ビットがセットされているか？
   */
  inline bool hasMultipleBit(mask_t mask){
    assert(mask!=(mask_t)0);
    return (static_cast<mask_int_t>(mask)&(static_cast<mask_int_t>(mask)-1))
      !=0;
  }
  /**
   * non-zeroのmaskにセットされているビットの数を2まで数える．
   * @param mask - 対象とするデータ(non-zero)
   * @return 1,2 (2の場合は2以上)
   */
  inline int countBit2(mask_t mask){
    assert(mask!=(mask_t)0);
    return (static_cast<mask_int_t>(mask)&(static_cast<mask_int_t>(mask)-1))
      ? 2 : 1;
  }
  /**
   * mask にセットされているビットの数を数える．
   * あまり速くない．
   */
  inline int countBit(mask_t mask){
    return countBit(static_cast<mask_int_t>(mask));
  }
  inline mask_t operator|(mask_t l, mask_t r){
    return static_cast<mask_t>(static_cast<mask_int_t>(l)
			       | static_cast<mask_int_t>(r));
  }
  inline mask_t operator&(mask_t l, mask_t r){
    return static_cast<mask_t>(static_cast<mask_int_t>(l)
			       & static_cast<mask_int_t>(r));
  }
  inline mask_t operator^(mask_t l, mask_t r){
    return static_cast<mask_t>(static_cast<mask_int_t>(l)
			       ^ static_cast<mask_int_t>(r));
  }
  inline mask_t operator~(mask_t l){
    return static_cast<mask_t>(~static_cast<mask_int_t>(l));
  }
  inline mask_t& operator|=(mask_t& l, mask_t r){
    l=l|r;
    return l;
  }
  inline mask_t& operator^=(mask_t& l, mask_t r){
    l=l^r;
    return l;
  }
  inline mask_t& operator&=(mask_t& l, mask_t r){
    l=l&r;
    return l;
  }

  std::ostream& operator<<(std::ostream&, mask_t);
} // namespace osl

#endif
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
