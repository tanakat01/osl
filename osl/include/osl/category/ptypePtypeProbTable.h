/* ptypePtypeProbTable.h
 */
#ifndef _PTYPEPTYPEPROBTABLE_H
#define _PTYPEPTYPEPROBTABLE_H

#include "osl/category/probTable.h"
#include "osl/ptype.h"
namespace osl
{
  namespace category
  {
    class PtypePtypeProbTable : public ProbTable<2*16*16*PieceValueTableLength>
    {
      typedef ProbTable<2*16*16*PieceValueTableLength> base_t;
    public:
      PtypePtypeProbTable(const char *h, const char *n);
      static size_t getIndex(Ptype target_ptype,
			     bool target_has_support,
			     Ptype attacker_ptype,
			     int piece_value)
      {
	const size_t support = target_has_support*16*16*PieceValueTableLength;
	const size_t ptypeIndex = static_cast<int>(target_ptype)*16
	  + static_cast<int>(attacker_ptype);
	// 掛算の順番変更? 但し interpolate は複雑になる
	return ptypeIndex*PieceValueTable::indexMax() 
	  + PieceValueTable::getIndex(piece_value) + support;
      }
      void interpolate();
      void show();
    };
    /**
     * 両取り対応確率表
     */
    class PtypePtype2ProbTable : public ProbTable<2*16*2*16*16*PieceValueTableLength>
    {
      typedef ProbTable<2*16*2*16*16*PieceValueTableLength> base_t;
    public:
      PtypePtype2ProbTable(const char *h, const char *n);
      static size_t getIndex(Ptype target_ptype0,
			     Ptype target_ptype1,
			     const CArray<bool,2>& target_has_support,
			     Ptype attacker_ptype,
			     int piece_value)
      {
	// 掛算の順番変更? 但し interpolate は複雑になる
	return ((((target_has_support[0] * 16 + target_ptype0)*2*16
		  + (target_has_support[1] * 16 + target_ptype1))
		 * 16 + attacker_ptype)
		*PieceValueTable::indexMax() 
		+ PieceValueTable::getIndex(piece_value));
      }
      void interpolate();
    };

    /**
     * escape で使う表
     */
    struct PtypeValueTable : public ProbTable<PieceValueTableLength*16*2>
    {
      typedef ProbTable<PieceValueTableLength*16*2> base_t;
      PtypeValueTable(const char *h, const char *n);
      static size_t getIndex(bool hasSupport,
			     Ptype attacker_ptype,
			     int piece_value)
      {
	const size_t support = hasSupport*PieceValueTableLength*16;
	const size_t ptypeIndex = static_cast<int>(attacker_ptype);
	return ptypeIndex*PieceValueTableLength
	  + PieceValueTable::getIndex(piece_value) + support;
      }
      void interpolate();
    };
  } // namespace category
} // namespace osl

#endif /* _PTYPEPTYPEPROBTABLE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
