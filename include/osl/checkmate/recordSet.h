/* recordSet.h
 */
#ifndef _CHECK_RECORDSET_H
#define _CHECK_RECORDSET_H

#include <ext/hash_set>

namespace osl
{
  namespace checkmate
  {
    class CheckHashRecord;
  }
}

namespace __gnu_cxx
{
  template <class T> struct hash;
  template <> struct hash<const osl::checkmate::CheckHashRecord*>
  {
    size_t operator()(const osl::checkmate::CheckHashRecord *record) const
    {
      return reinterpret_cast<size_t>(record)/8;
    }
  };
}

namespace osl
{
  namespace checkmate
  {
    struct RecordSet : public __gnu_cxx::hash_set<const CheckHashRecord*>
    {
    };
  } // namespace checkmate
} // namespace osl

#endif /* _CHECK_RECORDSET_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
