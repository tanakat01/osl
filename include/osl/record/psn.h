/* psn.h
 */
#ifndef _PSN_H
#define _PSN_H

#include "osl/move.h"
#include <string>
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
      Move strToMove(const std::string&, const SimpleState&);
      Position strToPos(const std::string&);
      Ptype charToPtype(char);

      std::string show(Move);
      std::string show(Position);
      char show(Ptype);
    }
  } // record
} // osl


#endif /* _PSN_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
