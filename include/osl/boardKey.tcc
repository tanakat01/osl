/* boardKey.tcc
 */
#ifndef _BOARD_KEY_TCC
#define _BOARD_KEY_TCC
#include "osl/misc/random.h"
#include "osl/boardKey.h"

template<typename T,size_t SIZE>
osl::GeneralBoardKey<T,SIZE>::
GeneralBoardKey()
{
  elements.fill(0);
}

template<typename T,size_t SIZE>
void osl::GeneralBoardKey<T,SIZE>::setRandom()
{
  elements[0]=misc::Random<T>::newValue() & ~static_cast<T>(1);
  for(size_t i=1;i<SIZE;i++)
    elements[i]=misc::Random<T>::newValue();
}

template<typename BoardKeyBase>
void osl::GeneralSignatureBoardKey<BoardKeyBase>::setRandom()
{
  board_key.setRandom();
  signature=random();
}

template<typename SignatureBoardKeyBase>
void osl::GeneralHashKey<SignatureBoardKeyBase>::setRandom()
{
  signatureKey.setRandom();
  // pieceStandには触らない
}

#endif /* _BOARD_KEY_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:

