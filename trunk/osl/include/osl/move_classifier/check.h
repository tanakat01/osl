/* safeMove.h
 */
#ifndef _MOVE_CLASSIFIER_CHECK_H
#define _MOVE_CLASSIFIER_CHECK_H
#include "osl/position.h"
#include "osl/player.h"
#include "osl/ptype.h"
#include "osl/move_classifier/kingOpenMove.h"
namespace osl
{
  namespace move_classifier
  {
    template <Player P>
    struct Check
    {
      template <class State>
      static bool isOpenCheck(const State& state, 
			      Ptype ptype,Position from,Position to){
	return KingOpenMove<PlayerTraits<P>::opponent>::isKingOpenMove(state,ptype,from,to);
      }
      /**
       * promote move の時 ptypeはpromote後のもの
       */
      template <class State>
      static bool isDirectCheck(const State& state, 
				Ptype ptype,Position to){
	/**
	 * 最初から王手ということはない．
	 */
	assert(!state.template hasEffectBy<P>(state.template getKingPosition<PlayerTraits<P>::opponent>()));
	/**
	 * stateを動かしていないので，fromにある駒がtoからの利きを
	 * blockすることは
	 * あるが，blockされた利きが王手だったとすると，動かす前から王手
	 * だったとして矛盾するのでOK
	 */
       return state.hasEffectFromTo(newPtypeO(P,ptype),to,
				    state.template getKingPosition<PlayerTraits<P>::opponent>());
      }
      /**
       * promote move の時 ptypeはpromote後のもの
       */
      template <class State>
      static bool isCheck(const State& state, 
			  Ptype ptype,Position from,Position to){
	if(isDirectCheck(state,ptype,to)) return true;
	if(isOffBoard(from)) return false;
	return isOpenCheck(state,ptype,from,to);
      }
    };
  }
}
#endif /* _MOVE_CLASSIFIER_CHECK_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
