/* quiescenceGenerator.h
 */
#ifndef QUIESCENCEGENERATOR_H
#define QUIESCENCEGENERATOR_H

#include "osl/search/shouldPromoteCut.h"
#include "osl/move_generator/addEffect_.h"
#include "osl/move_generator/capture_.h"
#include "osl/move_generator/escape_.h"
#include "osl/move_generator/promote_.h"
#include "osl/move_generator/safeDropMajorPiece.h"
#include "osl/move_generator/addEffect8.h"
#include "osl/move_generator/additionalLance.h"
#include "osl/move_action/store.h"
#include "osl/eval/pieceEval.h"
#include "osl/state/numEffectState.h"
#include "osl/container/position8.h"

namespace osl
{
  namespace search
  {
    /**
     * QuiescenceSearch で使う指手生成
     */
    template <Player P, class EvalT>
    struct QuiescenceGenerator
    {
      /**
       * P が敵の PTYPE を取る手を生成する．
       * @param dont_capture これを取る手は除く
       */
      template <Ptype PTYPE, bool has_dont_capture>
      static void capture(const NumEffectState&,
			  MoveVector& moves, Piece dont_capture);
      static void captureAll(const NumEffectState&, MoveVector& moves);
      static void captureAll(const NumEffectState&,
			     MoveVector& moves, Piece dont_capture);
      /**
       * P が敵の target を取る手を生成する．
       */
      static void capture(const NumEffectState&,
			  Position target, MoveVector& moves);
      static void promote(const NumEffectState&, PieceMask pins,
			  MoveVector& moves);
      template <Ptype PTYPE>
      static void promote(const NumEffectState&, MoveVector& moves);
      static void check(const NumEffectState&, PieceMask pins,
			MoveVector& moves, bool no_liberty=false);
      static void check(const NumEffectState&, PieceMask pins, bool no_liberty,
			const Position8& sendoffs, MoveVector& moves);
      static void escapeKing(const NumEffectState& state, MoveVector& moves); 
      /**
       * @return existance of safe (in takeback) move
       */
      static bool escapeKingInTakeBack(const NumEffectState& state, MoveVector& moves, bool check_by_lance); 
      static void dropMajorPiece(const NumEffectState& state, MoveVector& moves); 

      static void attackMajorPiece(const NumEffectState& state, PieceMask pins,
				   MoveVector& moves); 
      static void escapeAll(const NumEffectState& state, MoveVector& moves); 
      /**
       * @param escape KING以外の駒
       */
      static void escapeNormalPiece(const NumEffectState& state, 
				    Piece escape, MoveVector& moves,
				    bool add_support_only=false); 
      /**
       * 直前に指手から逃げる
       */
      static void escapeFromLastMove(const NumEffectState& state, 
				     Move last_move, MoveVector& moves); 
      static void escapeFromLastMoveOtherThanPawn(const NumEffectState& state, 
				     Move last_move, MoveVector& moves); 
      /**
       * @return 利きのない場所に移動可能
       */
      static bool escapeByMoveOnly(const NumEffectState& state, 
				   Piece piece, MoveVector& moves); 
      static void attackGoldWithPawn(const NumEffectState& state,
				     PieceMask pins, MoveVector& moves); 
      static void attackWithKnight(const NumEffectState& state,
				       PieceMask pins, Position attack_from, 
				       bool has_knight, MoveVector& moves); 
      static void attackSilverWithPawn(const NumEffectState& state,
				       PieceMask pins, MoveVector& moves); 
      static void attackKnightWithPawn(const NumEffectState& state,
				       PieceMask pins, MoveVector& moves); 
      /**
       * 角が前に進む. 覗いて成を受けにくい読み抜けを防ぐ
       */
      static void advanceBishop(const NumEffectState& state, 
				MoveVector& moves); 
      template <Direction DIR>
      static void advanceBishop(const NumEffectState& state, 
				const Position from, MoveVector& moves); 
      static void attackKing8(const NumEffectState& state, PieceMask pins,
			      MoveVector& moves); 
      static void attackToPinned(const NumEffectState& state, PieceMask pins,
				 MoveVector& moves); 

      static void utilizePromoted(const NumEffectState& state, 
				  Piece target,
				  MoveVector& moves); 

      static void breakThreatmate(const NumEffectState& state, 
				  Move threatmate, PieceMask pins,
				  MoveVector& moves);
      static void kingWalk(const NumEffectState& state, 
			   MoveVector& moves);

      struct CaptureGenerator
      {
	const NumEffectState *state;
	MoveVector& out;
	void operator()(Piece target_piece)
	{
	  QuiescenceGenerator<P, EvalT>::capture(*state, target_piece.position(), out);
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
	    QuiescenceGenerator<P, EvalT>::capture(*state, target_piece.position(), out);
	}
      };

    private:
      static void attackMajorPieceSecondSelection(bool target_has_support,
						  const MoveVector& src,
						  MoveVector& out);
      static void attackMajorPieceFirstSelection(const NumEffectState& state,
						 PieceMask pins,
						 const MoveVector& all_moves,
						 MoveVector& moves,
						 MoveVector& expensive_drops);
      static void attackMajorPieceZerothSelection(const NumEffectState& state,
						  const MoveVector& src,
						  Position target,
						  MoveVector& open_out,
						  MoveVector& out);
    };
  } // namespace search
} // namespace osl




template <osl::Player P, class EvalT>
inline
void osl::search::QuiescenceGenerator<P, EvalT>::
capture(const NumEffectState& state, Position target, MoveVector& moves)
{
  using namespace move_action;
  MoveVector all_moves;
  Store store(all_moves);
  move_generator::Capture<P>::generate(state, target, store);
  for (MoveVector::const_iterator p=all_moves.begin(); p!=all_moves.end(); ++p)
  {
    if (ShouldPromoteCut::canIgnoreMove<P>(*p))
      continue;
    moves.push_back(*p);
  }
}

template <osl::Player P, class EvalT> 
template <osl::Ptype PTYPE> 
inline
void osl::search::QuiescenceGenerator<P, EvalT>::
promote(const NumEffectState& state, MoveVector& moves)
{
  assert(moves.empty());
  using namespace move_action;
  Store store(moves);
  move_generator::Promote<P,NumEffectState,Store>
    ::template generateMovesPtype<PTYPE>(state, store);
  return;
}

#endif /* QUIESCENCEGENERATOR_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
