/* checkFilter.h
 */
#ifndef _MOVE_ACTION_CHECK_FILTER_H
#define _MOVE_ACTION_CHECK_FILTER_H
#include "osl/position.h"
#include "osl/player.h"
#include "osl/ptype.h"
#include "osl/move_action/concept.h"
#include "osl/move_classifier/check.h"

namespace osl
{
  namespace move_action
  {
    
    /**
     * 着手した手がたまたま相手への王手になっている手を生成
     */
    template<Player P,class State,class OrigAction>
    struct CheckFilter
    {
      BOOST_CLASS_REQUIRE(OrigAction,osl::move_action,Concept);
      const State& state;
      OrigAction & action;
    public:
      CheckFilter(const State& s, OrigAction & action) 
	: state(s), action(action) {
      }
      void simpleMove(Position from,Position to,Ptype ptype, bool isPromote,Player p){
	assert(p == P);
	Ptype newPtype=(isPromote?promote(ptype):ptype);
	if(move_classifier::Check<P,State>::isDirectCheck(state,newPtype,from,to) ||
	   move_classifier::Check<P,State>::isOpenCheck(state,newPtype,from,to))
	  action.simpleMove(from,to,ptype,isPromote,P);
      }
      void unknownMove(Position from,Position to,Piece p1,Ptype ptype,bool isPromote,Player p){
	Ptype newPtype=(isPromote?promote(ptype):ptype);
	if(move_classifier::Check<P,State>::isDirectCheck(state,newPtype,from,to) ||
	   move_classifier::Check<P,State>::isOpenCheck(state,newPtype,from,to))
	  action.unknownMove(from,to,p1,ptype,isPromote,P);
      }
      void dropMove(Position to,Ptype ptype,Player p){
	assert(p == P);
	if(move_classifier::Check<P,State>::isDirectCheck(state,newPtype,from,to))
	  action.dropMove(to,ptype,P);
      }
    };
  } // namespace move_action
} // namespace osl

#endif /* _MOVE_ACTION_CHECK_FILTER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
