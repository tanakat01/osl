#ifndef _PIECE_VECTOR_H
#define _PIECE_VECTOR_H
#include "osl/piece.h"
#include "osl/fixedCapacityVector.h"
#include <iosfwd>
namespace osl
{
  class PieceVector : public FixedCapacityVector<Piece,PIECE_SIZE>
  {
    /**
     * 駒の価値の小さい順に並び替える
     * 成っているかに関わらず 歩香桂銀金角飛王
     */
  public:
    void sort();
  };
  std::ostream& operator<<(std::ostream& os,PieceVector const& mv);
} 
#endif // _PIECE_VECTOR_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
