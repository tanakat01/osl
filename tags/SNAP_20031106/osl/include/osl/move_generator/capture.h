/* generateCaptureMoves.h
 */
#ifndef _GENERATECAPTUREMOVES_H
#define _GENERATECAPTUREMOVES_H

#include "osl/position.h"
#include "osl/player.h"
#include "osl/piece.h"
#include "osl/move_action/concept.h"
// CaptureMoves<NumEffectState, StoreMoveAction> 以外の組み合わせで使うときは
// generateCaptureMoves.tcc もinclude すること (但しコンパイル時間がかかるので推奨しない)

namespace osl
{
  namespace move_generator
  {
    /**
     * 駒を取る手を生成
     */
    template<class State,class Action>
    class Capture
    {
      BOOST_CLASS_REQUIRE(Action,osl::move_action,Concept);
    public:
      /**
       * @param target 取る駒の位置 (can be empty)
       */
      template<Player P>
      static void generateMoves(const State& state,Position target,
				Action& action);
      static void generateMoves(Player p, const State& state,Position target,
				Action& action);
      /**
       * @param target 取る駒の位置 (can be empty)
       * @param piece  この駒以外で取る
       */
      template<Player P>
      static void generateMovesNotBy(const State& state,Position target,
				     Piece piece,Action& action);
      static void generateMovesNotBy(Player p, const State& state,Position target,
				     Piece piece,Action& action);
    };
  } // namespace move_generator
} // namespace osl


#endif /* _GENERATECAPTUREMOVES_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
