/* fWMoveGen.h
 */
#ifndef _FWMOVEGEN_H
#define _FWMOVEGEN_H

#include "osl/category/fullWidth.h"
#include "osl/category/classify.h"
#include "osl/category/categoryList.h"
namespace osl
{
  namespace category
  {
    /** 
     * Á´ÉýÃµº÷ÍÑ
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
