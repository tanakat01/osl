/* shouldPromoteFilter.h
 */
#ifndef OSL_SHOULDPROMOTEFILTER_H
#define OSL_SHOULDPROMOTEFILTER_H

#include "osl/state/numEffectState.h"
#include "osl/move_action/concept.h"

namespace osl
{
  /**
   * 飛車角歩の不成を生成しない
   * @see osl::search::ShouldPromoteCut
   */
  namespace move_action
  {
    template<Player P>
    struct ShouldPromoteFilterBase
    {
      static bool ignore(Position from, Position to, Ptype ptype, bool is_promote)
      {
	if (is_promote)
	  return false;
	if (ptype == LANCE)
	  return ! PtypePlayerTraits<LANCE,P>::canDropTo(to + DirectionPlayerTraits<U,P>::offset());
	if (ptype == PAWN || ptype == ROOK || ptype == BISHOP)
	  return to.canPromote<P>() || from.canPromote<P>();
	return false;
      }
    };

    template<Player P,class BaseAction>
    class ShouldPromoteFilter : ShouldPromoteFilterBase<P>
    {
      BOOST_CLASS_REQUIRE(BaseAction,osl::move_action,Concept);
      const NumEffectState& state;
      BaseAction & action;
    public:
      ShouldPromoteFilter(const NumEffectState& s, BaseAction & action)
	: state(s), action(action)
      {
      }
      void simpleMove(Position from,Position to,Ptype ptype, bool is_promote,Player /* p */)
      {
	if(! this->ignore(from, to, ptype, is_promote))
	  action.simpleMove(from,to,ptype,is_promote,P);
      }
      void unknownMove(Position from,Position to,Piece p1,Ptype ptype,bool is_promote,Player /* p */)
      {
	if(! this->ignore(from, to, ptype, is_promote))
	  action.unknownMove(from,to,p1,ptype,is_promote,P);
      }
      void dropMove(Position to,Ptype ptype,Player /* p */)
      {
	action.dropMove(to,ptype,P);
      }
    };
  } // namespace move_action
} // namespace osl


#endif /* OSL_SHOULDPROMOTEFILTER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
