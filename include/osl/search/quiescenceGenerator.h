/* quiescenceGenerator.h
 */
#ifndef QUIESCENCEGENERATOR_H
#define QUIESCENCEGENERATOR_H

#include "osl/search/shouldPromoteCut.h"
#include "osl/move_generator/addEffect.h"
#include "osl/move_generator/capture.h"
#include "osl/move_generator/escape.h"
#include "osl/move_generator/promote.h"
#include "osl/move_action/store.h"
#include "osl/effect_util/additionalEffect.h"
#include "osl/state/numEffectState.h"

namespace osl
{
  namespace search
  {
    /**
     * QuiescenceSearch で使う指手生成
     */
    template <Player P>
    struct QuiescenceGenerator
    {
      /**
       * P が敵の PTYPE を取る手を生成する．
       * @param dont_capture これを取る手は除く
       */
      template <Ptype PTYPE, bool has_dont_capture>
      static void capture(const NumEffectState&,
				  MoveVector& moves, Piece dont_capture);
      /**
       * P が敵の target を取る手を生成する．
       */
      static void capture(const NumEffectState&,
				  Piece target, MoveVector& moves);
      static void promote(const NumEffectState&, MoveVector& moves);
      template <Ptype PTYPE>
      static void promote(const NumEffectState&, MoveVector& moves);
      static void check(const NumEffectState&, MoveVector& moves);
      static void escape(const NumEffectState& state, MoveVector& moves); 

      struct CaptureGenerator
      {
	const NumEffectState *state;
	MoveVector& out;
	void operator()(Piece target_piece)
	{
	  QuiescenceGenerator<P>::capture(*state, target_piece, out);
	}
      };
      struct CaptureGeneratorWithCheck
      {
	const NumEffectState *state;
	MoveVector& out;
	Piece dont_capture;
	void operator()(Piece target_piece)
	{
	  if (target_piece != dont_capture)
	    QuiescenceGenerator<P>::capture(*state, target_piece, out);
	}
      };
    };
  } // namespace search
} // namespace osl




template <osl::Player P> 
inline
void osl::search::QuiescenceGenerator<P>::
capture(const NumEffectState& state, Piece target, MoveVector& moves)
{
  using namespace move_action;
  MoveVector all_moves;
  Store store(all_moves);
  move_generator::Capture<P>::generate(state, target.position(), store);
  for (MoveVector::const_iterator p=all_moves.begin(); p!=all_moves.end(); ++p)
  {
    if (ShouldPromoteCut::canIgnoreMove<P>(*p))
      continue;
    moves.push_back(*p);
  }
}

template <osl::Player P> 
template <osl::Ptype PTYPE, bool has_dont_capture> 
inline
void osl::search::QuiescenceGenerator<P>::
capture(const NumEffectState& state, MoveVector& moves, Piece dont_capture)
{
  if (has_dont_capture && dont_capture.isPiece() && (dont_capture.ptype() == PTYPE))
  {
    typedef CaptureGeneratorWithCheck generator_t;
    generator_t generator = {&state, moves, dont_capture};
    state.template forEachOnBoard<PlayerTraits<P>::opponent,PTYPE,generator_t>
      (generator);
  }
  else
  {
    typedef CaptureGenerator generator_t;
    generator_t generator = {&state, moves};
    state.template forEachOnBoard<PlayerTraits<P>::opponent,PTYPE,generator_t>
      (generator);
  }
}


template <osl::Player P> 
inline
void osl::search::QuiescenceGenerator<P>::
promote(const NumEffectState& state, MoveVector& moves)
{
  assert(moves.empty());
  using namespace move_action;
  MoveVector all_moves;
  Store store(all_moves);
  move_generator::Promote<P,NumEffectState,Store>::generateMoves(state, store);
  
  for (MoveVector::const_iterator p=all_moves.begin(); p!=all_moves.end(); ++p)
  {
    const Position to = p->to();
    const int defense = state.countEffect(alt(P),to);
    const int offense = state.countEffect(P,to);
    if (defense > offense)
      continue;		// 成りではあまり乱暴な手は指さない
    if ((defense == offense)
	&& (unpromote(p->ptype()) != PAWN)
	&& (! AdditionalEffect::hasEffect(state, to, P)))
      continue;
    moves.push_back(*p);
  }
}

template <osl::Player P> 
template <osl::Ptype PTYPE> 
inline
void osl::search::QuiescenceGenerator<P>::
promote(const NumEffectState& state, MoveVector& moves)
{
  assert(moves.empty());
  using namespace move_action;
  Store store(moves);
  move_generator::Promote<P,NumEffectState,Store>
    ::template generateMovesPtype<PTYPE>(state, store);
}



template <osl::Player P>
inline
void osl::search::QuiescenceGenerator<P>::
check(const NumEffectState& state, MoveVector& moves)
{
  assert(moves.empty());
  using namespace move_action;
  MoveVector all_moves;
  Store store(all_moves);
  move_generator::GenerateAddEffect<true>::generate<NumEffectState>
    (P, state, state.getKingPosition(alt(P)), store);
  for (MoveVector::const_iterator p=all_moves.begin(); p!=all_moves.end();
       ++p)
  {
    // 取る手，成る手は重複
    if (p->isPromote() || ShouldPromoteCut::canIgnoreAndNotDrop<P>(*p))
      continue;
    const Position to = p->to();
    const Ptype captured = p->capturePtype();
    if ((captured != PTYPE_EMPTY)
	&& (eval::Ptype_Eval_Table.value(captured)
	    >= eval::PtypeEvalTraits<KNIGHT>::val))
      continue;

    const int defense = state.countEffect(alt(P),to);
    const int offense = state.countEffect(P,to) 
      + (p->isDrop() ? 1 : 0);
    if (defense > offense)
      continue;		// 乱暴な王手は指さない
    if ((defense == offense)
	&& (unpromote(p->ptype()) != PAWN)
	&& (! AdditionalEffect::hasEffect(state, to, P)))
      continue;
    moves.push_back(*p);
  }
}

template <osl::Player P>
inline
void osl::search::QuiescenceGenerator<P>::
escape(const NumEffectState& state, MoveVector& moves) 
{
  move_action::Store store(moves);
  GenerateEscape<P>::generate(state, state.template getKingPiece<P>(), store);
}

#endif /* QUIESCENCEGENERATOR_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
