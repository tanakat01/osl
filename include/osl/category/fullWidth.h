/* fullWidth.h
 */
#ifndef _FULLWIDTH_H
#define _FULLWIDTH_H

#include "osl/category/categoryEnv.h"
#include "osl/category/categoryTraits.h"

namespace osl
{
  namespace category
  {
    /**
     * Á´ÉýÃµº÷ÍÑ
     */
    struct FullWidth : public FixedProbabilityCategory
    {
      static const char *getName() { return "FullWidth"; }
      static const FixedValueTable probTable; // 500;
      static bool isInCategory(const CategoryEnv& env, Move)
      {
	return true;
      }
    };
  } // namespace category
} // namespace osl

#endif /* _FULLWIDTH_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
