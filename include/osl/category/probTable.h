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
     * 
     */
    template <size_t IndexMax>
    class ProbTable
    {
    protected:
      CArray<int,IndexMax> prob;
      int min;
    public:
      ProbTable();
      virtual ~ProbTable() {}
      explicit ProbTable(const char *home,const char *name);
      void init(const char *filename);
      int operator[](int i) const { return prob[i]; }
      int minProb() const { return min; }
      /** init から呼ばれる */
      virtual void interpolate();
      static size_t indexMax() { return IndexMax; }
    };

    /** 
     * 取り返し値によらない固定確率
     */
    struct FixedValueTable : public ProbTable<1>
    {
      typedef ProbTable<1> base_t;
      FixedValueTable(const char *home, const char *name)
	: base_t(home, name)
      {
      }
      FixedValueTable(size_t val)
      {
	prob[0] = val;
	min = val;
      }
    };
    
    /**
     * 標準の確率表
     * TODO:
     * - 32 毎でなくて64毎で良さそう
     * - +- 90 の区間を考慮に居れて確率とする
     */
    struct PieceValueTable : public ProbTable<172>
    {
      typedef ProbTable<172> base_t;
      PieceValueTable(const char *home, const char *name)
	: base_t(home, name)
      {
      }
      void interpolate();
      /**
       * -2750以上32ごとのprobを与える。
       * @param 取り返し値
       */
      static int getIndex(int diff)
      {
	if (diff>=2750)
	  return indexMax()-1;
	diff += 2750;
	if (diff < 0)
	  return 0;
	return diff >> 5;
      }
    };
    
  } // namespace category
} // osl

#define DEF_CATEGORY_TABLE(T,C) T C::probTable(OSL_HOME, C::getName())

#endif /* _PROBTABLE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
