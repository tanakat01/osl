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
    struct FullWidth
    {
      static const ProbabilityType probType = FIXED;
      static const char *getName() { return "FullWidth"; }
      static const int fixedProb() { return 500; }
      static bool isInCategory(const CategoryEnv&, Move)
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
