/* fixedDepthSearcher.tcc
 */
#ifndef _CHECKMATE_FIXED_DEPTH_SERCHER_TCC
#define _CHECKMATE_FIXED_DEPTH_SERCHER_TCC
#include "osl/state/simpleState.tcc"
#include "osl/container/moveVector.h"
#include "osl/move_action/store.h"
#include "osl/move_action/count.h"
#include "osl/move_action/safeFilter.h"
#include "osl/move_generator/addEffect.tcc"
#include "osl/move_generator/escape.tcc"
#include "osl/move_generator/capture.tcc"
#include "osl/move_generator/open.tcc"
#include "osl/apply_move/applyMove.h"
#include "osl/checkmate/fixedDepthSearcher.h"
#include "osl/effect/liberty8.h"
#include <iostream>

namespace osl
{
  namespace checkmate{
    template<Player P>
    struct FixedAttackHelper{
      FixedDepthSearcher &searcher;
      Move move;
      int depth;
      ProofDisproof& pdp;
      FixedAttackHelper(FixedDepthSearcher &s,int d,ProofDisproof& p)
	: searcher(s),depth(d),pdp(p)
      {
      }
      void operator()(Position p)
      {
	assert(move.isNormal());
	pdp=searcher.hasEscapeMove<P>(move,depth-1);
	//	std::cerr << state << std::endl << pdp << std::endl;
      }
    };

    template <Player P>
    ProofDisproof 
    FixedDepthSearcher::hasCheckmateMove(int depth)
    {
      if (depth==0)
	{
	  addCount();
	  const Position targetKing
	    = state.template getKingPosition<PlayerTraits<P>::opponent>();
	  move_action::Count moveCount;
	  move_generator::AddEffect<P,true>::generate
	    (state,targetKing,moveCount);
	  return ProofDisproof(1,moveCount.count);
	}
      else
	{
	  addCount();
	  const Position targetKing
	    = state.template getKingPosition<PlayerTraits<P>::opponent>();
	  MoveVector moves;
	  move_action::Store store(moves);
	  //	  move_action::SafeFilter<P,SimpleState,move_action::Store> safe(state,store);
	  move_generator::AddEffect<P,true>::generate
	    (state,targetKing,store);
	  if (moves.size()==0)
	    return ProofDisproof::NoCheckmate();
	  typedef FixedAttackHelper<P> helper_t;
	  ProofDisproof pdp;
	  helper_t helper(*this,depth,pdp);
	  helper.move=moves[0];
	  ApplyMove<P>::doUndoMove(state,moves[0],helper);
	  //	  pdp=helper.pdp;
	  int minProof=pdp.proof();
	  if (minProof==0) {return ProofDisproof::Checkmate();}
	  int sumDisproof=pdp.disproof();
	  for(size_t i=1;i<moves.size();i++){
	    helper.move=moves[i];
	    ApplyMove<P>::doUndoMove(state,moves[i],helper);
	    //	    pdp=helper.pdp;
	    //	std::cerr << moves[i] << "," << pdp << std::endl;
	    int proof=pdp.proof();
	    if (proof<minProof){
	      if (proof==0) return ProofDisproof::Checkmate();
	      minProof=proof;
	    }
	    sumDisproof+=pdp.disproof();
	  }
	  return ProofDisproof(minProof,sumDisproof);
	}
    }

    /**
     * Pは動かす側ではなく攻撃側
     */
    template<Player P>
    struct FixedDefenseHelper{
      FixedDepthSearcher &searcher;
      int depth;
      ProofDisproof& pdp;
      FixedDefenseHelper(FixedDepthSearcher &s,int d,ProofDisproof& p) 
	: searcher(s),depth(d),pdp(p)
      {
      }
      void operator()(Position p)
      {
	pdp=searcher.hasCheckmateMove<P>(depth-1);
	//	std::cerr << state << std::endl << pdp << std::endl;
      }
    };

    template <Player P>
    ProofDisproof 
    FixedDepthSearcher::hasEscapeMove(Move lastMove,int depth)
    {
      if (depth==0)
	{
	  addCount();
	  const Position attackerKing
	    = state.template getKingPosition<P>();
	  /**
	   * 直前の攻め方の手が自殺手
	   */
	  if (state.hasEffectBy<PlayerTraits<P>::opponent>(attackerKing))
	    return ProofDisproof::NoCheckmate();
	  const Position targetKing
	    = state.template getKingPosition<PlayerTraits<P>::opponent>();
	  assert(state.hasEffectBy<P>(targetKing));
#if 0
	  move_action::Count moveCount;
	  move_generator::Escape<PlayerTraits<P>::opponent,SimpleState,move_action::Count>::generateKingEscape(state,lastMove,moveCount);
	  if (moveCount.count==0){
	    if (lastMove.isDrop() && lastMove.ptype()==PAWN)
	      return ProofDisproof::PawnCheckmate();
	    return ProofDisproof::NoEscape();
	  }
	  return ProofDisproof(moveCount.count,1);
#else
	  effect::Liberty8<PlayerTraits<P>::opponent> libertyKing(state,targetKing);
	  int c=libertyKing.count();
	  if (c>0){
	    //	    std::cerr << "(" << c << "," << "1)" << std::endl;
	    return ProofDisproof(c,1);
	  }
	  Piece p=state.getPieceAt(targetKing);
	  Piece attackerPiece;
	  state.template lastMoveIsCheck<PlayerTraits<P>::opponent>(lastMove,attackerPiece);
	  move_action::Count moveCount;
	  Position attackFrom=attackerPiece.position();
	  typedef move_action::NotKingOpenFilter<PlayerTraits<P>::opponent,SimpleState,move_action::Count> safe_filter_t;

	  safe_filter_t safe_action(state,moveCount);
	  typedef move_generator::Escape<PlayerTraits<P>::opponent,SimpleState,move_action::Count> escape_t;
	  escape_t::generateCaptureKing( state,p, attackFrom, safe_action );

	  escape_t::generateBlockingKing(state,p,attackFrom,moveCount,safe_action);

	  if (moveCount.count==0){
	    if (lastMove.isDrop() && lastMove.ptype()==PAWN)
	      return ProofDisproof::PawnCheckmate();
	    return ProofDisproof::NoEscape();
	  }
	  //	  std::cerr << "(" << moveCount.count << "," << "1)" << std::endl;
	  return ProofDisproof(moveCount.count,1);
#endif
	}
      else{
	addCount();
#if 0
	std::cerr << "hasEscapeMove<" << P << "," << Depth << ">(state=" <<
	  std::endl << state << std::endl << 
	  "lastMove=" << lastMove << std::endl;
#endif
	/**
	 * 直前の攻め方の手が自殺手
	 */
	const Position attackerKing
	  = state.template getKingPosition<P>();
	if (state.hasEffectBy<PlayerTraits<P>::opponent>(attackerKing)){
	  //	std::cerr << "attacker's suicide move " << std::endl;
	  return ProofDisproof::NoCheckmate();
	}
#ifndef NDEBUG
	const Position targetKing
	  = state.template getKingPosition<PlayerTraits<P>::opponent>();
#endif
	assert(state.hasEffectBy<P>(targetKing));
	MoveVector moves;
	move_action::Store store(moves);
	move_generator::Escape<PlayerTraits<P>::opponent,SimpleState,move_action::Store>::generateKingEscape(state,lastMove,store);
	if (moves.size()==0){
	  if (lastMove.isDrop() && lastMove.ptype()==PAWN)
	    return ProofDisproof::PawnCheckmate();
	  return ProofDisproof::NoEscape();
	}
	typedef FixedDefenseHelper<P> helper_t;
	ProofDisproof pdp;
	helper_t helper(*this,depth,pdp);
	ApplyMove<PlayerTraits<P>::opponent>::doUndoMove(state,moves[0],helper);
	int minDisproof=pdp.disproof();
	if (minDisproof==0) {return ProofDisproof::NoCheckmate();}
	int sumProof=pdp.proof();
	for(size_t i=1;i<moves.size();i++){
	  ApplyMove<PlayerTraits<P>::opponent>::doUndoMove(state,moves[i],helper);
	  //	  ProofDisproof pdp=helper.pdp;
	  int disproof=pdp.disproof();
	  if (disproof<minDisproof){
	    if (disproof==0) return ProofDisproof::NoCheckmate();
	    minDisproof=disproof;
	  }
	  sumProof+=pdp.proof();
	}
	//	std::cerr << "(" << sumProof << "," << minDisproof << ")" << std::endl;
	return ProofDisproof(sumProof,minDisproof);
      }
    }

  }
}
#endif /* _CHECKMATE_FIXED_DEPTH_SERCHER_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
