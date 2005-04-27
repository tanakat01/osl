/* ntesukiMoveGenerator.h
 */
#ifndef _NTEUSKI_MOVE_GENERATOR_H
#define _NTEUSKI_MOVE_GENERATOR_H

#include "osl/container/moveVector.h"
#include "osl/state/numEffectState.h"

namespace osl {
  namespace ntesuki {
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

      NtesukiAttackMoveGenerator(bool verbose = false);
      virtual ~NtesukiAttackMoveGenerator();
      template <Player P>
      void generate(const NumEffectState& state,
		    osl::MoveVector& moves);
      virtual void generateSlow(const Player P,
			   const NumEffectState& state,
			   osl::MoveVector& moves)
      {
	if (P == BLACK)
	  generate<BLACK>(state, moves);
	else
	  generate<WHITE>(state, moves);
      }
    };

    struct
    NtesukiDefenseMoveGenerator
    {
      bool verbose;

      NtesukiDefenseMoveGenerator(bool verbose = false);
      virtual ~NtesukiDefenseMoveGenerator();
      template <Player P>
      void generate(const NumEffectState& state,
		    osl::MoveVector& moves,
		    const Position& last_to);
      virtual void generateSlow(const Player P,
				const NumEffectState& state,
				osl::MoveVector& moves,
				const Position& last_to)
      {
	if (P == BLACK)
	  generate<BLACK>(state, moves, last_to);
	else
	  generate<WHITE>(state, moves, last_to);
      }
    };

    /* ----------------------------------------------------------------------
     * ATTACK
     * ----------------------------------------------------------------------
     */
    /**
     * 主にテストで使うための move generator. 全ての手を生成する.
     */
    struct GetAllAttackMoves : public NtesukiAttackMoveGenerator 
    {
      GetAllAttackMoves(bool verbose = false);
      ~GetAllAttackMoves();
      template <Player P>
      void generate(const NumEffectState& state,
		    osl::MoveVector& moves);
      void generateSlow(const Player P,
			const NumEffectState& state,
			osl::MoveVector& moves)
      {
	if (P == BLACK)
	  generate<BLACK>(state, moves);
	else
	  generate<WHITE>(state, moves);
      }
    };

    /**
     * 通常使う関数、ただし 1手{すき,必死}専用.
     * 次の手を生成する:
     *  - 王に迫る可能性のある手(25近傍に利きをつける手)
     *  - 角道・飛車道を空ける手 (CHECK)
     *  - 取る手
     */

    struct GetAttackMoves : public NtesukiAttackMoveGenerator 
    {
      GetAttackMoves(bool verbose = false);
      ~GetAttackMoves();
      template <Player P>
      void generate(const NumEffectState& state,
		    osl::MoveVector& moves);
      void generateSlow(const Player P,
			const NumEffectState& state,
			osl::MoveVector& moves)
      {
	if (P == BLACK)
	  generate<BLACK>(state, moves);
	else
	  generate<WHITE>(state, moves);
      }
    };

    /**
     * 通常使う関数、3手で敵玉に攻撃できるような手を生成.
     * 次の手を生成する:
     *  - 3手で王に迫る可能性のある手(3手で 25近傍に利きをつける手)
     *  - 角道・飛車道を空ける手 (CHECK)
     *  - 取る手
     */
    struct GetMultipleAttackMoves : public NtesukiAttackMoveGenerator 
    {
      GetMultipleAttackMoves(bool verbose = false);
      ~GetMultipleAttackMoves();
      template <Player P>
      void generate(const NumEffectState& state,
		    osl::MoveVector& moves);
      void generateSlow(const Player P,
			const NumEffectState& state,
			osl::MoveVector& moves)
      {
	if (P == BLACK)
	  generate<BLACK>(state, moves);
	else
	  generate<WHITE>(state, moves);
      }
    };

    /* ----------------------------------------------------------------------
     * DEFENSE
     * ----------------------------------------------------------------------
     */
    /**
     * 主にテストで使うための move generator. 全ての手を生成する.
     */
    struct GetAllDefenseMoves : public NtesukiDefenseMoveGenerator 
    {
      GetAllDefenseMoves(bool verbose = false);
      ~GetAllDefenseMoves();
      template <Player P>
      void generate(const NumEffectState& state,
		    osl::MoveVector& moves,
		    const Position& last_to);
      void generateSlow(const Player P,
			const NumEffectState& state,
			osl::MoveVector& moves,
			const Position& last_to)
      {
	if (P == BLACK)
	  generate<BLACK>(state, moves, last_to);
	else
	  generate<WHITE>(state, moves, last_to);
      }
    };

    /**
     * IJCAI2005 に向けて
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
    struct GetDefenseMoves : public NtesukiDefenseMoveGenerator 
    {
      GetDefenseMoves(bool verbose = false);
      ~GetDefenseMoves();
      template <Player P>
      void generate(const NumEffectState& state,
		    osl::MoveVector& moves,
		    const Position& last_to);
      void generateSlow(const Player P,
			const NumEffectState& state,
			osl::MoveVector& moves,
			const Position& last_to)
      {
	if (P == BLACK)
	  generate<BLACK>(state, moves, last_to);
	else
	  generate<WHITE>(state, moves, last_to);
      }
    };
  } //ntesuki
} //osl
#endif /* _NTEUSKI_MOVE_GENERATOR_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
