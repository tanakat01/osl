/* checkMoveList.h
 */
#ifndef _CHECK_MOVELIST_H
#define _CHECK_MOVELIST_H

#include "osl/move.h"
#include <list>
#include <cassert>

namespace osl
{
  namespace checkmate
  {
    class CheckHashRecord;
    /** 
     * 詰将棋で使う指し手のリスト
     */
    struct CheckMove
    {
      Move move;
      /** move を指した後のrecord */
      CheckHashRecord *record;
      /** cost */
      signed char costProof, costDisProof;
      explicit CheckMove(Move m=MOVE_INVALID, CheckHashRecord *r=0) 
	: move(m), record(r), costProof(0), costDisProof(0)
      {
      }
      void addCost(unsigned& proof, unsigned int& disProof) const
      {
	// TODO: この条件判定は呼び出し側に移して，ここはassert にする
	if (proof && disProof)
	{
	  proof = std::max(1, (int)proof + costProof);
	  disProof = std::max(1, (int)disProof + costDisProof);
	}
      }
    };
    inline bool operator==(const CheckMove& l, const CheckMove& r)
    {
      return (l.move == r.move) && (l.record == r.record);
    }
    
    // slist より vector の方が速い がとりあえず安全優先
    // typedef std::vector<CheckMove> CheckMoveListBase;
    typedef std::list<CheckMove> CheckMoveListBase;
    class CheckMoveList : public CheckMoveListBase
    {
    public:
    };
  } // namespace checkmate
} // namespace osl

#endif /* _CHECK_MOVELIST_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
