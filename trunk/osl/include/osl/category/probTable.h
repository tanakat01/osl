/* probTable.h
 */
#ifndef _PROBTABLE_H
#define _PROBTABLE_H

#include "osl/misc/carray.h"
namespace osl
{
  namespace category
  {
    /**
     * 
     */
    template <int IndexMax>
    class ProbTable
    {
    protected:
      CArray<int,IndexMax> prob;
      int min;
      CArray<char,128> filename;
    public:
      ProbTable();
      virtual ~ProbTable();
      ProbTable(const char *home, const char *name);
      void init(const char *filename);
      int operator[](int i) const 
      {
	assert(initialized()); 
	assert(i < IndexMax);
	return prob[i]; 
      }
      int minProb() const { return min; }
      /** コンストラクタ内部で呼ぶとvirtualにする意味がないので，生成が終わってから呼ぶこと */
      virtual void interpolate();
      bool initialized() const { return filename[0]; }
      static size_t indexMax() { return IndexMax; }
      /** 0 を0 に保存したまま32 刻みにしようかと思ったけど保留 */
      static int roundUp(int val) { return val; /*(val + 31) & (~31);*/ }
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
	assert(initialized());
      }
      FixedValueTable(size_t val)
      {
	prob[0] = val;
	min = val;
	filename[0] = 'f';
	assert(initialized());
      }
    };

    const size_t PieceValueTableLength = 86;
    /**
     * 標準の確率表
     */
    struct PieceValueTable : public ProbTable<PieceValueTableLength>
    {
      typedef ProbTable<PieceValueTableLength> base_t;
      PieceValueTable(const char *home, const char *name);
      void interpolate();
      enum { RANGE = 2750 };
      /**
       * -RANGE以上64ごとのprobを与える。
       * @param 取り返し値
       */
      static int getIndex(int diff)
      {
	if (diff >= RANGE)
	  return indexMax()-1;
	diff += RANGE;
	if (diff < 0)
	  return 0;
	return diff >> 6;
      }
    };
    
    template <class ProbTable>
    struct Interpolator : public ProbTable
    {
      Interpolator(const char *home, const char *name)
	: ProbTable(home, name)
      {
	ProbTable::interpolate();
      }
    };
    
  } // namespace category
} // osl

#define DEF_CATEGORY_TABLE(T,C) T C::probTable(OSL_HOME, C::getName())
#define DEF_CATEGORY_TABLE_IP(T,C) Interpolator<T> C::probTable(OSL_HOME, C::getName())

#endif /* _PROBTABLE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
