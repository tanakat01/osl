/* checkFilter.h
 */
#ifndef _MOVE_ACTION_CHECK_FILTER_H
#define _MOVE_ACTION_CHECK_FILTER_H
#include "osl/position.h"
#include "osl/player.h"
#include "osl/ptype.h"
#include "osl/move_action/concept.h"
#include "osl/move_classifier/check.h"

using osl::move_classifier::Check;
namespace osl
{
  namespace move_action
  {
    
    /**
     * 自玉に王手がかかっていない状況から
     * 着手して自殺手になる手を除く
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
	/**
	 * promote後のptypeで判定しないと，DirectCheckなのに見逃すこともある
	 */
	Ptype newPtype=(isPromote?promote(ptype):ptype);
	if(move_classifier::Check<P>::template isDirectCheck<State>(state,newPtype,from,to) ||
	   move_classifier::Check<P>::template isOpenCheck<State>(state,newPtype,from,to))
	  action.simpleMove(from,to,ptype,isPromote,P);
      }
      void unknownMove(Position from,Position to,Piece p1,Ptype ptype,bool isPromote,Player p){
	/**
	 * promote後のptypeで判定しないと，DirectCheckなのに見逃すこともある
	 */
	Ptype newPtype=(isPromote?promote(ptype):ptype);
	if(move_classifier::Check<P>::template isDirectCheck<State>(state,newPtype,from,to) ||
	   move_classifier::Check<P>::template isOpenCheck<State>(state,newPtype,from,to))
	  action.unknownMove(from,to,p1,ptype,isPromote,P);
      }
      void dropMove(Position to,Ptype ptype,Player p){
	assert(p == P);
	if(move_classifier::Check<P>::isDirectCheck(state,ptype,to))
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
