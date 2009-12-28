/** obsolete */
#if 0
/* checkFilter.h
 */
#ifndef _MOVE_ACTION_CHECK_FILTER_H
#define _MOVE_ACTION_CHECK_FILTER_H
#include "osl/position.h"
#include "osl/player.h"
#include "osl/ptype.h"
#include "osl/move_action/concept.h"
#include "osl/move_classifier/check_.h"

namespace osl
{
  namespace move_action
  {
    
    /**
     * 自玉に王手がかかっていない状況から
     * 着手して自殺手になる手を除く
     */
    template<Player P,class OrigAction>
    struct CheckFilter
    {
      BOOST_CLASS_REQUIRE(OrigAction,osl::move_action,Concept);
      const NumEffectState& state;
      OrigAction & action;
    public:
      CheckFilter(const NumEffectState& s, OrigAction & action) 
	: state(s), action(action) {
      }
      void simpleMove(Position from,Position to,Ptype ptype, bool isPromote,Player p,Move move){
	assert(p == P);
	typedef move_classifier::Check<P> check_t;
	if(check_t::isDirectCheck(state,ptype,to) ||
	   move_classifier::OpenCheck<P>::isMember(state,ptype,from,to))
	  action.simpleMove(from,to,ptype,isPromote,P,move);
      }
      void unknownMove(Position from,Position to,Piece p1,Ptype ptype,bool isPromote,Player p,Move move){
	if(move_classifier::DirectCheck<P>::isMember(state,ptype,to) ||
	   move_classifier::OpenCheck<P>::isMember(state,ptype,from,to))
	  action.unknownMove(from,to,p1,ptype,isPromote,P,move);
      }
      void dropMove(Position to,Ptype ptype,Player p,Move move){
	assert(p == P);
	if(move_classifier::DirectCheck<P>::isMember(state,ptype,to))
	  action.dropMove(to,ptype,P,move);
      }
      // old interfaces
      void simpleMove(Position from,Position to,Ptype ptype, 
		      bool isPromote,Player p)
      {
	simpleMove(from,to,ptype,isPromote,p,
		   Move(from,to,ptype,PTYPE_EMPTY,isPromote,p));
      }
      void unknownMove(Position from,Position to,Piece captured,
		       Ptype ptype,bool isPromote,Player p)
      {
	unknownMove(from,to,captured,ptype,isPromote,p,
		    Move(from,to,ptype,captured.ptype(),isPromote,p));
      }
      void dropMove(Position to,Ptype ptype,Player p)
      {
	dropMove(to,ptype,p,
		 Move(to,ptype,p));
      }
    };
  } // namespace move_action
} // namespace osl

#endif /* _MOVE_ACTION_CHECK_FILTER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
#endif
