/* checkMove.h
 */
#ifndef _CHECKMOVE_H
#define _CHECKMOVE_H

#include "osl/move.h"
#include "osl/checkmate/proofDisProof.h"
namespace osl
{
  namespace checkmate
  {
    class CheckHashRecord;

    struct MoveFlags
    {
      unsigned char flags;
      enum {
	Solved=1,
	Interpose=2,
	NoPromote=4,
	Upward=8,
      };
      MoveFlags() : flags(0) {}
    };
    struct MoveSelector
    {
      unsigned char mask;
      MoveSelector() : mask(15)
      {
      }
      bool isTarget(MoveFlags flags) const
      {
	return (mask & flags.flags) == 0;
      }
    };
    
    /** 
     * 詰将棋で使う指手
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
	assert(proof && disProof);
	assert(costProof >= 0);
	assert(costDisProof >= 0);
	proof += costProof;
	disProof += costDisProof;
	assert(proof < PROOF_LIMIT);
	assert(disProof < DISPROOF_LIMIT);
#if 0
	// cost が負の場合の対策
	proof = std::max(1, (int)proof + costProof);
	disProof = std::max(1, (int)disProof + costDisProof);
#endif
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
