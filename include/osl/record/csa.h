#ifndef _CSA_H
#define _CSA_H

#include "osl/piece.h"
#include "osl/move.h"
#include <string>
#include <iosfwd>
namespace osl
{
  class SimpleState;
  namespace record
  {
    /**
     * CSA形式.
     * CSA形式の定義 http://www.computer-shogi.org/wcsc12/record.html
     */
    namespace csa
    {
      struct CsaIOError;

      Move strToMove(const std::string& s,const SimpleState& st);
      Player charToPlayer(char c);
      Position strToPos(const std::string& s);
      Ptype strToPtype(const std::string& s);

      std::string show(Move);
      std::string show(Position);
      std::string show(Ptype);
      std::string show(Piece);
      std::string show(Player);

    } // namespace csa
  } // namespace record

  // obsolete functions,
  // only for backward compatibility
  std::ostream& csaShow(std::ostream& os, Move move);
  std::ostream& csaShow(std::ostream&, Position);
  std::ostream& csaShow(std::ostream& os, Piece piece);
  std::ostream& csaShow(std::ostream& os, Ptype ptype);

} // namespace osl
#endif /* _CSA_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
