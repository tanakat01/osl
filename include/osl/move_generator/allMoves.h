#ifndef _GENERATE_ALL_MOVES_H
#define _GENERATE_ALL_MOVES_H
#include "osl/misc/loki.h"
#include "osl/player.h"
#include "osl/ptype.h"
#include "osl/position.h"
#include "osl/direction.h"
#include "osl/piece.h"
#include "osl/move_action/concept.h"
#include "osl/container/bitXmask.h"
#include <boost/static_assert.hpp>

// AllMoves<PawnMaskState, StoreMoveAction> 以外の組み合わせで使う場合は
// generateAllMoves.tcc も include すること (但しコンパイル時間がかかるので推奨しない)

namespace osl
{
  namespace container
  {    
    class MoveVector;
  }
  namespace move_generator
  {
    /**
     * 全ての手を生成
     *
     * @param Action move_action
     */
    template<class State,class Action>
    class AllMoves
    {
      BOOST_CLASS_REQUIRE(Action,osl::move_action,Concept);
      BOOST_STATIC_ASSERT(sizeof(typename State::simple_board_t));
    public:
      template<Player P,Ptype Type>
      static void generateMovesPtype(const State& state, Action& action);

      template<Player P>
      static void generateMovesOnBoard(const State& state, Action& action);

      /**
       * StateがpawnMaskを持たない時に
       * pawnMaskを作りながら手を生成する
       * pawn限定
       */
      template<Player P>
      static void generateMovesPawn(const State& state, Action& action,BitXmask& pawnMask);

      template<Player P>
      static void generateMoves(const State& state, Action& action);

      template<Player P>
      static void generateMoves(const State& state, Action& action,Int2Type<true> stateHasPawnMask);
      template<Player P>
      static void generateMoves(const State& state, Action& action,Int2Type<false> stateHasPawnMask);


      static void generateMoves(Player p, const State& state, Action& action)
      {
	if(p==BLACK)
	  generateMoves<BLACK>(state,action);
	else
	  generateMoves<WHITE>(state,action);
      }
    };

  } // namespace move_generator

  struct GenerateAllMoves
  {
    template <class State>
    static void generate(Player p, const State& state, container::MoveVector&);
  };
} // namespace osl

#endif /* _GENERATE_ALL_MOVES_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
