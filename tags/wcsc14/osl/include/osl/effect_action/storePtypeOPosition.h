/* storePtypeOPosition.h
 */
#ifndef _STORE_PTYPEO_POSITION_H
#define _STORE_PTYPEO_POSITION_H
#include "osl/ptypeOPositionVector.h"
namespace osl
{
  namespace effect_action
  {
    /**
     * PtypeOPositionVector ¤Ë³ÊÇ¼
     */
    struct StorePtypeOPosition
    {
      PtypeOPositionVector *out;
      Position target;
      StorePtypeOPosition(PtypeOPositionVector *s, Position t) 
	: out(s), target(t)
      {
      }
      template<Player P,Ptype Type>
      void doActionPtype(Piece p)
      {
	store(p);
      }
      template<Player P>
      void doAction(Piece p, Position)
      {
	store(p);
      }
    
      void store(Piece p)
      {
	const PtypeO ptypeO = getPtypeO(p);
	out->push_back(std::make_pair(ptypeO, getPosition(p)));
      }
    };
  } // namespace effect_action
} // namespace osl
#endif // _STORE_PTYPEO_POSITION_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
