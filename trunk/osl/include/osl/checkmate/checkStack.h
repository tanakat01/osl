/* checkStack.h
 */
#ifndef _CHECKSTACK_H
#define _CHECKSTACK_H

#include "osl/checkmate/checkMove.h"
#include "osl/fixedCapacityVector.h"
#include "osl/pathEncoding.h"
#include <iosfwd>
namespace osl
{
  namespace checkmate
  {
    class CheckHashRecord;
    class CheckMove;
    struct CheckStackEntry
    {
      CheckMove move;
      const char *name;
      const CheckHashRecord *record;
      PathEncoding path;
      unsigned int proofLimit, disProofLimit;
      CheckStackEntry(const CheckMove *nextMove,
		      const char *name, 
		      const CheckHashRecord *record, 
		      const PathEncoding&,
		      unsigned int proofLimit=0, 
		      unsigned int disProofLimit=0);
      CheckStackEntry() : move(MOVE_INVALID), name(""), record(0),
			  proofLimit(0), disProofLimit(0)
      {
      }
    };
    class CheckStack : public FixedCapacityVector<CheckStackEntry,512> 
    {
    public:
      ~CheckStack();
      const_iterator find(const CheckHashRecord *record);
      const_iterator findCover(Player attacker, const CheckHashRecord *record);
      /**
       * 最後のエントリ以外に存在するか
       */
      bool findNotLast(const CheckHashRecord *record)
      {
	const_iterator pos = find(record);
	return (pos - begin()) < (int)size()-1;
      }
    };

    std::ostream& operator<<(std::ostream& os, const CheckStack& s);
    std::ostream& operator<<(std::ostream& os, const CheckStackEntry& e);
  }
}

#endif /* _CHECKSTACK_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
