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
    class PtypePtypeProbTable : public ProbTable<16*16*PieceValueTableLength>
    {
      typedef ProbTable<16*16*PieceValueTableLength> base_t;
    public:
      PtypePtypeProbTable(const char *h, const char *n);
      static size_t getIndex(Ptype targetPtype,
			     Ptype attackerPtype,
			     int pieceValue)
      {
	const size_t ptypeIndex = static_cast<int>(targetPtype)*16
	  + static_cast<int>(attackerPtype);
	return ptypeIndex*PieceValueTable::indexMax() // ≥›ªª§ŒΩÁ»÷ —ππ? √¢§∑ interpolate §œ £ª®§À§ §Î
	  + PieceValueTable::getIndex(pieceValue);
      }
      void interpolate();
    };

    struct PtypeValueTable : public ProbTable<PieceValueTableLength*16>
    {
      typedef ProbTable<PieceValueTableLength*16> base_t;
      PtypeValueTable(const char *h, const char *n);
      static size_t getIndex(Ptype attackerPtype,
			     int pieceValue)
      {
	const size_t ptypeIndex = static_cast<int>(attackerPtype);
	return ptypeIndex*PieceValueTableLength
	  + PieceValueTable::getIndex(pieceValue);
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
