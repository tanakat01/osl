/* ntesukiMoveGenerator.cc
 */
#include "osl/ntesuki/ntesukiMoveGenerator.h"
#include "osl/state/numEffectState.h"
#include "osl/effect_util/neighboring8Direct.h"
#include "osl/effect_util/neighboring25Direct.h"
#include "osl/move_generator/escape.h"
#include "osl/move_classifier/canAttackInNMoves.h"
#include "osl/move_classifier/moveAdaptor.h"
#include "osl/move_classifier/safeMove.h"
#include "osl/move_classifier/check.h"
#include "osl/move_generator/allMoves.h"
#include "osl/move_action/store.h"
#include "osl/move_action/safeFilter.h"
#include "osl/effect_util/effectUtil.h"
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

#if 0
    template <Player P>
    static
    void
    getCheckMoves (const NumEffectState& state, MoveVector& moves)
    {
      using namespace move_classifier;

      const Position targetKing
	= state.getKingPosition<PlayerTraits<P>::opponent>();

      move_action::Store store(moves);
      move_action::SafeFilter<P, state::NumEffectState, move_action::Store> store_safe(state, store);
      move_generator::AddEffect<P, true>::generate(state, targetKing, store_safe);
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
        move_generator::Capture<P>::generate(state, p.position(), action);
      }
    private:
      const NumEffectState& state;
      move_action::Store& action;
    };

    template <Player P, Ptype T>
    static
    void
    capture(const NumEffectState& state, move_action::Store action)
    {
      CaptureHelper<P> captureHelper(state, action);
      state.forEachOnBoard<PlayerTraits<P>::opponent, T, CaptureHelper<P> >(captureHelper);
    }

#endif
    /* NtesukiMoveGenerator
     */
    NtesukiMoveGenerator::NtesukiMoveGenerator(bool verbose)
      :verbose(verbose) {}
    NtesukiMoveGenerator::~NtesukiMoveGenerator() {}

    static void
    generate_all_moves(const NumEffectState& state,
		       MoveVector& moves)
    {
      if (EffectUtil::isKingInCheck(state.getTurn(), state))
      {
	// 王手がかかっている時は防ぐ手のみを生成
	GenerateEscapeKing::generate(state, moves);
      }
      else
      {
	MoveVector all_moves;
	// そうでなければ全ての手を生成
	GenerateAllMoves::generate(state.getTurn(), state, all_moves);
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
    template <Player P>
    void NtesukiMoveGenerator::
    generate(const NumEffectState& state,
	     NtesukiMoveList& moves)
    {
      MoveVector all_moves;
      generate_all_moves(state, all_moves);
      moves = NtesukiMoveList(state, all_moves);

      for (NtesukiMoveList::iterator move_it = moves.begin();
	   move_it != moves.end(); move_it++)
	move_it->setAttack();

      if (!EffectUtil::isKingInCheck(P, state))
	moves.push_front(NtesukiMove(Move::PASS(P)));
#if 0
      //if under attack, all moves are treated as attack move
      if (EffectUtil::isKingInCheck(P, state))
      {
	for (NtesukiMoveList::iterator move_it = moves.begin();
	     move_it != moves.end(); move_it++)
	  move_it->setAttack();
	return;
      }

      const Position opKingPosition =
	state.getKingPosition (alt(state.getTurn()));

      for (NtesukiMoveList::iterator move_it = moves.begin();
	   move_it != moves.end(); move_it++)
      {
	const Move m = move_it->getMove();
	if (move_it->isCheck())
	{
	  move_it->setAttack();
	  continue;
	}
	
#if 1
	//Nagai's attack move in his PhD thesis
	if (Neighboring8Direct::hasEffect(state, m.ptypeO(), m.to(),
					  opKingPosition))
	{
	  move_it->setAttack();
	}
	else
	{
	  Ptype c_ptype = m.capturePtype();
	  if (c_ptype != PTYPE_EMPTY &&
	      c_ptype != PPAWN && c_ptype != PAWN && 
	      c_ptype != PLANCE && c_ptype != LANCE
	      )
	  {
	    move_it->setAttack();
	  }
	}
#else
	const Position from = m.from();
	if (Neighboring25Direct::hasEffect(state, m.ptypeO(), m.to(),
					  opKingPosition))
	{
	  move_it->setAttack();
	}
	else if (hasEffectByBigPieces (state, state.getTurn(), from))
	{
	  move_it->setAttack();
	}
	else
	{
	  const Position to = m.to();
	  const Piece atTo = state.getPieceOnBoard (to);
	    
	  if ((atTo.isPiece())
	      && (atTo.owner() == alt (state.getTurn ())))
	  {
	    move_it->setAttack();
	  }
	}
#endif
      }//for each move in all_moves
      //add pass here
      moves.push_front(NtesukiMove(Move::PASS(P)));
#endif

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
