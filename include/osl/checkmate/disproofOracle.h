/* disproofOracle.h
 */
#ifndef _DISPROOFORACLE_H
#define _DISPROOFORACLE_H

#include "osl/checkmate/checkHashRecord.h"
#include "osl/checkmate/checkAssert.h"
#include "osl/pathEncoding.h"

#include <iostream>
#include <cstddef>
namespace osl
{
  namespace checkmate
  {
    template <Player Attacker>
    struct DisproofOracleAttack;
  
    /**
     * 詰まない類似局面 (受方).
     * OracleDisrover が使用
     */
    template <Player Attacker>
    struct DisproofOracleDefense
    {
      const CheckHashRecord *guide;
      const CheckHashRecord *nextGuide;
      PathEncoding path;
      Move bestMove;
      DisproofOracleDefense(CheckHashRecord *g, const PathEncoding& p)
	: guide(g), nextGuide(0), path(p), bestMove(MOVE_INVALID)
      {
	if (guide)
	{
	  if (guide->hasBestMove() 
	      && guide->getBestMove()->record 
	      && isCheckmateFail(guide->getBestMove()->record->proofDisproof()))
	  {
	    nextGuide = guide->getBestMove()->record;
	    bestMove = guide->getBestMove()->move;
	    if (! isCheckmateFail(guide->proofDisproof()))
	    {
	      g->setDisproofPiecesDefense(alt(Attacker));
	      g->propagateNoCheckmate<Attacker>(g->getBestMove()->record->proofDisproof());
	    }
	  }
	  else
	  {
	    if (const TwinEntry *loop = guide->findLoopInList(path)) // LoopDetection
	    {
	      nextGuide = loop->move.record;
	      bestMove = loop->move.move;
	    }
	    else
	    {
	      setValidTwins();
	    }
	  }
	  check_assert((isCheckmateFail(guide->proofDisproof())
			&& guide->hasBestMove() 
			&& (getPlayer(guide->getBestMove()->move)==alt(Attacker)))
		       || (guide->findLoopInList(path))
		       || (guide->proofDisproof() == NoEscape)
		       || (guide->dump(), 0));
	}
      }
      explicit DisproofOracleDefense(CheckHashRecord *g)
	: guide(g), nextGuide(0), path(alt(Attacker)), bestMove(MOVE_INVALID)
      {
	if (guide)
	{
	  if (guide->hasBestMove() && guide->getBestMove()->record)
	  {
	    if (isCheckmateFail(guide->getBestMove()->record->proofDisproof()))
	    {
	      nextGuide = guide->getBestMove()->record;
	      bestMove = guide->getBestMove()->move;
	      if (! isCheckmateFail(guide->proofDisproof()))
	      {
		g->setDisproofPiecesDefense(alt(Attacker));
		g->propagateNoCheckmate<Attacker>(g->getBestMove()->record->proofDisproof());
	      }
	    }
	    else if (! guide->bestMove->record->twins.empty())
	    {
	      nextGuide = guide->getBestMove()->record;
	      bestMove = guide->getBestMove()->move;
	      path = guide->bestMove->record->twins.begin()->path;
	      path.popMove(guide->bestMove->move);
	    }
	  }
	  if ((! nextGuide) && (! guide->twins.empty()))
	  {
	    setValidTwins();
	  }
	  check_assert((guide->hasBestMove() 
			&& (getPlayer(guide->getBestMove()->move)==alt(Attacker))
			&& (isCheckmateFail(guide->getBestMove()->record->proofDisproof())
			    || (guide->getBestMove()->findLoopInList(path))))
		       || (guide->findLoopInList(path))
		       || (guide->proofDisproof() == NoEscape)
		       || (guide->dump(), 0));
	}
      }
    private:
      void setValidTwins()
      {
	for (TwinList::const_iterator p=guide->twins.begin();
	     p!=guide->twins.end(); ++p)
	{
	  path = p->path;
	  bestMove = p->move.move;
	  nextGuide = p->move.record;
	  if (nextGuide)
	    break;
	}
      }
    public:
      Move oracle() 
      {
	check_assert(guide && nextGuide);
	return bestMove;
      }
      inline DisproofOracleAttack<Attacker> expandOracle() const;
      bool isValid() const { return guide; }
    };

    /**
     * 詰まない類似局面 (攻方).
     * OracleDisprover が使用
     */
    template <Player Attacker>
    struct DisproofOracleAttack
    {
      const CheckHashRecord *guide;
      PathEncoding path;
      DisproofOracleAttack(const CheckHashRecord *g, const PathEncoding& p)
	: guide(g), path(p)
      {
	if (guide && 
	    (! (isCheckmateFail(guide->proofDisproof())
		|| guide->findLoopInList(path))))
	{
	  // TODO: ここに来るのは LoopDetection に失敗した時だけなので
	  // 事前に効率的に判定したい
	  guide = 0;
	}
	check_assert((!guide) 
		     || isCheckmateFail(guide->proofDisproof())
		     || guide->findLoopInList(path)
		     || (g->dump(), 0));
      }
      DisproofOracleAttack(const CheckHashRecord *g)
	: guide(g), path(Attacker)
      {
	if (guide && (! isCheckmateFail(guide->proofDisproof()))
	    && (! guide->twins.empty()))
	{
	  path = guide->twins.begin()->path;
	}
	check_assert((!guide) 
		     || isCheckmateFail(guide->proofDisproof())
		     || guide->findLoopInList(path)
		     || (g->dump(), 0));
      }
      bool invalidNextOracle(const CheckMove& move) const
      {
	if (! move.record)
	  return true;
	const ProofDisproof& pdp = move.record->proofDisproof();
	return (! isCheckmateFail(pdp))
	  && (! (guide->bestResultInSolved == PawnCheckmate
		 && (pdp == NoEscape)))
	  && (! move.findLoopInList(path));
      }
      DisproofOracleDefense<Attacker> makeOracle(const CheckMove& move) const
      {
	check_assert(move.record);
#ifndef NDEBUG
	const ProofDisproof& pdp = move.record->proofDisproof();
#endif
	const PathEncoding new_path(path, move.move);
	check_assert(move.record->findLoopInList(new_path)
		     || (isCheckmateFail(pdp) && move.record->hasBestMove())
		     || (move.record->proofDisproof() == NoEscape)
		     || (std::cerr << "oops " << move.move, guide->dump(), 0));
	return DisproofOracleDefense<Attacker>(move.record, new_path);
      }
      
      /** 攻方が attack をしたときのoracle */
      DisproofOracleDefense<Attacker> expandOracle(Move attack) const
      {
	check_assert(guide);
	check_assert(isCheckmateFail(guide->proofDisproof())
		     || guide->findLoopInList(path));
	check_assert(getPlayer(attack) == Attacker);
	const CheckMoveList& moves 
	  = (guide->finalByDominance()
	     ? guide->finalByDominance()->moves
	     : guide->moves);
	for (CheckMoveList::const_iterator p=moves.begin();
	     p!=moves.end(); ++p)
	{
	  if (p->move == attack)
	  {
	    if (invalidNextOracle(*p))
	      goto not_found;
	    return makeOracle(*p);
	  }
	}
	{
	  // 似た手を探す
	  const Position from = getFrom(attack);
	  const Position to = getTo(attack);
	  const Ptype ptype = getPtype(attack);
	  if (isOffBoard(from))
	  {
	    // 打った手
	    for (CheckMoveList::const_iterator p=moves.begin();
		 p!=moves.end(); ++p)
	    {
	      if (! isOffBoard(getFrom(p->move)))
		continue;
	      if (getTo(p->move) == to) // ptype が違う drop 
	      {
		if (! invalidNextOracle(*p))
		  return makeOracle(*p);
	      } 
	      else if (getPtype(p->move) == ptype) // ptype が同じで，場所が違うdrop
	      {
		// 大駒を遠くから打ったような場合
		// TODO: 方向が同じことを確認，桂馬も含む?
		if (! invalidNextOracle(*p))
		  return makeOracle(*p);
	      }
	    }
	  }
	  else
	  {
	    // 動いた手
	    const CheckMove *ignorePtype = 0;
	    for (CheckMoveList::const_iterator p=moves.begin();
		 p!=moves.end(); ++p)
	    {
	      if ((getTo(p->move) != to) || invalidNextOracle(*p))
		continue;
	      if (unpromote(getPtype(p->move)) == unpromote(ptype))
		return makeOracle(*p);
	      ignorePtype = &*p;	// 最後の手段
	    }
	    if (ignorePtype)
	      return makeOracle(*ignorePtype);
	  }
	}
      not_found:
	return DisproofOracleDefense<Attacker>(0,PathEncoding());
      }
      bool isValid() const { return guide; }
    };

    template <Player Attacker>
    inline DisproofOracleAttack<Attacker> 
    DisproofOracleDefense<Attacker>::expandOracle() const
    {
      PathEncoding new_path = path;
      new_path.pushMove(bestMove);
      return DisproofOracleAttack<Attacker>(nextGuide, new_path);
    }
  } // namespace checkmate
} // namespace osl

#endif /* _DISPROOFORACLE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
