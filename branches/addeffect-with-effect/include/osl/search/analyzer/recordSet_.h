/* recordSet.h
 */
#ifndef _SEARCH_RECORDSET_H
#define _SEARCH_RECORDSET_H

#include "osl/container/pointerSet.h"

namespace osl
{
  namespace search
  {
    class SimpleHashRecord;
  }
}

namespace osl
{
  namespace search
  {
    namespace analyzer
    {
      struct RecordSet : public container::PointerSet<SimpleHashRecord>
      {
	RecordSet();
	~RecordSet();
      };
    } // namespace analyzer
  } // namespace search
} // namespace osl

#endif /* _SEARCH_RECORDSET_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
