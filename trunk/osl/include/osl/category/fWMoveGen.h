/* fWMoveGen.h
 */
#ifndef _FWMOVEGEN_H
#define _FWMOVEGEN_H

#include "osl/category/fullWidth.h"
#include "osl/category/classify.h"
#include "osl/category/categoryList.h"
namespace osl
{
  /**
   * 指手生成と実現確率
   */
  namespace category
  {
    /** 
     * 全幅探索用
     * @see StandardMoveGenerator
     */
    typedef CategoryList<Classify<CategoryList<FullWidth > > > FWMoveGen;
  }
  using category::FWMoveGen;
}


#endif /* _FWMOVEGEN_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
