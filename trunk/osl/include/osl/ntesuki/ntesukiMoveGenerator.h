/* ntesukiMoveGenerator.h
 */
#ifndef _NTEUSKI_MOVE_GENERATOR_H
#define _NTEUSKI_MOVE_GENERATOR_H

#include "osl/utility/legalMoves.h"
#include "osl/utility/noMoves.h"
#include "osl/neighboring8.h"
#include "osl/neighboring25.h"
#include "osl/move_generator/escape.h"
#include "osl/move_classifier/canAttackInNMoves.h"
#include "osl/move_classifier/safeMove.h"
#include "osl/move_classifier/moveAdaptor.h"
#include "osl/move_generator/addEffect.h"
#include "osl/move_classifier/check.h"
#include "osl/move_action/store.h"
#include "osl/moveVector.h"
#include "osl/position.h"

namespace osl {
  namespace ntesuki {

    /**
     * ntesuki で使う move generator の base class.
     * このクラスを継承して...欲しかったなぁ...
     */
    template <typename state_t>
    struct
    NtesukiMoveGenerator
    {
      static void generate(const state_t& state,
			   osl::MoveVector& moves,
			   osl::Position lastTo);
      virtual ~NtesukiMoveGenerator();
    };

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
      const PieceMask bigPieceMask (PieceMaskBase(
						  PieceMask::numToMask (PtypeTraits<ROOK>::indexMin)
						  | PieceMask::numToMask (PtypeTraits<ROOK>::indexMin + 1)
						  | PieceMask::numToMask (PtypeTraits<BISHOP>::indexMin)
						  | PieceMask::numToMask (PtypeTraits<BISHOP>::indexMin + 1)));
      
      const PieceMask pieceMask = (state.getOnBoardMask (player)
				   & state.getEffect (pos)
				   & bigPieceMask);
      return pieceMask.isEmpty () ? false : true;
#elif OSL_WORDSIZE == 32
      // TODO: 多分このコードで64bit 環境と共通にできると思うんだけど
      // 締切まではそのままに
      PieceMask bigPieceMask;
      bigPieceMask.setNum(PtypeTraits<ROOK>::indexMin);
      bigPieceMask.setNum(PtypeTraits<ROOK>::indexMin + 1);
      bigPieceMask.setNum(PtypeTraits<BISHOP>::indexMin);
      bigPieceMask.setNum(PtypeTraits<BISHOP>::indexMin + 1);
      const PieceMask pieceMask = (state.getOnBoardMask (player)
				   & state.getEffect (pos)
				   & bigPieceMask);
      return pieceMask.isEmpty () ? false : true;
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
     * ATTACK
     * ----------------------------------------------------------------------
     */
    /**
     * 主にテストで使うための move generator. 全ての手を生成する.
     */
    template <typename state_t>
    struct
    GetAllAttackMoves
    {
      static void generate(const state_t& state,
			   osl::MoveVector& moves,
			   osl::Position lastTo,
			   int passLeft
			   )
      {
	if (0 == passLeft)
	{
	  getCheckMoves (state, moves);
	  return;
	}

	utility::LegalMoves::generate(state, moves);
      }
    };
    


    /**
     * 通常使う関数、ただし 1手{すき,必死}専用.
     */
    template <typename state_t>
    struct
    GetAttackMoves
    {
      static unsigned int allMovesCount, reducedMovesCount;

      static void generate(const state_t& state,
			   osl::MoveVector& moves,
			   osl::Position lastTo,
			   int passLeft
			   )
      {
	if (0 == passLeft)
	{
	  getCheckMoves (state, moves);
	  return;
	}

	MoveVector all_moves;
	utility::LegalMoves::generate(state, all_moves);

	allMovesCount += all_moves.size();

	const Position opKingPosition =
	  state.getKingPosition (alt(state.getTurn ()));

	for (unsigned int i=0; i<all_moves.size(); ++i)
	{
	  const Move m = all_moves[i];
      
	  /*
	   * 次の手を生成する
	   *  - 打つ手
	   *  - 王に迫る可能性のある手
	   *  - 角道・飛車道を空ける手 (CHECK)
	   *  - 取る手
	   */
	  const Position from = getFrom (m);
      
	  if (Neighboring25::hasEffectToNeighboring25(state,
						      getPtypeO(m),
						      getTo(m),
						      opKingPosition))
	  {
	    ++reducedMovesCount;
	    moves.push_back(m);
	  }
	  else if (hasEffectByBigPieces (state, state.getTurn (), from))
	  {
	    ++reducedMovesCount;
	    moves.push_back(m);
	  }
	  else
	  {
	    const Position to = getTo (m);
	    const Piece atTo = state.getPieceOnBoard (to);
	    
	    if ((isPiece (atTo))
		&& (getOwner (atTo) == alt (state.getTurn ())))
	    {
	      ++reducedMovesCount;
	      moves.push_back(m);
	    }
	  }
	}//for each move in all_moves
      }//generate
    };

    /**
     * 通常使う関数、3手すきまで
     */
    template <typename state_t>
    struct
    GetMultipleAttackMoves
    {
      static unsigned int allMovesCount, reducedMovesCount;

      static void generate(const state_t& state,
			   osl::MoveVector& moves,
			   osl::Position lastTo,
			   int passLeft
			   )
      {
	if (0 == passLeft)
	{
	  getCheckMoves (state, moves);
	  return;
	}

	MoveVector all_moves;
	utility::LegalMoves::generate(state, all_moves);

	allMovesCount += all_moves.size();

	const Position opKingPosition =
	  state.getKingPosition (alt(state.getTurn ()));

	for (unsigned int i=0; i<all_moves.size(); ++i)
	{
	  const Move m = all_moves[i];
      
	  /*
	   * 次の手を生成する
	   *  - 打つ手
	   *  - 王に迫る可能性のある手
	   *  - 角道・飛車道を空ける手 (CHECK)
	   *  - 取る手
	   */
	  const Position from = getFrom (m);
      
	  if (move_classifier::canAttackInThreeMoves (getPlayer(m),
						      getPtype(m),
						      getTo(m),
						      opKingPosition))
	  {
	    ++reducedMovesCount;
	    moves.push_back(m);
	  }
	  else if (hasEffectByBigPieces (state, state.getTurn (), from))
	  {
	    ++reducedMovesCount;
	    moves.push_back(m);
	  }
	  else
	  {
	    const Position to = getTo (m);
	    const Piece atTo = state.getPieceOnBoard (to);
	    if ((isPiece (atTo))
		&& (getOwner (atTo) == alt (state.getTurn ())))
	    {
	      ++reducedMovesCount;
	      moves.push_back(m);
	    }
	  }
	}//for each move in all_moves
      }//generate
    };

    /**
     * 通常使う関数より僅かに少ない手を生成する
     */
    template <typename state_t>
    struct
    GetLimitedAttackMoves
    {
      static unsigned int allMovesCount, reducedMovesCount;

      static void generate(const state_t& state,
			   osl::MoveVector& moves,
			   osl::Position lastTo,
			   int passLeft
			   )
      {
	if (0 == passLeft)
	{
	  getCheckMoves (state, moves);
	  return;
	}

	MoveVector all_moves;
	utility::LegalMoves::generate(state, all_moves);

	allMovesCount += all_moves.size();

	const Position opKingPosition =
	  state.getKingPosition (alt(state.getTurn ()));

	for (unsigned int i=0; i<all_moves.size(); ++i)
	{
	  const Move m = all_moves[i];
      
	  /*
	   * 次の手を生成する
	   *  - 打つ手
	   *  - 王に迫る可能性のある手
	   *  - 角道・飛車道を空ける手 (CHECK)
	   *  - 取る手
	   */
	  const Position from = getFrom (m);
      
	  if (Neighboring8::hasEffectFromNeighboring8(state,
						      getPtypeO(m),
						      getTo(m),
						      opKingPosition))
	  {
	    ++reducedMovesCount;
	    moves.push_back(m);
	  }
	  else if (hasEffectByBigPieces (state, state.getTurn (), from))
	  {
	    ++reducedMovesCount;
	    moves.push_back(m);
	  }
	  else
	  {
	    const Position to = getTo (m);
	    const Piece atTo = state.getPieceOnBoard (to);
	    
	    if ((isPiece (atTo))
		&& (getOwner (atTo) == alt (state.getTurn ())))
	    {
	      ++reducedMovesCount;
	      moves.push_back(m);
	    }
	  }
	}//for each move in all_moves
      }//generate
    };

    /* ----------------------------------------------------------------------
     * DEFENSE
     * ----------------------------------------------------------------------
     */
    /**
     * 主にテストで使うための move generator. 手を生成しない.
     */
    template <typename state_t>
    struct
    GetNoMoves : public NtesukiMoveGenerator<state_t>
    {
      static void generate (const state_t& state,
			    osl::MoveVector& moves,
			    osl::Position lastTo)
      {
	return;
      }
    };

    /**
     * 主にテストで使うための move generator. 全ての手を生成する.
     */
    template <typename state_t>
    struct
    GetAllDefenseMoves
    {
      static void generate(const state_t& state,
			   osl::MoveVector& moves,
			   osl::Position lastTo)
      {
	utility::LegalMoves::generate(state, moves);
      }
    };

    /**
     * 標準的な防御のための手生成
     * - 取り返す手
     * - 自玉付近に利きをつける手
     */
    template <typename state_t>
    struct
    GetDefenseMoves
    {
      static void generate(const state_t& state,
			   MoveVector& moves,
			   Position lastTo)
      {
	if (isOffBoard(lastTo)) return;
	
	MoveVector moveCandidates;
	move_action::Store store(moveCandidates);
	move_generator::GenerateCapture::
	  generate<NumEffectState>(state.getTurn(),
				   static_cast<const NumEffectState &>(state), 
				   lastTo, store);
	
	using namespace osl::move_classifier;
	for (unsigned int i = 0; i < moveCandidates.size(); ++i)
	{
	  const Move m = moveCandidates[i];
	  if (PlayerMoveAdaptor<SafeMove>::isMember(state, m))
	    moves.push_back(m);
	}

	MoveVector all_moves;
	utility::LegalMoves::generate(state, all_moves);
	
	for (unsigned int i=0; i<all_moves.size(); ++i)
	{
	  const Move m = all_moves[i];
	  
	  const Position myKingPosition =
	    state.getKingPosition (state.getTurn ());
	  if (Neighboring25::hasEffectToNeighboring25(state,
						      getPtypeO(m),
						      getTo(m),
						      myKingPosition))
	  {
	    moves.push_back(m);
	  }
	}
      } 
    };

    /**
     * 取り返すだけの move generator
     */
    template <typename state_t>
    struct
    GetTakeBackMoves
    {
      static void generate(const state_t& state,
			   MoveVector& moves,
			   Position lastTo)
      {
	if (isOffBoard(lastTo)) return;
	
	MoveVector moveCandidates;
	move_action::Store store(moveCandidates);
	move_generator::GenerateCapture::
	  generate<NumEffectState>(state.getTurn(),
				   static_cast<const NumEffectState &>(state), 
				   lastTo, store);
	
	using namespace osl::move_classifier;
	for (unsigned int i = 0; i < moveCandidates.size(); ++i)
	{
	  const Move m = moveCandidates[i];
	  if (PlayerMoveAdaptor<SafeMove>::isMember(state, m))
	  {
	    moves.push_back(m);
	  }
	}
      }  
    };
    
  } //ntesuki
} //osl
#endif /* _NTEUSKI_MOVE_GENERATOR_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
