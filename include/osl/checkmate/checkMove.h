/* checkMove.h
 */
#ifndef _CHECKMOVE_H
#define _CHECKMOVE_H

#include "osl/checkmate/proofDisProof.h"
#include "osl/move.h"
#include "osl/pathEncoding.h"
#include <iosfwd>
namespace osl
{
  namespace checkmate
  {
    class CheckHashRecord;
    class TwinEntry;
    struct MoveFlags
    {
      unsigned char flags;
      enum Constant {
	/** 手番に*否定的*な結果が判明した指手 */
	Solved=1,
	/** 歩以外の中合いリスト. 守備側で詰があった時だけ使う， */
	Interpose=2,
	/** 歩飛角の不成の指手. 攻撃側で打歩詰があったときだけ使う. */
	NoPromote=4,
	/** 捨駒の攻撃 最初は読まない */
	Sacrifice=8,
	/** 深さの浅い子供へのリンク.
	 * ループなどのもと．他の指手が全て詰/不詰の時だけ使用 */
	Upward=16,
      };
      MoveFlags() : flags(0) {}
      MoveFlags& operator=(Constant flag)
      {
	flags = static_cast<unsigned char>(flag);
	return *this;
      }
      void set(Constant flag)
      {
	assert((flags & flag) == 0);
	flags |= flag;
      }
      void unset(Constant flag)
      {
	assert(flags & flag);
	flags ^= flag;
      }
      bool isSet(Constant flag) const
      {
	return flags & flag;
      }
    };
    struct MoveFilter
    {
      unsigned char mask;
      MoveFilter() : mask(31)
      {
      }
      bool isTarget(MoveFlags flags) const
      {
	return (mask & flags.flags) == 0;
      }
      void addTarget(MoveFlags::Constant flag)
      {
	assert(! isTarget(flag));
	mask ^= flag;
      }
      bool isTarget(MoveFlags::Constant flag) const
      {
	return (mask & flag) == 0;
      }
    };
    std::ostream& operator<<(std::ostream& os, MoveFlags);
    std::ostream& operator<<(std::ostream& os, MoveFilter);
    /** 
     * 詰将棋で使う指手
     */
    struct CheckMove
    {
      /** move を指した後のrecord */
      CheckHashRecord *record;
      Move move;
      MoveFlags flags;
      /** cost */
      signed char costProof, costDisProof;
      /** H. record == 0 の時だけ使う */
      unsigned char hProof, hDisProof;
      explicit CheckMove(Move m=MOVE_INVALID, CheckHashRecord *r=0) 
	: record(r), move(m), 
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
      /**
       * path の後に this を指した後に LoopDetection かどうか
       * CheckHashRecord.h で定義
       */
      inline bool isLoopDetection(const PathEncoding& path) const;
      /**
       * path の後に this を指した後に LoopDetection だったら
       * entry を返す．
       * @return 見つからなければ0
       */
      const TwinEntry* findLoop(const PathEncoding& path) const;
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
