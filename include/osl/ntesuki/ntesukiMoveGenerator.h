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
#include "osl/move_classifier/moveAdaptor.h"
#include "osl/move_classifier/safeMove.h"
#include "osl/move_generator/addEffect.h"
#include "osl/move_generator/drop.h"
#include "osl/move_classifier/check.h"
#include "osl/move_action/store.h"
#include "osl/moveVector.h"
#include "osl/numEffectState.h"
#include "osl/position.h"

namespace osl {
  namespace ntesuki {
    typedef NumEffectState state_t;

#if 0
    /* ----------------------------------------------------------------------
     * Super classes
     * ----------------------------------------------------------------------
     */
    /**
     * ntesuki で使う move generator の base class.
     */
    struct
    NtesukiAttackMoveGenerator
    {
      bool verbose;

      NtesukiAttackMoveGenerator(bool verbose = false)
	: verbose(verbose) {}
      
      template <Player P>
      void generate(const state_t& state,
			   osl::MoveVector& moves,
			   osl::Position lastTo,
			   int passLeft);
    };

    struct
    NtesukiDefenseMoveGenerator
    {
      bool verbose;

      NtesukiDefenseMoveGenerator(bool verbose = false)
	: verbose(verbose) {}

      template <Player P>
      void generate(const state_t& state,
			   osl::MoveVector& moves,
			   osl::Position lastTo);
    };
#endif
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
    struct
    GetAllAttackMoves// : public NtesukiAttackMoveGenerator
    {
      bool verbose;

      GetAllAttackMoves(bool verbose = false)
	: verbose(verbose) {}

      template <Player P>
      void generate(const state_t& state,
			   osl::MoveVector& moves,
			   osl::Position lastTo,
			   int passLeft
			   )
      {
	assert (state.getTurn() == P);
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
     * 次の手を生成する:
     *  - 王に迫る可能性のある手(25近傍に利きをつける手)
     *  - 角道・飛車道を空ける手 (CHECK)
     *  - 取る手
     */
    struct
    GetAttackMoves// : public NtesukiAttackMoveGenerator
    {
      bool verbose;
      unsigned int allMovesCount, reducedMovesCount;

      GetAttackMoves(bool verbose = false)
	: verbose(verbose), allMovesCount(0u), reducedMovesCount(0u)
      {
      }

      ~GetAttackMoves()
      {
	if (verbose)
	{
	  std::cerr << "GetAttackMoves\t"
		    << reducedMovesCount << "/"
		    << allMovesCount << "\n";
	}
      }
      
      template <Player P>
      void generate(const state_t& state,
			   osl::MoveVector& moves,
			   osl::Position lastTo,
			   int passLeft
			   )
      {
	assert (state.getTurn() == P);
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
	   *  - 王に迫る可能性のある手(25近傍に利きをつける手)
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
     * 通常使う関数、3手で敵玉に攻撃できるような手を生成.
     * 次の手を生成する:
     *  - 3手で王に迫る可能性のある手(3手で 25近傍に利きをつける手)
     *  - 角道・飛車道を空ける手 (CHECK)
     *  - 取る手
     */
    struct
    GetMultipleAttackMoves// : public NtesukiAttackMoveGenerator
    {
      bool verbose;
      unsigned int allMovesCount, reducedMovesCount;

      GetMultipleAttackMoves(bool verbose = false)
	: verbose(verbose), allMovesCount(0u), reducedMovesCount(0u)
      {
      }

      virtual ~GetMultipleAttackMoves()
      {
	if (verbose)
	{
	  std::cerr << "GetMultipleAttackMoves\t"
		    << reducedMovesCount << "/"
		    << allMovesCount << "\n";
	}
      }

      template <Player P>
      void generate(const state_t& state,
			   osl::MoveVector& moves,
			   osl::Position lastTo,
			   int passLeft
			   )
      {
	assert (state.getTurn() == P);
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
     * 次の手を生成する
     *  - 王に迫る可能性のある手(8近傍)
     *  - 角道・飛車道を空ける手 (CHECK)
     *  - 取る手
     */
    struct
    GetLimitedAttackMoves// : public NtesukiAttackMoveGenerator
    {
      bool verbose;
      unsigned int allMovesCount, reducedMovesCount;

      GetLimitedAttackMoves(bool verbose = false)
	: verbose(verbose), allMovesCount(0u), reducedMovesCount(0u)
      {
      }

      ~GetLimitedAttackMoves()
      {
	if (verbose)
	{
	  std::cerr << "GetLimitedAttackMoves\t"
		    << reducedMovesCount << "/"
		    << allMovesCount << "\n";
	}
      }

      template <Player P>
      void generate(const state_t& state,
			   osl::MoveVector& moves,
			   osl::Position lastTo,
			   int passLeft
			   )
      {
	assert (state.getTurn() == P);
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
    struct
    GetNoMoves// : public NtesukiDefenseMoveGenerator
    {
      bool verbose;
      GetNoMoves(bool verbose = false)
	: verbose(verbose) {}

      template <Player P>
      void generate (const state_t& state,
			    osl::MoveVector& moves,
			    osl::Position lastTo)
      {
	return;
      }
    };

    /**
     * 主にテストで使うための move generator. 全ての手を生成する.
     */
    struct
    GetAllDefenseMoves// : public NtesukiDefenseMoveGenerator
    {
      bool verbose;
      GetAllDefenseMoves(bool verbose = false)
	: verbose(verbose) {}

      template <Player P>
      void generate(const state_t& state,
			   osl::MoveVector& moves,
			   osl::Position lastTo)
      {
	assert (state.getTurn() == P);
	utility::LegalMoves::generate(state, moves);
      }
    };

    /**
     * 標準的な防御のための手生成
     * - 取り返す手
     * - 自玉付近に利きをつける手
     */
    struct
    GetDefenseMoves // : public NtesukiDefenseMoveGenerator
    {
      bool verbose;
      GetDefenseMoves(bool verbose = false)
	: verbose(verbose) {}

      template <Player P>
      void generate(const state_t& state,
			   MoveVector& moves,
			   Position lastTo)
      {
	assert (state.getTurn() == P);
	
	MoveVector moveCandidates;
	move_action::Store store(moveCandidates);
	move_generator::Capture<P>::generate(static_cast<const NumEffectState &>(state),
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
	    state.getKingPosition (P);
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
    struct
    GetTakeBackMoves // : public NtesukiDefenseMoveGenerator
    {
      bool verbose;
      GetTakeBackMoves(bool verbose = false)
	: verbose(verbose) {}

      template <Player P>
      void generate(const state_t& state,
			   MoveVector& moves,
			   Position lastTo)
      {
	assert (state.getTurn() == P);
	if (isOffBoard(lastTo)) return;
	
	MoveVector moveCandidates;
	move_action::Store store(moveCandidates);
	move_generator::Capture<P>::generate(static_cast<const NumEffectState &>(state), 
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

    /**
     * 歩を動かすことによる defense move
     */
    struct
    GetPawnDefenseMoves// : public NtesukiDefenseMoveGenerator
    {
      bool verbose;
      GetPawnDefenseMoves(bool verbose = false)
	: verbose(verbose) {}

      typedef move_action::Store action_t;

      template <Player P>
      struct EachOnBoard
      {
	const state_t& state;
	action_t& action;

	EachOnBoard(const state_t& state, action_t& action)
	  : state(state), action(action){}

	void operator()(Piece p)
	{
	  const Position pos = getPosition (p);
	  const Offset offset = DirectionPlayerTraits<U, P>::offset;
	  const Position toPos=pos + offset;
	  Piece pieceTo = state.getPieceAt(toPos);

	  if (isEmpty(pieceTo))
	  {
	    action.simpleMove(pos, toPos, PtypeFuns<PAWN>::promotePtype, true, P);
	  }
	  else if(canMoveOn<P>(pieceTo))
	  {
	    action.unknownMove(pos, toPos, pieceTo, PtypeFuns<PAWN>::promotePtype, true, P);
	  }
	}
      };

      template <Player P>
      void generate(const state_t& state,
			   MoveVector& moves,
			   Position lastTo)
      {
	assert (state.getTurn() == P);
	action_t store(moves);

	//Drop Move
	if(state.template hasPieceOnStand<P, PAWN>())
	{
	  for (int x = 9; x > 0; --x)
	  {
	    if (!state.isPawnMaskSet(P, x))
	    {
	      for (int y = 2; y <= 9; ++y)
	      {
		Position pos = newPosition(x,y);
		Piece p = state.getPieceAt(pos);
		if (p == PIECE_EMPTY)
		{
		  store.dropMove(pos,PAWN, P);
		}
	      }
	    }
	  }
	}//drop

	//Onboard move
	EachOnBoard<P> eachOnBoard (state, store);
	state.template forEachOnBoard<P, PAWN, EachOnBoard<P> > (eachOnBoard);
      }  
    };
    
  } //ntesuki
} //osl
#endif /* _NTEUSKI_MOVE_GENERATOR_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
