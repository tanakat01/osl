/* quiescenceGenerator.h
 */
#ifndef QUIESCENCEGENERATOR_H
#define QUIESCENCEGENERATOR_H

#include "osl/search/shouldPromoteCut.h"
#include "osl/move_generator/addEffect.h"
#include "osl/move_generator/capture.h"
#include "osl/move_generator/escape.h"
#include "osl/move_generator/promote.h"
#include "osl/move_generator/safeDropMajorPiece.h"
#include "osl/move_action/store.h"
#include "osl/effect_util/additionalEffect.h"
#include "osl/eval/pieceEval.h"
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
      static void escapeKing(const NumEffectState& state, MoveVector& moves); 
      /**
       * @return existance of safe (in takeback) move
       */
      static bool escapeKingInTakeBack(const NumEffectState& state, MoveVector& moves, bool check_by_lance); 
      static void dropMajorPiece(const NumEffectState& state, MoveVector& moves); 

      static void attackMajorPieceSecondSelection(const NumEffectState& state,
						  bool target_has_support,
						  const MoveVector& src,
						  MoveVector& out);
      static void attackMajorPieceFirstSelection(const NumEffectState& state,
						 const MoveVector& all_moves,
						 MoveVector& moves,
						 MoveVector& expensive_drops);

      static void attackMajorPiece(const NumEffectState& state,
				   MoveVector& moves); 
      static void escapeAll(const NumEffectState& state, MoveVector& moves); 
      /**
       * @param escape KING以外の駒
       */
      static void escapeNormalPiece(const NumEffectState& state, 
				    Piece escape, MoveVector& moves,
				    bool add_support_only=false); 
      static void attackKnightWithPawn(const NumEffectState& state,
				       MoveVector& moves); 
      /**
       * 角が前に進む. 覗いて成を受けにくい読み抜けを防ぐ
       */
      static void advanceBishop(const NumEffectState& state, 
				MoveVector& moves); 
      template <Direction DIR>
      static void advanceBishop(const NumEffectState& state, 
				const Position from, MoveVector& moves); 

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
  return;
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
  const Position king_position = state.getKingPosition(alt(P));
  move_generator::GenerateAddEffect<true>::generate<NumEffectState>
    (P, state, king_position, store);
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
    const bool is_open
      = ! state.hasEffectFromTo(p->ptypeO(), p->to(), king_position);
    if (! is_open)
    {
      const int defense = state.countEffect(alt(P),to);
      const int offense = state.countEffect(P,to) 
	+ (p->isDrop() ? 1 : 0);
      if (defense > offense)
	continue;		// 乱暴な王手は指さない
      if ((defense == offense)
	  && (unpromote(p->ptype()) != PAWN)
	  && (! AdditionalEffect::hasEffect(state, to, P)))
	continue;
    }
    moves.push_back(*p);
  }
}

template <osl::Player P>
inline
void osl::search::QuiescenceGenerator<P>::
escapeKing(const NumEffectState& state, MoveVector& moves) 
{
  assert(moves.empty());
  MoveVector all_moves;
  move_action::Store store(all_moves);
  GenerateEscape<P>::generate(state, state.template getKingPiece<P>(), store);
  for (MoveVector::const_iterator p=all_moves.begin(); p!=all_moves.end();
       ++p)
  {
    const Position to = p->to();
    if (p->isDrop())
    {
      // 焦点以外の中合は読まない
      if (! state.hasEffectBy<P>(to))
      {
	if (! ((p->ptype() == PAWN)
	       && state.hasMultipleEffectBy(alt(P), to)))
	  continue;
      }
    }
    else if (p->ptype() != KING)
    {
      // 焦点以外の中合は読まない
      if (p->capturePtype() == PTYPE_EMPTY)
      {
	if (! state.hasMultipleEffectBy(P, to))
	{
	  if (! ((p->ptype() == PAWN)
		 && state.hasMultipleEffectBy(alt(P), to)))
	    continue;
	}
      }
    }
    moves.push_back(*p);
  }
}

template <osl::Player P>
inline
bool osl::search::QuiescenceGenerator<P>::
escapeKingInTakeBack(const NumEffectState& state, MoveVector& moves,
		     bool check_by_lance) 
{
  bool has_safe_move = false;
  assert(moves.empty());
  MoveVector all_moves;
  move_action::Store store(all_moves);
  GenerateEscape<P>::generate(state, state.template getKingPiece<P>(), store);
  Position last_drop_to = Position::STAND();
  MoveVector drops;
  for (MoveVector::const_iterator p=all_moves.begin(); p!=all_moves.end();
       ++p)
  {
    const Position to = p->to();
    if (p->ptype() == KING)
    {
      // TODO: 何か犠牲があるはず
      has_safe_move = true; // KFEND 流: 逃げる場所があれば良しとする
      continue;
    }
    if (p->capturePtype() != PTYPE_EMPTY)
    {
      moves.push_back(*p);
      continue;
    }
    // 無駄合は読まない
    const int attack_count = state.countEffect(alt(P),to);
    const int defense_count 
      = state.countEffect(P,to) + (p->isDrop() ? 1 : 0);
    if (defense_count <= attack_count)
      continue;
    if ((attack_count == 1) && (! check_by_lance))
    {
      // 大駒の攻撃に対して自分の利きが充分なら良いとする
      has_safe_move = true;
      continue;
    }

    // 攻方がこれ以上drop の王手をかけないので合駒は1手で詰の判定には充分
    // TODO: 一番安い駒にする
    if (to != last_drop_to)
    {
      last_drop_to = to;
      drops.push_back(*p);
    }
  }
  if (! has_safe_move)
    moves.push_back(drops.begin(), drops.end());
  return has_safe_move;
}

template <osl::Player P>
inline
void osl::search::QuiescenceGenerator<P>::
dropMajorPiece(const NumEffectState& state, MoveVector& moves) 
{
  assert(moves.empty());
  using namespace move_action;
  Store store(moves);
  move_generator::SafeDropMajorPiece<P>::generate(state, store);
}


template <osl::Player P> inline
void osl::search::QuiescenceGenerator<P>::
attackMajorPieceFirstSelection(const NumEffectState& state,
			       const MoveVector& all_moves,
			       MoveVector& moves,
			       MoveVector& expensive_drops)
{
  for (MoveVector::const_iterator p=all_moves.begin(); p!=all_moves.end();
       ++p)
  {
    // 取る手は重複
    const Position to = p->to();
    if ((p->capturePtype() == PTYPE_EMPTY)
	&& !p->isPromote()
	&& (! ShouldPromoteCut::canIgnoreAndNotDrop<P>(*p)))
    {
      const int defense = state.countEffect(alt(P),to);
      const int offense = state.countEffect(P,to);
      if (defense > offense)
	continue;
      const Ptype ptype = p->ptype();
      if ((defense == offense)
	  && (unpromote(ptype) != PAWN)
	  && (! AdditionalEffect::hasEffect(state, to, P)))
	continue;
      if (p->isDrop() 
	  && (eval::Ptype_Eval_Table.value(ptype) 
	      > eval::PtypeEvalTraits<KNIGHT>::val))
	expensive_drops.push_back(*p);
      else
	moves.push_back(*p);
    }
  }
}

template <osl::Player P> inline
void osl::search::QuiescenceGenerator<P>::
attackMajorPieceSecondSelection(const NumEffectState& state,
				bool target_has_support,
				const MoveVector& src,
				MoveVector& out)
{
  for (MoveVector::const_iterator p=src.begin(); p!=src.end(); ++p)
  {
    const Ptype ptype = p->ptype();
    if (target_has_support
	&& (eval::Ptype_Eval_Table.value(ptype) 
	    >= eval::PtypeEvalTraits<GOLD>::val))
      continue;

    out.push_back(*p);
  }
}
  
template <osl::Player P>
void osl::search::QuiescenceGenerator<P>::
attackMajorPiece(const NumEffectState& state, MoveVector& moves) 
{
  assert(moves.empty());
  using namespace move_action;
  MoveVector unsupported, supported;
  Store store_unsupported(unsupported);
  Store store_supported(supported);
  assert(PtypeTraits<BISHOP>::indexLimit == PtypeTraits<ROOK>::indexMin);
  for (int i = PtypeTraits<BISHOP>::indexMin;
       i < PtypeTraits<ROOK>::indexLimit; i++)
  {
    const Piece p = state.getPieceOf(i);
    if (p.isOnBoardByOwner<PlayerTraits<P>::opponent>())
    {
      assert((unpromote(p.ptype()) == ROOK || unpromote(p.ptype()) == BISHOP));
      if (state.hasEffectBy(alt(P), p.position()))
      {
	move_generator::GenerateAddEffect<false>::generate<NumEffectState>
	  (P, state, p.position(), store_supported);
      }
      else
      {
	move_generator::GenerateAddEffect<false>::generate<NumEffectState>
	  (P, state, p.position(), store_unsupported);
      }
    }
  }

  // first pass
  MoveVector drops_supported, drops_unsupported;
  attackMajorPieceFirstSelection(state, unsupported, moves, 
				 drops_unsupported);
  attackMajorPieceFirstSelection(state, supported, moves, 
				 drops_supported);
  // second pass
  if (moves.size() > 5)
    return;
  attackMajorPieceSecondSelection(state, false, drops_unsupported, moves);
  if (moves.size() > 5)
    return;
  attackMajorPieceSecondSelection(state, true, drops_supported, moves);
}

template <osl::Player P>
inline
void osl::search::QuiescenceGenerator<P>::
attackKnightWithPawn(const NumEffectState& state, MoveVector& moves) 
{
  assert(moves.empty());
  using namespace move_action;

  const bool has_pawn = state.hasPieceOnStand<P, PAWN>();
  for (int i = PtypeTraits<KNIGHT>::indexMin;
       i < PtypeTraits<KNIGHT>::indexLimit; ++i)
  {
    const Piece p = state.getPieceOf(i);
    if (p.isOnBoard() && p.ptype() == KNIGHT && p.owner() == alt(P))
    {
      const Position head = (Board_Table.nextPosition(P, p.position(), D));
      // ただの歩を許すかどうか...
      if (state.getPieceAt(head).isEmpty()
	  && state.countEffect(alt(P), head) <= state.countEffect(P, head))
      {
	if (! head.canPromote<P>()) // 成りはすでに生成されているはず
	{
	  const Position origin = (Board_Table.nextPosition(P, head, D));
	  const Piece candidate = state.getPieceAt(origin);
	  if (candidate.ptype() == PAWN && candidate.owner() == P)
	  {
	    const Move move(origin, head, PAWN, PTYPE_EMPTY, false, P);
	    moves.push_back(move);
	  }
	}
	if (has_pawn && !state.template isPawnMaskSet<P>(head.x()))
	{
	  const Move move(head, PAWN, P);
	  moves.push_back(move);
	}
      }
    }
  }
}

template <osl::Player P>
inline
void osl::search::QuiescenceGenerator<P>::
escapeNormalPiece(const NumEffectState& state, 
		  Piece escape, MoveVector& moves, bool add_support_only)
{
  assert(escape.ptype() != KING);
  using namespace move_action;
  MoveVector all_moves;
  Store store(all_moves);
  const Piece attack_piece
    = state.hasEffectPiece<PlayerTraits<P>::opponent>(escape.position());
  const int attack_ptype_value 
    = eval::Ptype_Eval_Table.value(unpromote(attack_piece.ptype()));
  if (! add_support_only)
  {
    GenerateEscape<P>::generate(state, escape, store);
    for (MoveVector::const_iterator p=all_moves.begin(); p!=all_moves.end();
	 ++p)
    {
      const Position to = p->to();
      if (p->isDrop())
      {
	if (! state.hasEffectBy<P>(to))
	  continue;	// 中合
#ifdef QSEARCH_EXPENSIVE_BLOCK
	if (eval::Ptype_Eval_Table.value(p->ptype()) > attack_ptype_value)
	  continue;
#else
	if (p->ptype() != PAWN)
	  continue;
#endif
	moves.push_back(*p);
      }
      else
      {
	if (p->from() != escape.position())
	{
	  // 移動合
	  if (! state.hasMultipleEffectBy(P, to))
	    continue;
	  if (eval::Ptype_Eval_Table.value(p->ptype()) > attack_ptype_value)
	    continue;
	}
	// 取る手は重複
	// TODO: KnightCaptureDepth
	if ((p->capturePtype() == PTYPE_EMPTY)
	    && !p->isPromote()
	    && (! ShouldPromoteCut::canIgnoreMove<P>(*p)))
	{
	  moves.push_back(*p);
	}
      }
    }
    if (! moves.empty())
      return;
  }
  // 紐をつける
  if (unpromote(attack_piece.ptype()) == PAWN)
    return;
  if ((eval::Ptype_Eval_Table.value(escape.ptype()) - attack_ptype_value)
      >= (eval::PtypeEvalTraits<BISHOP>::val - eval::PtypeEvalTraits<KNIGHT>::val))
    return;
  if (state.hasEffectBy<P>(escape.position())
      || (state.countEffect(alt(P), escape.position()) != 1))
    return;
  all_moves.clear();
  move_generator::GenerateAddEffect<>::generate<NumEffectState>
    (P, state, escape.position(), store);
  for (MoveVector::const_iterator p=all_moves.begin(); p!=all_moves.end();
       ++p)
  {
    const Position to = p->to();
    if (p->isDrop())
    {
      if (state.hasEffectBy<PlayerTraits<P>::opponent>(to)
	  && (! state.hasEffectBy<P>(to)))
	continue;
      // 打つ手は歩か香車だけ
      if ((p->ptype() != PAWN) && (p->ptype() != LANCE))
	continue;
      moves.push_back(*p);
    }
    else
    {
      // 移動
      const int defense = state.countEffect(P,to);
      const int offense = state.countEffect(alt(P),to);
      if (offense >= defense)
	continue;
      // 取る手は重複
      // TODO: KnightCaptureDepth
      if ((p->capturePtype() == PTYPE_EMPTY)
	  && !p->isPromote()
	  && (! ShouldPromoteCut::canIgnoreMove<P>(*p)))
      {
	moves.push_back(*p);
      }
    }
  }
}

template <osl::Player P>
void osl::search::QuiescenceGenerator<P>::
escapeAll(const NumEffectState& state, MoveVector& moves) 
{
  assert(moves.empty());

  bool found_attacked_piece = false;
  // 逃げるのは大駒か価値の一番高い駒のみ
  for (int i = PtypeTraits<ROOK>::indexMin;
       i < PtypeTraits<ROOK>::indexLimit; ++i)
  {
    const Piece p = state.getPieceOf(i);
    if (p.isOnBoardByOwner<P>()
	&& state.hasEffectBy<PlayerTraits<P>::opponent>(p.position()))
    {
      found_attacked_piece = true;
      escapeNormalPiece(state, p, moves);
    }
  }
  for (int i = PtypeTraits<BISHOP>::indexMin;
       i < PtypeTraits<BISHOP>::indexLimit; ++i)
  {
    const Piece p = state.getPieceOf(i);
    if (p.isOnBoardByOwner<P>()
	&& state.hasEffectBy<PlayerTraits<P>::opponent>(p.position()))
    {
      found_attacked_piece = true;
      escapeNormalPiece(state, p, moves);
    }
  }

  if (found_attacked_piece)
    goto finish;
  for (int i = PtypeTraits<GOLD>::indexMin;
       i < PtypeTraits<GOLD>::indexLimit; ++i)
  {
    const Piece p = state.getPieceOf(i);
    if (p.isOnBoardByOwner<P>()
	&& state.hasEffectBy<PlayerTraits<P>::opponent>(p.position()))
    {
      escapeNormalPiece(state, p, moves);
      goto finish;
    }
  }
  for (int i = PtypeTraits<SILVER>::indexMin;
       i < PtypeTraits<SILVER>::indexLimit; ++i)
  {
    const Piece p = state.getPieceOf(i);
    if (p.isOnBoardByOwner<P>()
	&& state.hasEffectBy<PlayerTraits<P>::opponent>(p.position()))
    {
      escapeNormalPiece(state, p, moves);
      goto finish;
    }
  }
  for (int i = PtypeTraits<KNIGHT>::indexMin;
       i < PtypeTraits<KNIGHT>::indexLimit; ++i)
  {
    // 成桂は逃げない
    const Piece p = state.getPieceOf(i);
    if (p.isOnBoardByOwner<P>()
	&& state.hasEffectBy<PlayerTraits<P>::opponent>(p.position()))
    {
      escapeNormalPiece(state, p, moves, p.ptype()==PKNIGHT);
      goto finish;
    }
  }
  for (int i = PtypeTraits<LANCE>::indexMin;
       i < PtypeTraits<LANCE>::indexLimit; ++i)
  {
    // 香，成香は逃げない
    const Piece p = state.getPieceOf(i);
    if (p.isOnBoardByOwner<P>()
	&& state.hasEffectBy<PlayerTraits<P>::opponent>(p.position()))
    {
      escapeNormalPiece(state, p, moves, true);
      goto finish;
    }
  }
  for (int i = PtypeTraits<PAWN>::indexMin;
       i < PtypeTraits<PAWN>::indexLimit; ++i)
  {
    // 歩，と金は逃げない
    const Piece p = state.getPieceOf(i);
    if (p.isOnBoardByOwner<P>()
	&& state.hasEffectBy<PlayerTraits<P>::opponent>(p.position()))
    {
      escapeNormalPiece(state, p, moves, true);
      goto finish;
    }
  }
finish:
  return;
}

template <osl::Player P>
inline
void osl::search::QuiescenceGenerator<P>::
advanceBishop(const NumEffectState& state, MoveVector& moves) 
{
  for (int i = PtypeTraits<BISHOP>::indexMin;
       i < PtypeTraits<BISHOP>::indexLimit; ++i)
  {
    const Piece bishop = state.getPieceOf(i);
    if (! bishop.isOnBoardByOwner<P>())
      continue;
    if (bishop.ptype() != BISHOP)
      continue;
    const Position from = bishop.position();
    if (state.hasEffectBy<PlayerTraits<P>::opponent>(from))
      continue;			// escape は重複
    advanceBishop<UL>(state, from, moves);
    advanceBishop<UR>(state, from, moves);
  }
}

template <osl::Player P>
template <osl::Direction DIR>
inline
void osl::search::QuiescenceGenerator<P>::
advanceBishop(const NumEffectState& state, 
	      const Position from, MoveVector& moves)
{
  const Offset offset = DirectionPlayerTraits<DIR,P>::offset();
  for (Position to=from+offset;; to+=offset)
  {
    if (! state.getPieceAt(to).isEmpty())
      break;		// capture は重複．ついでに盤外判定
    if (to.canPromote<P>())
      break;		// promote は重複
    if (state.hasEffectBy<PlayerTraits<P>::opponent>(to))
      continue;
    const Move move(from, to, BISHOP, PTYPE_EMPTY, false, P);
    assert(state.isAlmostValidMove<false>(move));
    moves.push_back(move);
  }
}
      

#endif /* QUIESCENCEGENERATOR_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
