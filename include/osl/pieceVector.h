#ifndef _PIECE_VECTOR_H
#define _PIECE_VECTOR_H
#include "osl/piece.h"
#include "osl/fixedCapacityVector.h"
#include <utility>
#include <iosfwd>
namespace osl
{
  // CVS Repository が復活したら別ファイルに
  class PtypeOPositionVector
    : public FixedCapacityVector<std::pair<PtypeO,Position>,PIECE_SIZE>
  {
  public:
    /**
     * 駒の価値の小さい順に並び替える
     * 成っているかに関わらず 歩香桂銀金角飛王
     */
    void sort();
  };

  class PieceVector : public FixedCapacityVector<Piece,PIECE_SIZE>
  {
  public:
    /**
     * 駒の価値の小さい順に並び替える
     * 成っているかに関わらず 歩香桂銀金角飛王
     */
    void sort();
  };
  std::ostream& operator<<(std::ostream& os,PieceVector const& mv);
} 
#endif // _PIECE_VECTOR_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
