/* move_adaptor.h
 */
#ifndef _MOVE_CLASSIFIER_MOVE_ADAPTOR_H
#define _MOVE_CLASSIFIER_MOVE_ADAPTOR_H

#include "osl/position.h"
#include "osl/player.h"
#include "osl/ptype.h"
#include "osl/piece.h"
#include "osl/move.h"
namespace osl
{
  namespace move_classifier
  {
    template <class Classifier>
    struct MoveAdaptor
    {
      template <class State>
      static bool isMember(const State& state, Move m) 
      {
	return Classifier::isMember(state, getPtype(m), getFrom(m), getTo(m));
      }
    };
    
  } // namespace move_classifier
} // namespace osl

#endif /* _MOVE_CLASSIFIER_MOVE_ADAPTOR_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
