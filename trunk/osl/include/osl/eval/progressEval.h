/* progressEval.h
 */
#ifndef EVAL_PROGRESSEVAL_H
#define EVAL_PROGRESSEVAL_H

#include "osl/effect_util/pin.h"
#include "osl/eval/pieceEval.h"
#include "osl/eval/minorPieceBonus.h"
#include "osl/eval/ppair/piecePairPieceEval.h"
#include "osl/eval/endgame/attackDefense.h"
#include "osl/progress/effect5x3.h"
#include "osl/progress/effect5x3d.h"
#include "osl/progress/progress32.h"
#include "osl/state/numEffectState.h"
#include <boost/static_assert.hpp>
namespace osl
{
  namespace eval
  {
    /**
     * 序盤と終盤の内分を使う評価関数.
     * 必要ができれば，序盤と終盤の評価関数をtemplate parameterにする．
     */
    class ProgressEval
    {
    public:
      typedef PiecePairPieceEval opening_eval_t;
      typedef endgame::AttackDefense endgame_eval_t;
      typedef progress::Effect5x3 progress_t;
      typedef progress::Effect5x3d defense_t;
    private:
      opening_eval_t opening_eval;
      endgame_eval_t endgame_eval;
      progress_t current_progress;
      defense_t defense_effect;
      MinorPieceBonus minor_piece_bonus;
      int pin_bonus;
      // Records pinned pieces of a player, not the opponent's
      // (owner of pieces == player)
      CArray<PieceMask, 2> pin_mask;
      enum{
	INVALID=EvalTraits<BLACK>::MAX_VALUE+1,
      };
      mutable int cache;
    public:
      ProgressEval(const NumEffectState& state) 
	: opening_eval(state), endgame_eval(state),
	  current_progress(state), defense_effect(state),
	  minor_piece_bonus(state), cache(INVALID)
      {
	pin_bonus = calculatePinBonus(state);
	assert(initialized());
      }
      void changeTurn() {}
      static bool initialized() 
      { 
	return opening_eval_t::initialized();
      } 
      static bool setUp(const char *filename)
      {
	return opening_eval_t::setUp(filename);
      }
      static bool setUp()
      {
	return opening_eval_t::setUp();
      }

      /** roundup は 2^n であること */
      static const int ROUND_UP = 64;
      /** 危険度ペナルティの16倍 */
      static int attackBonusT16(Progress16 black, Progress16 white) 
      {
	return 
	  (white.value() - black.value())
	  * (PtypeEvalTraits<BISHOP>::val * 2 + PtypeEvalTraits<PAWN>::val * 4);
      }
      /** 守備ボーナスの16倍 */
      static int defenseBonusT16(Progress16 black_defense, Progress16 white_defense) 
      {
	return
	  (black_defense.value() - white_defense.value()) 
	  * PtypeEvalTraits<BISHOP>::val;
      }
      static int composeValue(int value_opening, int value_endgame, 
			      Progress16 progress16,
			      Progress16 black,
			      Progress16 white,
			      Progress16 black_defense,
			      Progress16 white_defense,
			      int minor_piece_bonus,
			      int pin_bonus)
      {
	BOOST_STATIC_ASSERT(((PtypeEvalTraits<BISHOP>::val * 2 + PtypeEvalTraits<PAWN>::val) %  16) == 0);
	BOOST_STATIC_ASSERT((PtypeEvalTraits<PAWN>::val % 32) == 0);
	assert(progress16.isValid());
	assert(black.isValid());
	assert(white.isValid());
	assert(value_opening % 2 == 0);
	assert(value_endgame % 2 == 0);
	
	/*
	  value_opening * (16 - progress16) + value_endgame * progress16
	  + bonus * (white_progress - black_progress) * prorgress16 / 16 */
	int result = value_opening*16 + 
	  progress16.value() * (value_endgame-value_opening +
				(attackBonusT16(black, white) +
				 defenseBonusT16(black_defense, white_defense))
				/ 16);

	result += minor_piece_bonus;
	result += pin_bonus * progress16.value() / 16;
	result &= ~(ROUND_UP-1);
	assert(result % 2 == 0);
	return result;
      }
      const Progress16 progress16() const { return current_progress.progress16(); }
      void invalidateCache(){ 
	cache=INVALID;
      }
      int value() const
      {
	if(cache!=INVALID){
	  return cache;
	}
	else{
	  cache=composeValue(opening_eval.value(), endgame_eval.value(), 
			     progress16(), current_progress.progress16(BLACK),
			     current_progress.progress16(WHITE),
			     defense_effect.progress16(BLACK),
			     defense_effect.progress16(WHITE),
			     minor_piece_bonus.value(progress16()),
			     pin_bonus);
	  return cache;
	}
      }
      const Progress32 progress32() const { 
	return Progress32(current_progress.progress16(BLACK).value()
			  + current_progress.progress16(WHITE).value()); 
      }
      static void setValues(const SimpleState&, Progress16 progress16,
			    container::PieceValues&);
      static void setValues(const SimpleState& s, container::PieceValues& o);

      int expect(const NumEffectState& state, Move move) const {
	if (move.isPass())
	  return value();
	progress_t new_progress = current_progress.expect(state, move);
	return composeValue(opening_eval.expect(state, move), endgame_eval.expect(state, move), 
			    progress16(), new_progress.progress16(BLACK),
			    new_progress.progress16(WHITE),
			    defense_effect.progress16(BLACK),
			    defense_effect.progress16(WHITE),
			    minor_piece_bonus.value(progress16()),
			    pin_bonus);
      }
      void update(const NumEffectState& new_state, Move last_move)
      {
	if (last_move.isPass())
	  return;
	opening_eval.update(new_state, last_move);
	endgame_eval.update(new_state, last_move);
	current_progress.update(new_state, last_move);
	defense_effect.update(new_state, last_move);
	minor_piece_bonus.update(new_state, last_move);
	pin_bonus = calculatePinBonus(new_state);
	invalidateCache();
      }
    public:
      static int infty()
      {
	assert(endgame_eval_t::infty() <= opening_eval_t::infty());
	// 序盤を使用
	return composeValue(opening_eval_t::infty(), 0, Progress16(0),
			    Progress16(0), Progress16(0), Progress16(0),
			    Progress16(0), 0, 0);
      }

      static int captureValue(PtypeO ptypeO)
      {
	// 序盤を使用
	return composeValue(opening_eval_t::captureValue(ptypeO), 0, 
			    Progress16(0), Progress16(0), Progress16(0),
			    Progress16(0), Progress16(0), 0, 0);
      }

      const PieceMask pins(Player player) const { 
	return pin_mask[playerToIndex(player)]; 
      }
      // for debug
      int minorPieceValue() const { 
	return minor_piece_bonus.value(progress16()); 
      }
      int openingValue() const { return opening_eval.value(); }
      int endgameValue() const { return endgame_eval.value(); }

      // public for debugging purpose only
      // also updates pin_mask
      int calculatePinBonus(const NumEffectState& state)
      {
	int bonus = 0;
	const Piece black_king = state.getKingPiece<BLACK>();
	const Piece white_king = state.getKingPiece<WHITE>();
	osl::container::PieceMask white_mask =
	  pin_mask[playerToIndex(WHITE)] =
	  osl::effect_util::Pin::make(state, WHITE);
	while (white_mask.any())
	{
	  const Piece piece = state.getPieceOf(white_mask.takeOneBit());
	  bonus -= endgame_eval.valueOf(
	    black_king, white_king,
	    piece) / 4;
	}

	osl::container::PieceMask black_mask =
	  pin_mask[playerToIndex(BLACK)] = 
	  osl::effect_util::Pin::make(state, BLACK);
	while (black_mask.any())
	{
	  const Piece piece = state.getPieceOf(black_mask.takeOneBit());
	  bonus -= endgame_eval.valueOf(
	    black_king, white_king,
	    piece) / 4;
	}
	
	return bonus;
      }

      int attackBonus() const
      {
	return progress16().value()
	  * attackBonusT16(current_progress.progress16(BLACK),
			   current_progress.progress16(WHITE))
	  / 16;
      }
      int defenseBonus() const
      {
	return progress16().value()
	  * defenseBonusT16(defense_effect.progress16(BLACK),
			    defense_effect.progress16(WHITE)) 
	  / 16;
      }

    };

  } // namespace eval
} // namespace osl

#endif /* EVAL_PROGRESSEVAL_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
