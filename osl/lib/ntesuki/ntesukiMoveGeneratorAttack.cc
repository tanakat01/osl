/* ntesukiMoveGenerator.cc
 */
#include "osl/ntesuki/ntesukiMoveGenerator.h"
#include "osl/state/numEffectState.h"
#include "osl/effect_util/neighboring8Direct.h"
#include "osl/effect_util/neighboring25Direct.h"
#include "osl/move_classifier/canAttackInNMoves.h"
#include "osl/move_classifier/moveAdaptor.h"
#include "osl/move_classifier/safeMove.h"
#include "osl/move_classifier/check.h"
#include "osl/move_generator/escape.h"
#include "osl/move_generator/legalMoves.h"
#include "osl/move_generator/addEffect.h"
#include "osl/move_generator/drop.h"
#include "osl/move_generator/addEffect8.h"
#include "osl/move_generator/kingWalk.h"
#include "osl/move_generator/openKingRoad.h"
#include "osl/move_generator/dropAroundKing8.h"
#include "osl/move_generator/captureEffectToAroundKing8.h"
#include "osl/move_generator/addEffect8Defense.h"
#include "osl/move_generator/capture.h"
#include "osl/move_generator/capture.tcc"
#include "osl/move_action/store.h"
#include "osl/move_action/safeFilter.h"
#include <iostream>

/*
 * n 手すき探索で用いる move generator.
 */

namespace osl
{
  namespace ntesuki
  {
    /* ----------------------------------------------------------------------
     * Utility
     * ----------------------------------------------------------------------
     */
    static
    bool
    hasEffectByBigPieces (const NumEffectState& state,
			  const Player player,
			  const Position pos)
    {
#if OSL_WORDSIZE == 64
      const PieceMask bigPieceMask (container::PieceMaskBase(
							     PieceMask::numToMask (PtypeTraits<ROOK>::indexMin)
							     | PieceMask::numToMask (PtypeTraits<ROOK>::indexMin + 1)
							     | PieceMask::numToMask (PtypeTraits<BISHOP>::indexMin)
							     | PieceMask::numToMask (PtypeTraits<BISHOP>::indexMin + 1)));
      
      const PieceMask pieceMask = (state.getOnBoardMask (player)
				   & state.getEffect (pos)
				   & bigPieceMask);
      return pieceMask.any();
#elif OSL_WORDSIZE == 32
      // TODO: 多分このコードで64bit 環境と共通にできると思うんだけど
      // 締切まではそのままに
      PieceMask bigPieceMask;
      bigPieceMask.set(PtypeTraits<ROOK>::indexMin);
      bigPieceMask.set(PtypeTraits<ROOK>::indexMin + 1);
      bigPieceMask.set(PtypeTraits<BISHOP>::indexMin);
      bigPieceMask.set(PtypeTraits<BISHOP>::indexMin + 1);
      const PieceMask pieceMask = (state.getOnBoardMask (player)
				   & state.getEffect (pos)
				   & bigPieceMask);
      return pieceMask.any();
#endif
    }

#if 0
    static
    void
    getCheckMoves (const NumEffectState& state, MoveVector& moves)
    {
      using namespace move_classifier;

      const Position targetKing
	= state.getKingPosition(alt(state.getTurn()));
      const bool counterCheck = 
	state.hasEffectBy(alt(state.getTurn()),
			  state.getKingPosition(state.getTurn()));
      if (counterCheck)
      {
	MoveVector escape;
	GenerateEscapeKing::generate(state, escape);

	for (size_t i=0; i<escape.size(); ++i)
	{
	  if (PlayerMoveAdaptor<Check>::isMember(state, escape[i]))
	    moves.push_back(escape[i]);
	}
      }
      else
      {
	move_action::Store store(moves);
	move_generator::GenerateAddEffect<true>::generate
	  (state.getTurn(), static_cast<const NumEffectState&>(state), targetKing, store);

      }
    }

    template <Player P>
    struct CaptureHelper
    {
      CaptureHelper(const NumEffectState& state,
                    move_action::Store& action)
        : state(state), action(action)
      {
      }

      void operator()(Piece p)
      {
        move_action::SafeFilter<P, NumEffectState,move_action::Store>
          safe_action(state, action);
        move_generator::Capture<P>::generate(state, p.position(), safe_action);
      }
    private:
      const NumEffectState& state;
      move_action::Store& action;
    };

    template <Player P, Ptype T>
    static
    void
    capture (const NumEffectState& state, move_action::Store action)
    {
      CaptureHelper<P> captureHelper(state, action);
      state.forEachOnBoard<PlayerTraits<P>::opponent, T, CaptureHelper<P> >(captureHelper);
    }
#endif 
    /* ----------------------------------------------------------------------
     * ATTACK
     * ----------------------------------------------------------------------
     */
    /* GetAllAttackMoves
     */
    GetAllAttackMoves::GetAllAttackMoves(bool verbose)
      : NtesukiAttackMoveGenerator(verbose) {}
    GetAllAttackMoves::~GetAllAttackMoves() {}
    template <Player P>
    void GetAllAttackMoves::
    generate(const NumEffectState& state,
	     NtesukiMoveList& moves)
    {
      MoveVector move_candidates;
      LegalMoves::generate(state, move_candidates);
      moves = NtesukiMoveList(state, move_candidates);
    }
    template void GetAllAttackMoves::generate<BLACK>(const NumEffectState& state,
						     NtesukiMoveList& moves);
    template void GetAllAttackMoves::generate<WHITE>(const NumEffectState& state,
						     NtesukiMoveList& moves);
    
    /* GetAttackMoves
     */
    GetAttackMoves::GetAttackMoves(bool verbose)
      : NtesukiAttackMoveGenerator(verbose) {}
    GetAttackMoves::~GetAttackMoves() {}
    template <Player P>
    void GetAttackMoves::
    generate(const NumEffectState& state,
	     NtesukiMoveList& moves)
    {
#if 0
      const Position pos = state.template getKingPosition<P>();
      const bool check = state.hasEffectBy(PlayerTraits<P>::opponent, pos);
      
      if (check)
      {
	MoveVector move_candidates;
	GenerateEscapeKing::generate(state, move_candidates);
	moves = NtesukiMoveList(state, move_candidates);
	return;
      }

      MoveVector check_candidates;
      getCheckMoves(state, check_candidates);

      MoveVector move_candidates;
      move_action::Store store_candidates(move_candidates);
      move_generator::AddEffect8<P>::generate(state, store_candidates);
      capture<P, ROOK>(state, store_candidates);
      capture<P, BISHOP>(state, store_candidates);
      capture<P, GOLD>(state, store_candidates);
      capture<P, SILVER>(state, store_candidates);
      capture<P, KNIGHT>(state, store_candidates);
      capture<P, LANCE>(state, store_candidates);
      //shold we generate pawn?

      size_t deleted = 0;
      for (size_t i = 0; i < move_candidates.size(); ++i)
      {
	if (check_candidates.isMember(move_candidates[i]))
	{
	  ++deleted;
	  move_candidates[i] = Move::INVALID();
	}
      }
      
      moves.reserve(check_candidates.size()
		    + move_candidates.size()
		    - deleted);
      for (size_t i = 0; i < check_candidates.size(); ++i)
      {
	moves.push_back(NtesukiMove(check_candidates[i], NtesukiMove::CHECK_FLAG));
      }
      for (size_t i = 0; i < move_candidates.size(); ++i)
      {
	if (move_candidates[i] == Move::INVALID()) continue;
	{
	  ntesuki_assert(!move_classifier::
			 PlayerMoveAdaptor<move_classifier::Check>::
			 isMember(state, move_candidates[i])
			 || (std::cerr << std::endl
			     << state
			     << check_candidates << std::endl
			     << move_candidates << std::endl,
			     0));
	}
	moves.push_back(NtesukiMove(move_candidates[i], NtesukiMove::NONE));
      }
      
#else
      MoveVector all_moves;
      MoveVector move_candidates;
      LegalMoves::generate(state, all_moves);
      
      const Position opKingPosition =
	state.getKingPosition (alt(state.getTurn ()));
      
      for (unsigned int i=0; i<all_moves.size(); ++i)
      {
	const Move m = all_moves[i];
	
	/*
	 * 次の手を生成する
	 *  - 王に迫る可能性のある手(25近傍に利きをつける手)
	 *  - 角道・飛車道を空ける手 (CHECK)
	 *  - 取る手
	 */
	const Position from = m.from();
      
	if (Neighboring25Direct::hasEffect(state, m.ptypeO(), m.to(),
					   opKingPosition))
	{
	  move_candidates.push_back(m);
	}
	else if (hasEffectByBigPieces (state, state.getTurn (), from))
	{
	  move_candidates.push_back(m);
	}
	else
	{
	  const Position to = m.to();
	  const Piece atTo = state.getPieceOnBoard (to);
	    
	  if ((atTo.isPiece())
	      && (atTo.owner() == alt (state.getTurn ())))
	  {
	    move_candidates.push_back(m);
	  }
	}
      }//for each move in all_moves
      moves = NtesukiMoveList(state, move_candidates);
#endif
    }//generate
    template void GetAttackMoves::generate<BLACK>(const NumEffectState& state,
						  NtesukiMoveList& moves);
    template void GetAttackMoves::generate<WHITE>(const NumEffectState& state,
						  NtesukiMoveList& moves);

    /* GetMultipleAttackMoves
     */
    GetMultipleAttackMoves::GetMultipleAttackMoves(bool verbose)
      : NtesukiAttackMoveGenerator(verbose) {}
    GetMultipleAttackMoves::~GetMultipleAttackMoves() {}
    template <Player P>
    void GetMultipleAttackMoves::
    generate(const NumEffectState& state,
	     NtesukiMoveList& moves)
    {
      assert (state.getTurn() == P);
      MoveVector all_moves;
      MoveVector move_candidates;
      LegalMoves::generate(state, all_moves);

      const Position opKingPosition =
	state.getKingPosition (alt(state.getTurn ()));

      for (unsigned int i=0; i<all_moves.size(); ++i)
      {
	const Move m = all_moves[i];
	const Position from = m.from();
      
	if (move_classifier::canAttackInThreeMoves (m.player(),
						    m.ptype(),
						    m.to(),
						    opKingPosition))
	{
	  move_candidates.push_back(m);
	}
	else if (hasEffectByBigPieces (state, state.getTurn (), from))
	{
	  move_candidates.push_back(m);
	}
	else
	{
	  const Position to = m.to();
	  const Piece atTo = state.getPieceOnBoard (to);
	  if (atTo.isPiece()
	      && (atTo.owner() == alt (state.getTurn ())))
	  {
	    move_candidates.push_back(m);
	  }
	}
      }//for each move in all_moves
      moves = NtesukiMoveList(state, move_candidates);
    }//generate
    template void GetMultipleAttackMoves::generate<BLACK>(const NumEffectState& state,
							  NtesukiMoveList& moves);
    template void GetMultipleAttackMoves::generate<WHITE>(const NumEffectState& state,
							  NtesukiMoveList& moves);

  }//ntesuki
}//osl


// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
