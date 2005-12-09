/* probTableDefine.h
 */
#ifndef OSL_PROBTABLEDEFINE_H
#define OSL_PROBTABLEDEFINE_H

#include "osl/oslConfig.h"

#define DEF_CATEGORY_TABLE(T,C) T C::probTable(osl::OslConfig::home_c_str(), C::getName())
#define DEF_CATEGORY_TABLE_IP(T,C) Interpolator<T> C::probTable(osl::OslConfig::home_c_str(), C::getName())

#endif /* OSL_PROBTABLEDEFINE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
