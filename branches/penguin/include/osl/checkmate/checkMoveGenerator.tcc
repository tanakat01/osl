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
#include "osl/move_classifier/moveAdaptor.h"
#include "osl/container/moveVector.h"
#include <cassert>
#include <iostream>

// TODO: 専用の move_action を作って高速化する

template <osl::Player P>
template <class State>
void osl::checkmate::
CheckMoveGenerator<P>::generateAttack(const State& state, CheckMoveList& out,
				      Move lastMove)
{
  using namespace move_classifier;
  check_assert(out.empty());
  typedef typename State::effect_state_t effect_state_t;
  const Position targetKing
    = state.template getKingPosition<PlayerTraits<P>::opponent>();
  Piece attackerPiece;
  const bool counterCheck = 
    state.template lastMoveIsCheck<P>(lastMove, attackerPiece);
  MoveVector moves;
  {
    if (counterCheck)
    {
#if 0
      // 速いと思われるがコードサイズは1割増える
      move_action::Store store(moves);
      typedef move_action::CheckFilter<P,effect_state_t,move_action::Store> check_filter_t;
      check_filter_t checkFilter(state,store);
      move_generator::Escape<P,effect_state_t,check_filter_t>::
	generateKingEscape(state, lastMove, checkFilter);
#else
      MoveVector escape;
      move_action::Store store(escape);
      move_generator::Escape<P,effect_state_t,move_action::Store>::
	generateKingEscape(state, lastMove, store);
      for (size_t i=0; i<escape.size(); ++i)
      {
	if (MoveAdaptor<Check<P> >::isMember(state, escape[i]))
	  moves.push_back(escape[i]);
      }
#endif
    }
    else
    {
      move_action::Store store(moves);
      typedef move_action::SafeFilter<P,effect_state_t,move_action::Store> safe_filter_t;
      safe_filter_t safeFilter(state,store);
      move_generator::AddEffect<P,true>::generate
	(static_cast<const effect_state_t&>(state),targetKing,safeFilter);
    }
  }
  
  out.reserve(moves.size());
  for (size_t i=0; i<moves.size(); ++i)
  {
    CheckMove new_move(moves[i]);
    const Position from = moves[i].from();
    if (! from.isPieceStand())
    {
      const Ptype ptype = moves[i].ptype();
      const Position to = moves[i].to();
      // 自殺手はfilter済み
      // 本来はSafeMoveは王手のかかった状況でしか使えないはずだが，
      // たまたま正しく動くはず
      check_assert((SafeMove<P>::
		    isMember(state, ptype, from, to)
		    || (std::cerr << moves[i] <<"\n", 0)));
#ifdef PAWN_CHECKMATE_SENSITIVE
      if (PawnCheckmateMoves::effectiveOnlyIfPawnCheckmate<P>(ptype, from, to))
      {
	new_move.flags = MoveFlags::NoPromote;
      }
#endif
    }
#ifdef DELAY_SACRIFICE
    const Position to = moves[i].to();
    const Ptype capturePtype = moves[i].capturePtype();
    if ((capturePtype == PTYPE_EMPTY) && state.hasEffectBy(alt(P),to))
    {
      if ((from.isPieceStand() && (! state.hasEffectBy(P,to)))
	  || (!from.isPieceStand()
	      && (! state.hasEffectNotBy(P,state.getPieceOnBoard(from),to))))
      {
	new_move.flags.set(MoveFlags::SacrificeAttack);
      }
    }
#endif
    check_assert(std::find(moves.begin(), moves.begin()+=i, moves[i])
		 == (moves.begin()+=i)); // unique moves
    out.push_back(new_move);
  }
}

namespace osl
{
  namespace checkmate
  {
    template <class State>
    Ptype getCheapestDrop(Player turn, const State& state)
    {
      if (state.hasPieceOnStand(turn, PAWN))
	return PAWN;
      if (state.hasPieceOnStand(turn, LANCE))
	return LANCE;
      if (state.hasPieceOnStand(turn, KNIGHT))
	return KNIGHT;
      if (state.hasPieceOnStand(turn, SILVER))
	return SILVER;
      if (state.hasPieceOnStand(turn, GOLD))
	return GOLD;
      if (state.hasPieceOnStand(turn, BISHOP))
	return BISHOP;
      if (state.hasPieceOnStand(turn, ROOK))
	return ROOK;
      return PTYPE_EMPTY;
    }
    template <class State>
    Ptype getSecondCheapestDrop(Player turn, const State& state,
				Ptype cheapest)
    {
      if (cheapest == PAWN)
      {
	if (state.hasPieceOnStand(turn, LANCE))
	  return LANCE;
	if (state.hasPieceOnStand(turn, KNIGHT))
	  return KNIGHT;
	if (state.hasPieceOnStand(turn, SILVER))
	  return SILVER;
	if (state.hasPieceOnStand(turn, GOLD))
	  return GOLD;
	if (state.hasPieceOnStand(turn, BISHOP))
	  return BISHOP;
	if (state.hasPieceOnStand(turn, ROOK))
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
    const Position to = m.to();
    const Position from = m.from();
    const Ptype ptype = m.ptype();
    if (from.isPieceStand())
    {
#ifdef DELAY_INTERPOSE
      if (((ptype != cheapest)
	   && (ptype != secondCheapest))
	  || ((! state.hasEffectBy(alt(P), to))	// 自分の利きがない
	      && (! state.hasMultipleEffectBy(P, to))))	// 焦点でもない
	cm.flags = MoveFlags::BlockingBySacrifice;
#endif
    }
    else 
    {  
      if (! move_classifier::SafeMove<PlayerTraits<P>::opponent>
	  ::isMember(state, ptype, from, to))
	continue;
#ifdef DELAY_INTERPOSE
      if ((ptype != KING)
	  && (m.capturePtype() == PTYPE_EMPTY)
	  && (! state.hasEffectNotBy(alt(P), state.getPieceOnBoard(from), to)))
      {
	// 駒を動かす中合
	cm.flags = MoveFlags::BlockingBySacrifice;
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
