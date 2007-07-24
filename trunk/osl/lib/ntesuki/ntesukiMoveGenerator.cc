/* ntesukiMoveGenerator.cc
 */
#include "osl/ntesuki/ntesukiMoveGenerator.h"
#include "osl/state/numEffectState.h"
#include "osl/effect_util/neighboring8Direct.h"
#include "osl/effect_util/neighboring25Direct.h"
#include "osl/move_generator/escape_.h"
#include "osl/move_classifier/canAttackInNMoves.h"
#include "osl/move_classifier/moveAdaptor.h"
#include "osl/move_classifier/safeMove.h"
#include "osl/move_generator/allMoves.h"
#include "osl/move_action/store.h"
#include "osl/move_action/safeFilter.h"
#include "osl/effect_util/effectUtil.h"
#include <iostream>
#ifdef NDEBUG
# include "osl/move_generator/escape_.tcc"
# include "osl/move_generator/capture_.tcc"
#endif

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
    inline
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

    /* NtesukiMoveGenerator
     */
    NtesukiMoveGenerator::NtesukiMoveGenerator(bool verbose)
      :verbose(verbose) {}
    NtesukiMoveGenerator::~NtesukiMoveGenerator() {}

    template <osl::Player T>
    static void
    generate_all_moves(const NumEffectState& state,
		       MoveVector& moves)
    {
      if (EffectUtil::isKingInCheck(T, state))
      {
	// 王手がかかっている時は防ぐ手のみを生成
	GenerateEscapeKing::generate(state, moves);
      }
      else
      {
	MoveVector all_moves;
	// そうでなければ全ての手を生成
	GenerateAllMoves::generate(T, state, all_moves);
	// この指手は，玉の素抜きがあったり，打歩詰の可能性があるので
	// 確認が必要
	using namespace osl::move_classifier;
	for (unsigned int i=0; i<all_moves.size(); ++i)
	{
	  const Move m = all_moves[i];
	  if (m.isDrop()
	      || PlayerMoveAdaptor<SafeMove>::isMember(state, m))
	  {
	    moves.push_back(m);
	  }
	}
      }

    }
    /* 次の手を攻撃の手として記録しておく
     *  - 王に迫る可能性のある手(25近傍に利きをつける手)
     *  - 角道・飛車道を空ける手 (CHECK)
     *  - 取る手
     */
    template <Player T>
    void NtesukiMoveGenerator::
    generate(const NumEffectState& state,
	     NtesukiMoveList& moves)
    {
      MoveVector all_moves;
      generate_all_moves<T>(state, all_moves);
      moves = NtesukiMoveList(state, all_moves);

      const Position opKingPosition =
	state.getKingPosition (alt(state.getTurn ()));

      for (NtesukiMoveList::iterator move_it = moves.begin();
	   move_it != moves.end(); move_it++)
      {
	if (!opKingPosition.isOnBoard())
	{
	  move_it->setOrder(3);
	  continue;
	}
	const Move m = move_it->getMove();
	const Position from = m.from();
	const Position to = m.to();
	const Piece atTo = state.getPieceOnBoard (to);

	/* order == 0 : 王手 */
	if (move_it->isCheck())
	{
	  move_it->setOrder(0);
	}
	/* order == 1 : 王の近傍への利き, 大駒の道, 小駒以外を取る */
	else if (Neighboring8Direct::hasEffect(state, m.ptypeO(), to,
					       opKingPosition))
	{
	  move_it->setOrder(1);
	}
	else if (hasEffectByBigPieces (state, state.getTurn (), from))
	{
	  move_it->setOrder(1);
	}
	else if ((atTo.isPiece()) &&
		 (atTo.owner() == alt (state.getTurn ()))&&
		 (atTo.ptype() != PAWN))
	{
	  move_it->setOrder(1);
	}
	/* order == 2 : 王の25近傍，小駒を取る */
	else if (Neighboring25Direct::hasEffect(state, m.ptypeO(), to,
						opKingPosition))
	{
	  move_it->setOrder(2);
	}
	else if ((atTo.isPiece()) &&
		 (atTo.owner() == alt (state.getTurn ())))
	{
	  move_it->setOrder(2);
	}
	/* order > 2 : それ以外の手 */
	else
	{
	  move_it->setOrder(3);
	}
      }

      if (!EffectUtil::isKingInCheck(T, state))
      {
	moves.push_front(NtesukiMove(Move::PASS(T)));
	moves.front().setOrder(0);
      }

    }//generate

    template void NtesukiMoveGenerator::generate<BLACK>(const NumEffectState& state,
							NtesukiMoveList& moves);
    template void NtesukiMoveGenerator::generate<WHITE>(const NumEffectState& state,
							NtesukiMoveList& moves);

  }//ntesuki
}//osl


// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
