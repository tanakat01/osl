/* checkMoveGenerator.tcc
 */
#ifndef _CHECKMOVEGENERATOR_TCC
#define _CHECKMOVEGENERATOR_TCC

#include "osl/checkmate/checkMoveGenerator.h"
#include "osl/checkmate/checkMoveList.h"
#include "osl/checkmate/checkAssert.h"
#include "osl/checkmate/pawnCheckmateMoves.h"
#include "osl/move_generator/escape.h"
#include "osl/move_generator/addEffect.h"
#include "osl/move_action/store.h"
#include "osl/move_action/safeFilter.h"
#include "osl/move_action/checkFilter.h"
#include "osl/move_classifier/check.h"
#include "osl/moveVector.h"
#include <cassert>

// TODO: 専用の move_action を作って高速化する

template <osl::Player P>
template <class State>
void osl::checkmate::
CheckMoveGenerator<P>::generateAttack(const State& state, CheckMoveList& out,
				      Move lastMove)
{
  check_assert(out.empty());
  typedef typename State::effect_state_t effect_state_t;
  typedef const typename State::pawn_mask_state_t pawn_mask_state_t;
  const Position targetKing
    = state.template getKingPosition<PlayerTraits<P>::opponent>();
  Piece attackerPiece;
  const bool counterCheck = 
    state.template lastMoveIsCheck<P>(lastMove, attackerPiece);
  MoveVector moves;
  {
    if (counterCheck)
    {
#if 1
#  if 0
      move_action::Store storeEscape(moves);
      typedef move_action::CheckFilter<P,effect_state_t,move_action::Store> check_filter_t;
      check_filter_t checkFilter(state,storeEscape);
      move_generator::Escape<P,effect_state_t,check_filter_t>::
	generateKingEscape(state, lastMove, checkFilter);
#  else
      MoveVector escape;
      move_action::Store storeEscape(escape);
      move_generator::Escape<P,effect_state_t,move_action::Store>::
	generateKingEscape(state, lastMove, storeEscape);
      for (size_t i=0; i<escape.size(); ++i)
      {
	if (move_classifier::Check<P>::isCheck
	    (state, getPtype(escape[i]), getFrom(escape[i]), getTo(escape[i])))
	  moves.push_back(escape[i]);
      }
#  endif
#else
      // 古いバージョン
      // TODO: 効率をなんとかする
      MoveVector attack;
      move_action::Store storeAttack(attack);
      move_generator::AddEffect<P,true>::generate
	(static_cast<pawn_mask_state_t&>(state),targetKing,storeAttack);
      MoveVector escape;
      move_action::Store storeEscape(escape);
      move_generator::Escape<P,effect_state_t,move_action::Store>::
	generateKingEscape(state, lastMove, storeEscape);
      for (size_t i=0; i<escape.size(); ++i)
      {
	if (attack.isMember(escape[i]))
	  moves.push_back(escape[i]);
      }
#endif
    }
    else
    {
      move_action::Store storeEscape(moves);
#if 1
      typedef move_action::SafeFilter<P,effect_state_t,move_action::Store> safe_filter_t;
      safe_filter_t safeFilter(state,storeEscape);
      move_generator::AddEffect<P,true>::generate
	(static_cast<pawn_mask_state_t&>(state),targetKing,safeFilter);
#else
      move_generator::AddEffect<P,true>::generate
	(static_cast<pawn_mask_state_t&>(state),targetKing,safeFilter);
#endif
    }
  }
  
  out.reserve(moves.size());
  for (size_t i=0; i<moves.size(); ++i)
  {
    CheckMove newMove(moves[i]);
    const Position from = getFrom(moves[i]);
    if (! isOffBoard(from))
    {
      const Ptype ptype = getPtype(moves[i]);
      const Position to = getTo(moves[i]);
#if 1
      // 自殺手はfilter済み
      // 本来はSafeMoveは王手のかかった状況でしか使えないはずだが，
      // たまたま正しく動くはず
      assert ((move_classifier::SafeMove<P>::isSafeMove(state, ptype, from, to)));
#else
      if (! move_classifier::SafeMove<P>::isSafeMove(state, ptype, from, to))
	continue;
#endif
#ifdef PAWN_CHECKMATE_SENSITIVE
      if (PawnCheckmateMoves::effectiveOnlyIfPawnCheckmate<P>(ptype, from, to))
      {
	newMove.flags = MoveFlags::NoPromote;
      }
#endif
    }
#ifdef DELAY_SACRIFICE
    const Position to = getTo(moves[i]);
    const Ptype capturePtype = getCapturePtype(moves[i]);
    if ((capturePtype == PTYPE_EMPTY) && state.hasEffectBy(alt(P),to))
    {
      if ((isOffBoard(from) && (! state.hasEffectBy(P,to)))
	  || (!isOffBoard(from)
	      && (! state.hasEffectNotBy(P,state.getPieceOnBoard(from),to))))
      {
	newMove.flags.set(MoveFlags::Sacrifice);
      }
    }
#endif
    check_assert(std::find(moves.begin(), moves.begin()+=i, moves[i])
		 == (moves.begin()+=i)); // unique moves
    out.push_back(newMove);
  }
}

namespace osl
{
  namespace checkmate
  {
    template <class State>
    Ptype getCheapestDrop(Player turn, const State& state)
    {
      if (state.hasOffBoard(turn, PAWN))
	return PAWN;
      if (state.hasOffBoard(turn, LANCE))
	return LANCE;
      if (state.hasOffBoard(turn, KNIGHT))
	return KNIGHT;
      if (state.hasOffBoard(turn, SILVER))
	return SILVER;
      if (state.hasOffBoard(turn, GOLD))
	return GOLD;
      if (state.hasOffBoard(turn, BISHOP))
	return BISHOP;
      if (state.hasOffBoard(turn, ROOK))
	return ROOK;
      return PTYPE_EMPTY;
    }
    template <class State>
    Ptype getSecondCheapestDrop(Player turn, const State& state,
				Ptype cheapest)
    {
      if (cheapest == PAWN)
      {
	if (state.hasOffBoard(turn, LANCE))
	  return LANCE;
	if (state.hasOffBoard(turn, KNIGHT))
	  return KNIGHT;
	if (state.hasOffBoard(turn, SILVER))
	  return SILVER;
	if (state.hasOffBoard(turn, GOLD))
	  return GOLD;
	if (state.hasOffBoard(turn, BISHOP))
	  return BISHOP;
	if (state.hasOffBoard(turn, ROOK))
	  return ROOK;
      }
      return PTYPE_EMPTY;
    }
  }
}

template <osl::Player P>
template <class State>
void osl::checkmate::
CheckMoveGenerator<P>::generateEscape(const State& state, CheckMoveList& out,
				      Move lastMove)
{
  MoveVector moves;
  {
    typedef typename State::effect_state_t effect_state_t;
    move_action::Store store(moves);
    move_generator::Escape<PlayerTraits<P>::opponent,effect_state_t,move_action::Store>::
      generateKingEscape(state, lastMove, store);
  }
  assert(out.empty());
  out.reserve(moves.size());
#ifdef DELAY_INTERPOSE
  const Ptype cheapest = getCheapestDrop(alt(P), state);
  const Ptype secondCheapest = getSecondCheapestDrop(alt(P), state, cheapest);
#endif
  for (size_t i=0; i<moves.size(); ++i)
  {
    const Move m = moves[i];
    CheckMove cm(m);
    const Position to = getTo(m);
    const Position from = getFrom(m);
    const Ptype ptype = getPtype(m);
    if (isOffBoard(from))
    {
#ifdef DELAY_INTERPOSE
      if (((ptype != cheapest)
	   && (ptype != secondCheapest))
	  || ((! state.hasEffectBy(alt(P), to))	// 自分の利きがない
	      && (! state.hasMultipleEffectBy(P, to))))	// 焦点でもない
	cm.flags = MoveFlags::Interpose;
#endif
    }
    else 
    {  
      if (! move_classifier::SafeMove<PlayerTraits<P>::opponent>
	  ::isSafeMove(state, ptype, from, to))
	continue;
#ifdef DELAY_INTERPOSE
      if ((ptype != KING)
	  && (getCapturePtype(m) == PTYPE_EMPTY)
	  && (! state.hasEffectNotBy(alt(P), state.getPieceOnBoard(from), to)))
      {
	// 駒を動かす中合
	cm.flags = MoveFlags::Interpose;
      }
#endif
    }
    out.push_back(cm);
  }
}

#endif /* _CHECKMOVEGENERATOR_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
