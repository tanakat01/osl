/* fixedDepthSearcher.tcc
 */
#ifndef _CHECKMATE_FIXED_DEPTH_SERCHER_TCC
#define _CHECKMATE_FIXED_DEPTH_SERCHER_TCC
#include "osl/moveVector.h"
#include "osl/move_action/store.h"
#include "osl/move_action/count.h"
#include "osl/move_action/safeFilter.h"
#include "osl/move_generator/addEffect.tcc"
#include "osl/move_generator/escape.tcc"
#include "osl/move_generator/capture.tcc"
#include "osl/move_generator/open.tcc"
#include "osl/applyMove.h"
#include "osl/checkmate/fixedDepthSearcher.h"
#include "osl/liberty8.h"
#include <iostream>

namespace osl
{
  namespace checkmate{
    template<Player P>
    struct FixedAttackHelper{
      FixedDepthSearcher &searcher;
      Move move;
      int depth;
      ProofDisProof& pdp;
      FixedAttackHelper(FixedDepthSearcher &s,int d,ProofDisProof& p)
	: searcher(s),depth(d),pdp(p)
      {
      }
      void operator()(Position p)
      {
	assert(move!=MOVE_INVALID);
	pdp=searcher.hasEscapeMove<P>(move,depth-1);
	//	std::cerr << state << std::endl << pdp << std::endl;
      }
    };

    template <Player P>
    ProofDisProof 
    FixedDepthSearcher::hasCheckmateMove(int depth)
    {
      if(depth==0)
	{
	  addCount();
	  const Position targetKing
	    = state.template getKingPosition<PlayerTraits<P>::opponent>();
	  move_action::Count moveCount;
	  move_generator::AddEffect<P,true>::generate
	    (state,targetKing,moveCount);
	  return makeProofDisProof(1,moveCount.count);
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
	  if(moves.size()==0)
	    return NoCheckMate;
	  typedef FixedAttackHelper<P> helper_t;
	  ProofDisProof pdp;
	  helper_t helper(*this,depth,pdp);
	  helper.move=moves[0];
	  ApplyMove<P>::doUndoMove(state,moves[0],helper);
	  //	  pdp=helper.pdp;
	  int minProof=getProof(pdp);
	  if(minProof==0) {return CheckMate;}
	  int sumDisProof=getDisProof(pdp);
	  for(size_t i=1;i<moves.size();i++){
	    helper.move=moves[i];
	    ApplyMove<P>::doUndoMove(state,moves[i],helper);
	    //	    pdp=helper.pdp;
	    //	std::cerr << moves[i] << "," << pdp << std::endl;
	    int proof=getProof(pdp);
	    if(proof<minProof){
	      if(proof==0) return CheckMate;
	      minProof=proof;
	    }
	    sumDisProof+=getDisProof(pdp);
	  }
	  return makeProofDisProof(minProof,sumDisProof);
	}
    }

    /**
     * Pは動かす側ではなく攻撃側
     */
    template<Player P>
    struct FixedDefenseHelper{
      FixedDepthSearcher &searcher;
      int depth;
      ProofDisProof& pdp;
      FixedDefenseHelper(FixedDepthSearcher &s,int d,ProofDisProof& p) 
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
    ProofDisProof 
    FixedDepthSearcher::hasEscapeMove(Move lastMove,int depth)
    {
      if(depth==0)
	{
	  addCount();
	  const Position attackerKing
	    = state.template getKingPosition<P>();
	  /**
	   * 直前の攻め方の手が自殺手
	   */
	  if(state.hasEffectBy<PlayerTraits<P>::opponent>(attackerKing))
	    return NoCheckMate;
	  const Position targetKing
	    = state.template getKingPosition<PlayerTraits<P>::opponent>();
	  assert(state.hasEffectBy<P>(targetKing));
#if 0
	  move_action::Count moveCount;
	  move_generator::Escape<PlayerTraits<P>::opponent,SimpleState,move_action::Count>::generateKingEscape(state,lastMove,moveCount);
	  if(moveCount.count==0){
	    if(isOffBoard(getFrom(lastMove)) && getPtype(lastMove)==PAWN)
	      return PawnCheckMate;
	    return NoEscape;
	  }
	  return makeProofDisProof(moveCount.count,1);
#else
	  Liberty8<PlayerTraits<P>::opponent> libertyKing(state,targetKing);
	  int c=libertyKing.count();
	  if(c>0){
	    //	    std::cerr << "(" << c << "," << "1)" << std::endl;
	    return makeProofDisProof(c,1);
	  }
	  Piece p=state.getPieceAt(targetKing);
	  Piece attackerPiece;
	  state.template lastMoveIsCheck<PlayerTraits<P>::opponent>(lastMove,attackerPiece);
	  move_action::Count moveCount;
	  Position attackFrom=getPosition(attackerPiece);
	  typedef move_action::NotKingOpenFilter<PlayerTraits<P>::opponent,SimpleState,move_action::Count> safe_filter_t;

	  safe_filter_t safe_action(state,moveCount);
	  typedef move_generator::Escape<PlayerTraits<P>::opponent,SimpleState,move_action::Count> escape_t;
	  escape_t::generateCaptureKing( state,p, attackFrom, safe_action );

	  escape_t::generateBlockingKing(state,p,attackFrom,moveCount,safe_action);

	  if(moveCount.count==0){
	    if(isOffBoard(getFrom(lastMove)) && getPtype(lastMove)==PAWN)
	      return PawnCheckMate;
	    return NoEscape;
	  }
	  //	  std::cerr << "(" << moveCount.count << "," << "1)" << std::endl;
	  return makeProofDisProof(moveCount.count,1);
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
	if(state.hasEffectBy<PlayerTraits<P>::opponent>(attackerKing)){
	  //	std::cerr << "attacker's suicide move " << std::endl;
	  return NoCheckMate;
	}
#ifndef NDEBUG
	const Position targetKing
	  = state.template getKingPosition<PlayerTraits<P>::opponent>();
#endif
	assert(state.hasEffectBy<P>(targetKing));
	MoveVector moves;
	move_action::Store store(moves);
	move_generator::Escape<PlayerTraits<P>::opponent,SimpleState,move_action::Store>::generateKingEscape(state,lastMove,store);
	if(moves.size()==0){
	  if(isOffBoard(getFrom(lastMove)) && getPtype(lastMove)==PAWN)
	    return PawnCheckMate;
	  return NoEscape;
	}
	typedef FixedDefenseHelper<P> helper_t;
	ProofDisProof pdp;
	helper_t helper(*this,depth,pdp);
	ApplyMove<PlayerTraits<P>::opponent>::doUndoMove(state,moves[0],helper);
	int minDisProof=getDisProof(pdp);
	if(minDisProof==0) {return NoCheckMate;}
	int sumProof=getProof(pdp);
	for(size_t i=1;i<moves.size();i++){
	  ApplyMove<PlayerTraits<P>::opponent>::doUndoMove(state,moves[i],helper);
	  //	  ProofDisProof pdp=helper.pdp;
	  int disProof=getDisProof(pdp);
	  if(disProof<minDisProof){
	    if(disProof==0) return NoCheckMate;
	    minDisProof=disProof;
	  }
	  sumProof+=getProof(pdp);
	}
	//	std::cerr << "(" << sumProof << "," << minDisProof << ")" << std::endl;
	return makeProofDisProof(sumProof,minDisProof);
      }
    }

  }
}
#endif /* _CHECKMATE_FIXED_DEPTH_SERCHER_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
