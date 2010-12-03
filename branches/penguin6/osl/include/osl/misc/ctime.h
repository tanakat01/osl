/* ctime.h
 */
#ifndef OSL_CTIME_H
#define OSL_CTIME_H
#include <ctime>
namespace osl
{
  const char *ctime_r(const time_t *timep, char *buf);
}

#endif /* _CTIME_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
