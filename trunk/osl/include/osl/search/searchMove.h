/* searchMove.h
 */
#ifndef _SEARCHMOVE_H
#define _SEARCHMOVE_H

#include "osl/moveLogProb.h"

namespace osl
{
  namespace search
  {
    class SimpleHashRecord;
    struct SearchMove
    {
      MoveLogProb move_log_prob;
      SimpleHashRecord *record;
      SearchMove : record(0)
      {
      }
      const Move getMove() const { return move_log_prob.getMove(); }
      const MoveLogProb moveLogProb() const { return move_log_prob; }
    };
  } // namespace search

} // namespace osl


#endif /* _SEARCHMOVE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
