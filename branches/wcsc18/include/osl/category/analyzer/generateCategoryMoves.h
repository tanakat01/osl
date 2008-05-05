/* generateCategoryMoves.h
 */
#ifndef OSL_GENERATECATEGORYMOVES_H
#define OSL_GENERATECATEGORYMOVES_H

#include "osl/category/analyzer/categoryMoveVector.h"
namespace osl
{
  namespace category
  {
    namespace analyzer
    {
      class GenerateCategoryMoves
      {
	class Helper;
	class DetailFinder;
      public:
	template <class Categories>
	static void generateAndSet(const CategoryEnv& env, CategoryMoveVector&);
	template <class Categories>
	static void generateAndSetDetailed(const CategoryEnv& env, CategoryMoveVector&);
      };
    } // namespace analyzer
  } // namespace category
} // namespace osl


#endif /* OSL_GENERATECATEGORYMOVES_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
