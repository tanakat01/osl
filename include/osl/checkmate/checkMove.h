/* checkMove.h
 */
#ifndef _CHECKMOVE_H
#define _CHECKMOVE_H

#include "osl/move.h"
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
      /** H. record == 0 の時だけ使う */
      unsigned char hProof, hDisProof;
      explicit CheckMove(Move m=MOVE_INVALID, CheckHashRecord *r=0) 
	: move(m), record(r), 
	  costProof(0), costDisProof(0), hProof(1), hDisProof(1)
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
      if (l.move == r.move)
      {
	assert(l.record == r.record);
	return true;
      }
      assert(l.record != r.record);
      return false;
    }
  } // namespace checkmate
} // namespace osl


#endif /* _CHECKMOVE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
