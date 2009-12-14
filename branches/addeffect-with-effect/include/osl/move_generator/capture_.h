/* capture_.h
 */
#ifndef OSL_MOVE_GENERATOR_CAPTURE_H
#define OSL_MOVE_GENERATOR_CAPTURE_H

#include "osl/state/numEffectState.h"
#include "osl/move_action/concept.h"
#include "osl/move_action/store.h"
#include "osl/container/moveVector.h"

namespace osl
{
  namespace move_generator
  {
    /**
     * 駒を取る手を生成
     */
    template<Player P>
    class Capture
    {
      // BOOST_CLASS_REQUIRE(Action,osl::move_action,Concept);
    public:
      /**
       * @param target 取る駒の位置 (can be empty)
       */
      template<class Action>
      static void generate(const NumEffectState& state,Position target,
			   Action& action);
      static void generate(const NumEffectState& state,Position target,
			   MoveVector& out)
      {
	move_action::Store store(out);
	generate(state, target, store);
      }
      template<class Action>
      static void generateShouldPromote(const NumEffectState& state,Position target,
					Action& action);
      static void generateShouldPromote(const NumEffectState& state,Position target,
					MoveVector& out)
      {
	move_action::Store store(out);
	generateShouldPromote(state, target, store);
      }
      /**
       * @param target 取る駒の位置 (can be empty)
       * @param piece  この駒以外で取る
       */
      template<class Action>
      static void escapeByCapture(const NumEffectState& state,Position target,
				  Piece piece,Action& action);
    };

    /**
     * Capture の Player で特殊化できないバージョン．
     * Player で特殊化した Action でinstantiate すると無駄なので注意．
     */
    struct GenerateCapture
    {
      template<class Action>
      static void generate(Player p, const NumEffectState& state,Position target,
			   Action& action)
      {
	if (p == BLACK)
	  Capture<BLACK>::generate(state,target,action);
	else
	  Capture<WHITE>::generate(state,target,action);
      }
      static void generate(Player p, const NumEffectState& state,Position target,
			   MoveVector& out)
      {
	move_action::Store store(out);
	generate(p, state, target, store);
      }
      template<class Action>
      static void escapeByCapture(Player p, const NumEffectState& state,Position target,
				  Piece piece,Action& action)
      {
	if (p == BLACK)
	  Capture<BLACK>::escapeByCapture(state,target,piece,action);
	else
	  Capture<WHITE>::escapeByCapture(state,target,piece,action);
      }
    };
    
  } // namespace move_generator
} // namespace osl


#endif /* OSL_MOVE_GENERATOR_CAPTURE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
