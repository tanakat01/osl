/* psn.h
 */
#ifndef _PSN_H
#define _PSN_H

#include "osl/move.h"
#include "osl/stl/string.h"
namespace osl
{
  class SimpleState;
  namespace record
  {
    /**
     * gnushogi で使われるフォーマット.
     * 何種類かある．
     */
    namespace psn
    {
      Move strToMove(const string&, const SimpleState&);
      Position strToPos(const string&);
      Ptype charToPtype(char);

      string show(Move);
      string show(Position);
      char show(Ptype);
    }
  } // record
} // osl


#endif /* _PSN_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
