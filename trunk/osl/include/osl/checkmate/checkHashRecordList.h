/* checkHashRecordList.h
 */
#ifndef _CHECKHASHRECORDLIST_H
#define _CHECKHASHRECORDLIST_H
#include <ext/slist>

namespace osl
{
  namespace checkmate
  {
    struct CheckHashRecord;
    struct CheckHashRecordList : public __gnu_cxx::slist<CheckHashRecord*> 
    {
    };
  } // namespace checkmate
} // namespace osl

#endif /* _CHECKHASHRECORDLIST_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
