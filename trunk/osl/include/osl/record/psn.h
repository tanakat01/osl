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
      const Move strToMove(const std::string&, const SimpleState&);
      const Position strToPos(const std::string&);
      Ptype charToPtype(char);

      const std::string show(Move);
      const std::string show(Position);
      char show(Ptype);
    }
  } // record
} // osl


#endif /* _PSN_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
