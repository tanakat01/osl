/* recursiveDoUndoMove.h
 */
#ifndef _RECURSIVEDOUNDOMOVE_H
#define _RECURSIVEDOUNDOMOVE_H

#include "osl/position.h"
#include "osl/applyMove.h"
#include "osl/move.h"
#include <cppunit/extensions/HelperMacros.h>
#include <cstddef>
namespace osl
{
  template <Player P,class State>
  struct RecursiveDoUndoMove
  {
    State& state;
    const Move *cur;
    const Move *last;
    size_t *depth;
  public:
    RecursiveDoUndoMove(State& s, const Move *c, const Move *l, size_t *d)
      : state(s), cur(c), last(l), depth(d)
    {
      *depth+=1;
    }
    void operator()(Position lastTo);
  };

  template <Player P,class State>
  void RecursiveDoUndoMove<P,State>::operator()(Position lastTo)
  {
    CPPUNIT_ASSERT((getTo(*cur) == lastTo)
		   || (std::cerr << state, 0));
    CPPUNIT_ASSERT(state.isConsistent(true)
		   || (std::cerr << state << "index=" << depth << ",move=" << *cur << "\n",0));
    State backupState(state);
    if(++cur==last) 
      return;
    CPPUNIT_ASSERT(state.isValidMove(*cur));
    typedef RecursiveDoUndoMove<PlayerTraits<P>::opponent,State> next_t;
    next_t nextCall(state, cur,last, depth);
    ApplyMove<PlayerTraits<P>::opponent>::doUndoMove
      (state, *cur,nextCall);
    CPPUNIT_ASSERT(state.isConsistent(true));
    CPPUNIT_ASSERT(state == backupState);
  }

} // namespace osl


#endif /* _RECURSIVEDOUNDOMOVE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
