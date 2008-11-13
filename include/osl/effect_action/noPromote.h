#ifndef _NO_PROMOTE_MOVE_ACTION_H
#define _NO_PROMOTE_MOVE_ACTION_H

#include "osl/move_action/concept.h"
namespace osl
{
  namespace effect_action
  {
    /**
     * 成駒は動かない
     */
    template<class Action>
    class NoPromote
    {
      BOOST_CLASS_REQUIRE(Action,osl::move_action,Concept);
    private:
      const NumEffectState& state;
      Action& ac;
    public:
      NoPromote(const NumEffectState& s, Action & a) : state(s), ac(a){}
      template<Player P,Ptype Type>
      void doActionPtype(Piece p1,Position to){
	if(!p1.isPromoted())
	  ac.unknownMove(p1.position(),to,state.getPieceAt(to),Type,false,P);
      }
      template<Player P>
      void doAction(Piece p1,Position to){
	if(!p1.isPromoted())
	  ac.unknownMove(p1.position(),to,state.getPieceAt(to),p1.ptype(),false,P);
      }
      bool done() const{ return false;}
    };
  } //namespace effect_action
} // namespace osl
#endif // _NO_PROMOTE_MOVE_ACTION_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
