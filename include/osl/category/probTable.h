/* probTable.h
 */
#ifndef _PROBTABLE_H
#define _PROBTABLE_H

#include "osl/carray.h"
namespace osl
{
  namespace category
  {
    /**
     * 標準の確率表
     * TODO:
     * - 32 毎でなくて64毎で良さそう
     * - +- 90 の区間を考慮に居れて確率とする
     */
    struct PieceValueTable
    {
      static const size_t indexMax = 172;
      /**
       * -2750以上32ごとのprobを与える。
       * @param 取り返し値
       */
      const CArray<int,indexMax> prob32;
      static int getIndex(int diff)
      {
	if (diff>=2750)
	  return 171;
	diff += 2750;
	if (diff < 0)
	  return 0;
	return diff >> 5;
      }
      int operator[](int i) const { return prob32[i]; }
    };

  } // namespace category
} // osl


#endif /* _PROBTABLE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
