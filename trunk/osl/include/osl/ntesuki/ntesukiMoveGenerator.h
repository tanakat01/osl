/* ntesukiMoveGenerator.h
 */
#ifndef _NTEUSKI_MOVE_GENERATOR_H
#define _NTEUSKI_MOVE_GENERATOR_H

#include "osl/move_generator/legalMoves.h"
#include "osl/neighboring8.h"
#include "osl/neighboring25.h"
#include "osl/move_generator/escape.h"
#include "osl/move_classifier/canAttackInNMoves.h"
#include "osl/move_classifier/moveAdaptor.h"
#include "osl/move_classifier/safeMove.h"
#include "osl/move_generator/addEffect.h"
#include "osl/move_generator/drop.h"
#include "osl/move_generator/kingWalk.h"
#include "osl/move_generator/openKingRoad.h"
#include "osl/move_generator/dropAroundKing8.h"
#include "osl/move_generator/captureEffectToAroundKing8.h"
#include "osl/move_classifier/check.h"
#include "osl/move_action/store.h"
#include "osl/container/moveVector.h"
#include "osl/state/numEffectState.h"
#include "osl/position.h"

namespace osl {
  namespace ntesuki {
    typedef NumEffectState ntesuki_ng_state_t;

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
      void generate(const ntesuki_ng_state_t& state,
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
      void generate(const ntesuki_ng_state_t& state,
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
      void generate(const ntesuki_ng_state_t& state,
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

	LegalMoves::generate(state, moves);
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

      ~GetAttackMoves();
      
      template <Player P>
      void generate(const ntesuki_ng_state_t& state,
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
	LegalMoves::generate(state, all_moves);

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
	  const Position from = m.from();
      
	  if (Neighboring25::hasEffectToNeighboring25(state,
						      m.ptypeO(),
						      m.to(),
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
	    const Position to = m.to();
	    const Piece atTo = state.getPieceOnBoard (to);
	    
	    if ((atTo.isPiece())
		&& (atTo.owner() == alt (state.getTurn ())))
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

      virtual ~GetMultipleAttackMoves();

      template <Player P>
      void generate(const ntesuki_ng_state_t& state,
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
	LegalMoves::generate(state, all_moves);

	allMovesCount += all_moves.size();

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
	    const Position to = m.to();
	    const Piece atTo = state.getPieceOnBoard (to);
	    if (atTo.isPiece()
		&& (atTo.owner() == alt (state.getTurn ())))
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

      ~GetLimitedAttackMoves();

      template <Player P>
      void generate(const ntesuki_ng_state_t& state,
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
	LegalMoves::generate(state, all_moves);

	allMovesCount += all_moves.size();

	const Position opKingPosition =
	  state.getKingPosition (alt(state.getTurn ()));

	for (unsigned int i=0; i<all_moves.size(); ++i)
	{
	  const Move m = all_moves[i];
	  const Position from = m.from();
      
	  if (Neighboring8::hasEffectFromNeighboring8(state,
						      m.ptypeO(),
						      m.to(),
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
	    const Position to = m.to();
	    const Piece atTo = state.getPieceOnBoard (to);
	    
	    if ((atTo.isPiece())
		&& (atTo.owner() == alt (state.getTurn ())))
	    {
	      ++reducedMovesCount;
	      moves.push_back(m);
	    }
	  }
	}//for each move in all_moves
      }//generate
    };

    /**
     * 通常使う関数より遥かに少ない手を生成する
     * 次の手を生成する
     *  - 王に迫る可能性のある手(8近傍)
     *  - 取る手
     */
    struct
    GetVeryLimitedAttackMoves// : public NtesukiAttackMoveGenerator
    {
      bool verbose;
      unsigned int allMovesCount, reducedMovesCount;

      GetVeryLimitedAttackMoves(bool verbose = false)
	: verbose(verbose), allMovesCount(0u), reducedMovesCount(0u)
      {
      }

      ~GetVeryLimitedAttackMoves();

      template <Player P>
      void generate(const ntesuki_ng_state_t& state,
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
	LegalMoves::generate(state, all_moves);

	allMovesCount += all_moves.size();

	const Position opKingPosition =
	  state.getKingPosition (alt(state.getTurn ()));

	for (unsigned int i=0; i<all_moves.size(); ++i)
	{
	  const Move m = all_moves[i];
	  const Position from = m.from();
      
	  if (Neighboring8::hasEffectFromNeighboring8(state,
						      m.ptypeO(),
						      m.to(),
						      opKingPosition))
	  {
	    ++reducedMovesCount;
	    moves.push_back(m);
	  }
	  else
	  {
	    const Position to = m.to();
	    const Piece atTo = state.getPieceOnBoard (to);
	    
	    if ((atTo.isPiece())
		&& (atTo.owner() == alt (state.getTurn ())))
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
      void generate (const ntesuki_ng_state_t& state,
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
      void generate(const ntesuki_ng_state_t& state,
		    osl::MoveVector& moves,
		    osl::Position lastTo)
      {
	assert (state.getTurn() == P);
	LegalMoves::generate(state, moves);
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
      void generate(const ntesuki_ng_state_t& state,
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
	LegalMoves::generate(state, all_moves);
	
	for (unsigned int i=0; i<all_moves.size(); ++i)
	{
	  const Move m = all_moves[i];
	  
	  const Position myKingPosition =
	    state.getKingPosition (P);
	  if (Neighboring25::hasEffectToNeighboring25(state,
						      m.ptypeO(),
						      m.to(),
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
      void generate(const ntesuki_ng_state_t& state,
		    MoveVector& moves,
		    Position lastTo)
      {
	assert (state.getTurn() == P);
	if (lastTo.isPieceStand()) return;
	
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
     * 歩を打つ defense move
     */
    struct
    GetPawnDefenseMoves// : public NtesukiDefenseMoveGenerator
    {
      bool verbose;
      GetPawnDefenseMoves(bool verbose = false)
	: verbose(verbose) {}

      typedef move_action::Store action_t;

      template <Player P>
      void generate(const ntesuki_ng_state_t& state,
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
		Position pos(x,y);
		Piece p = state.getPieceAt(pos);
		if (p == Piece::EMPTY())
		{
		  store.dropMove(pos,PAWN, P);
		}
	      }
	    }
	  }
	}//drop
      }  
    };

    /**
     * 取り返しと歩を打つことによる defense
     */
    struct
    GetTakeBackPawnDropMoves
    {
      bool verbose;
      GetTakeBackPawnDropMoves(bool verbose = false)
	: verbose(verbose) {}

      typedef move_action::Store action_t;

      template <Player P>
      void generate(const ntesuki_ng_state_t& state,
		    MoveVector& moves,
		    Position lastTo)
      {
	assert (state.getTurn() == P);
	action_t store(moves);

	//Pawn drop move
	if(state.template hasPieceOnStand<P, PAWN>())
	{
	  for (int x = 9; x > 0; --x)
	  {
	    if (!state.isPawnMaskSet(P, x))
	    {
	      for (int y = 2; y <= 9; ++y)
	      {
		Position pos(x,y);
		Piece p = state.getPieceAt(pos);
		if (p == Piece::EMPTY())
		{
		  store.dropMove(pos,PAWN, P);
		}
	      }
	    }
	  }
	}
	if (lastTo.isPieceStand()) return;
	
	MoveVector moveCandidates;
	move_action::Store store1(moveCandidates);
	move_generator::Capture<P>::generate(static_cast<const NumEffectState &>(state), 
					     lastTo, store1);
	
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
     * 取り返しと玉を動かすことによる defense
     */
    struct
    GetTakeBackKingWalkMoves
    {
      bool verbose;
      GetTakeBackKingWalkMoves(bool verbose = false)
	: verbose(verbose) {}

      typedef move_action::Store action_t;

      template <Player P>
      void generate(const ntesuki_ng_state_t& state,
		    MoveVector& moves,
		    Position lastTo)
      {
	assert (state.getTurn() == P);

	MoveVector moveCandidates;
	move_action::Store store(moveCandidates);

	move_generator::KingWalk<P>::generate(static_cast<const SimpleState &>(state),
					      store);
	if (!lastTo.isPieceStand())
	{
	  move_generator::Capture<P>::generate(static_cast<const NumEffectState &>(state), 
					       lastTo, store);
	}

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
     * IJCAI2005 に向けて
     * - 実装済み
     * -- 取り返し
     * -- 玉を動かす
     * -- 玉のまわり 8近傍に駒を打つ
     * -- 玉の逃げ道を空ける     
     * -- 玉のまわり8近傍に利きをつけている駒(25近傍の駒?)を取る
     * - 未実装
     * -- 玉のまわり 8近傍の駒を取る
     * -- 玉のまわり 8近傍に(守りの)利きをつけるによる defense
     * -- 最後に動かした大駒から八近傍へ利きがある場合、
     *    その利きの途中のマスで、自分が利きがあるところに駒を打つ
     * - 相手からの反撃のうち
     * -- 駒を取りつつ王手(特に銀がないときの銀取りのような手)
     */
    struct
    GetRichDefenseMoves
    {
      bool verbose;
      GetRichDefenseMoves(bool verbose = false)
	: verbose(verbose) {}

      typedef move_action::Store action_t;

      template <Player P>
      void generate(const ntesuki_ng_state_t& state,
		    MoveVector& moves,
		    Position lastTo)
      {
	assert (state.getTurn() == P);

	MoveVector move_candidates;
	move_action::Store store_candidates(move_candidates);

	move_generator::KingWalk<P>::
	  generate(static_cast<const SimpleState &>(state),
		   store_candidates);
	move_generator::OpenKingRoad<P>::
	  generate(static_cast<const SimpleState &>(state),
		   store_candidates);
	move_generator::CaptureEffectToAroundKing8<P>::
	  generate(state, store_candidates);
#if 0
	if (!lastTo.isPieceStand())
	{
	  move_generator::Capture<P>::
	    generate(static_cast<const NumEffectState &>(state), lastTo,
		     store_candidates);
	}
#endif
	
	//these are non drop moves that could be 'non safe moves'
	using namespace osl::move_classifier;
	for (unsigned int i = 0; i < move_candidates.size(); ++i)
	{
	  const Move m = move_candidates[i];

	  if (PlayerMoveAdaptor<SafeMove>::isMember(state, m))
	  {
	    moves.push_back(m);
	  }
	}

	//drop moves that are always safe
	move_action::Store store(moves);
	move_generator::DropAroundKing8<P>::
	  generate(static_cast<const SimpleState &>(state), store);

	moves.unique();
      }  
    };
  } //ntesuki
} //osl
#endif /* _NTEUSKI_MOVE_GENERATOR_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
