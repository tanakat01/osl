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
#include "osl/move_generator/legalMoves.h"
#include "osl/move_generator/addEffect.h"
#include "osl/move_generator/drop.h"
#include "osl/move_generator/kingWalk.h"
#include "osl/move_generator/openKingRoad.h"
#include "osl/move_generator/dropAroundKing8.h"
#include "osl/move_generator/captureEffectToAroundKing8.h"
#include "osl/move_generator/addEffect8Defense.h"
#include "osl/move_classifier/check.h"
#include "osl/move_action/store.h"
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
    /**
     * 主にテストで使うための move generator. 全ての手を生成する.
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

    inline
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
      
    /* ----------------------------------------------------------------------
     * BASE
     * ----------------------------------------------------------------------
     */
    NtesukiAttackMoveGenerator::
    NtesukiAttackMoveGenerator(bool verbose)
      : verbose(verbose) {}
    NtesukiAttackMoveGenerator::~NtesukiAttackMoveGenerator() {}
    template <Player P>
    void NtesukiAttackMoveGenerator::
    generate(const NumEffectState& state,
	     NtesukiMoveList& moves)
    {
      MoveVector move_candidates;
      const Position pos = state.template getKingPosition<P>();
      const bool check = state.hasEffectBy(PlayerTraits<P>::opponent, pos);
      
      if (check)
      {
	GenerateEscapeKing::generate(state, move_candidates);
	moves = NtesukiMoveList(state, move_candidates);
      }
    }
    template void NtesukiAttackMoveGenerator::generate<BLACK>(const NumEffectState& state,
							      NtesukiMoveList& moves);
    template void NtesukiAttackMoveGenerator::generate<WHITE>(const NumEffectState& state,
							      NtesukiMoveList& moves);

    NtesukiDefenseMoveGenerator::
    NtesukiDefenseMoveGenerator(bool verbose)
      : verbose(verbose) {}
    NtesukiDefenseMoveGenerator::~NtesukiDefenseMoveGenerator() {}
    template <Player P>
    void NtesukiDefenseMoveGenerator::
    generate(const NumEffectState& state,
	     NtesukiMoveList& moves,
	     const Position& last_to)
    {
      MoveVector move_candidates;
      const Position pos = state.template getKingPosition<P>();
      const bool check = state.hasEffectBy(PlayerTraits<P>::opponent, pos);
      
      if (check)
      {
	GenerateEscapeKing::generate(state, move_candidates);
	moves = NtesukiMoveList(state, move_candidates);
      }
    }
    template void NtesukiDefenseMoveGenerator::generate<BLACK>(const NumEffectState& state,
							       NtesukiMoveList& moves,
							       const Position& last_to);
    template void NtesukiDefenseMoveGenerator::generate<WHITE>(const NumEffectState& state,
							       NtesukiMoveList& moves,
							       const Position& last_to);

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

    /* ----------------------------------------------------------------------
     * DEFENSE
     * ----------------------------------------------------------------------
     */
    /* GetAllDefenseMoves
     */
    GetAllDefenseMoves::GetAllDefenseMoves(bool verbose)
      : NtesukiDefenseMoveGenerator(verbose) {}
    GetAllDefenseMoves::~GetAllDefenseMoves() {}
    template <Player P>
    void GetAllDefenseMoves::
    generate(const NumEffectState& state,
	     NtesukiMoveList& moves,
	     const Position& last_to)
    {
      assert (state.getTurn() == P);
      MoveVector move_candidates;
      LegalMoves::generate(state, move_candidates);
      moves = NtesukiMoveList(state, move_candidates);
    }
    template void GetAllDefenseMoves::generate<BLACK>(const NumEffectState& state,
						      NtesukiMoveList& moves,
						      const Position& last_to);
    template void GetAllDefenseMoves::generate<WHITE>(const NumEffectState& state,
						      NtesukiMoveList& moves,
						      const Position& last_to);

    /* GetDefenseMoves
     * - 実装済み
     * -- 玉を動かす
     * -- 玉のまわり 8近傍に駒を打つ
     * -- 玉の逃げ道を空ける     
     * -- 玉のまわり8近傍に利きをつけている駒(25近傍の駒?)を取る
     * -- 玉のまわり 8近傍に(守りの)利きをつけるによる defense
     * -- 直前に動いた駒を取る手
     * - 未実装
     * -- 玉のまわり 8近傍の駒を取る
     * -- 最後に動かした大駒から八近傍へ利きがある場合、
     *    その利きの途中のマスで、自分が利きがあるところに駒を打つ
     * - 相手からの反撃のうち
     * -- 駒を取りつつ王手(特に銀がないときの銀取りのような手)
     */
    GetDefenseMoves::GetDefenseMoves(bool verbose)
      : NtesukiDefenseMoveGenerator(verbose) {}
    GetDefenseMoves::~GetDefenseMoves(){}
    template <Player P>
    void GetDefenseMoves::
    generate(const NumEffectState& state,
	     NtesukiMoveList& moves,
	     const Position& last_to)
    {
      MoveVector move_candidates;

      const Position pos = state.template getKingPosition<P>();
      const bool check = state.hasEffectBy(PlayerTraits<P>::opponent, pos);

      if (check)
      {
	GenerateEscapeKing::generate(state, move_candidates);
	moves = NtesukiMoveList(state, move_candidates);
	return;
      }

      typedef move_action::Store action_t;
      assert (state.getTurn() == P);

      move_action::Store store_candidates(move_candidates);

      move_generator::KingWalk<P>::
	generate(static_cast<const SimpleState &>(state),
		 store_candidates);
      move_generator::OpenKingRoad<P>::
	generate(static_cast<const SimpleState &>(state),
		 store_candidates);
      move_generator::CaptureEffectToAroundKing8<P>::
	generate(state, store_candidates);
      move_generator::GenerateCapture::
	generate(state.getTurn(), state, last_to, store_candidates);
      //these are non drop moves that could be 'non safe moves'
      MoveVector move_safe;
      using namespace osl::move_classifier;
      for (unsigned int i = 0; i < move_candidates.size(); ++i)
      {
	const Move m = move_candidates[i];

	if (PlayerMoveAdaptor<SafeMove>::isMember(state, m))
	{
	  move_safe.push_back(m);
	}
      }

      move_action::Store store_safe(move_safe);
      move_generator::AddEffect8Defense<P>::
	generate(state, store_safe);
      //drop moves that are always safe
      move_generator::DropAroundKing8<P>::
	generate(static_cast<const SimpleState &>(state),
		 store_safe);
      move_safe.unique();
      moves = NtesukiMoveList(state, move_safe);
    }
    template void GetDefenseMoves::generate<BLACK>(const NumEffectState& state,
						   NtesukiMoveList& moves,
						   const Position& last_to);
    template void GetDefenseMoves::generate<WHITE>(const NumEffectState& state,
						   NtesukiMoveList& moves,
						   const Position& last_to);
  }//ntesuki
}//osl


// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
