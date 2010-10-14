#ifndef _GENERATE_OPEN_MOVES_H
#define _GENERATE_OPEN_MOVES_H
#include "osl/move_generator/pieceOnBoard.h"
#include "osl/move_generator/promoteType.h"
#include "osl/move_action/concept.h"
#include "osl/state/numEffectState.h"
#include <boost/static_assert.hpp>
// Open<StoreMoveAction> 以外の組み合わせで使うときは
// open.tcc もinclude すること (但しコンパイル時間がかかるので推奨しない)

namespace osl
{
  namespace move_generator
  {
    /**
     * 長い利きを止めている駒を動かして, 利きを伸ばす.
     * 
     * ただし，駒を動かした結果, Position toに利くようなものは取り除く
     */
    template<class Action>
    class Open
    {
      // BOOST_CLASS_REQUIRE(Action,osl::move_action,Concept);
    public:
      template<Player P>
      static void generate(const NumEffectState& state,Piece p,Action& action,Position to,Direction dir);
      
    };

    struct GenerateOpen
    {
      template<class Action>
      static void 
      generate(Player pl,const NumEffectState& state,Piece p,
	       Action& action,Position to,Direction dir)
      {
	if (pl == BLACK)
	  Open<Action>::template generate<BLACK>(state, p, action, to, dir);
	else
	  Open<Action>::template generate<WHITE>(state, p, action, to, dir);
      }
    };
    
  } // namespace move_generator
} // namespace osl
#endif /* _GENERATE_OPEN_MOVES_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
