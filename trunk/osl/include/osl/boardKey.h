/* boardKey.h
 */
#ifndef _BOARD_KEY_H
#define _BOARD_KEY_H
#include "osl/carray.h"
#include <cstddef>

namespace osl{
  /**
   * 手番を含んだ盤面の状態のハッシュ値を保持するためのクラス
   * 64bit プロセッサでは unsigned long long, 2 (衝突がなければ1も)
   * 32bit プロセッサでは unsigned int, 4 
   * を想定
   */
  template<typename Integer,size_t SIZE>
  class GeneralBoardKey{
    CArray<Integer,SIZE> elements;
  public:
    typedef Integer int_t;
    size_t size() const{ 
      return SIZE; 
    }
    int_t operator[](size_t i) const{
      return elements[i];
    }
    int_t& operator[](size_t i){
      return elements[i];
    }
  };
  /**
   * hashのkeyも含んだBoardKeyの定義
   */
  template<typename BoardKeyBase>
  struct GeneralSignatureBoardKey
  {
    BoardKeyBase key;
    unsigned int signature;
  };
}

#endif /* _BOARD_KEY_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:

