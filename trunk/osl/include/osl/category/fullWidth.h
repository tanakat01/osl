/* fullWidth.h
 */
#ifndef _FULLWIDTH_H
#define _FULLWIDTH_H

#include "osl/category/categoryEnv.h"
#include "osl/category/categoryTraits.h"

namespace osl
{
  namespace container
  {    
    class MoveVector;
  }
  namespace category
  {
    /**
     * 全幅探索用
     */
    struct FullWidth : public FixedProbabilityCategory
    {
      static const char *getName() { return "FullWidth"; }
      static const FixedValueTable probTable; // 500;
      /**
       * 王手の時は逃げる手のみ，そうでなければ全ての手を生成
       */
      static void generate(const CategoryEnv& env, container::MoveVector& out);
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
