/* recordSet.h
 */
#ifndef _SEARCH_RECORDSET_H
#define _SEARCH_RECORDSET_H

#include <ext/hash_set>

namespace osl
{
  namespace search
  {
    class SimpleHashRecord;
  }
}

namespace __gnu_cxx
{
  template <class T> struct hash;
  template <> struct hash<const osl::search::SimpleHashRecord*>
  {
    size_t operator()(const osl::search::SimpleHashRecord *record) const
    {
      return reinterpret_cast<size_t>(record)/8;
    }
  };
}

namespace osl
{
  namespace search
  {
    struct RecordSet : public __gnu_cxx::hash_set<const SimpleHashRecord*>
    {
    };
  } // namespace search
} // namespace osl

#endif /* _SEARCH_RECORDSET_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
