/* quiescenceRecord.h
 */
#ifndef _QUIESCENCERECORD_H
#define _QUIESCENCERECORD_H

#include "osl/moveVector.h"
namespace osl
{
  namespace search
  {
    struct QuiescenceFlags
    {
      unsigned int data;
      QuiescenceFlags() : data(0)
      {
      }
      bool isGenerated(Ptype ptype) const
      {
	return data & (1u << ptype);
      }
      void recordGeneration(Ptype ptype)
      {
	data |= (1u << ptype);
      }
    };
      
    /**
     * QuiescenceSearch で表に保存するデータ
     */
    struct QuiescenceRecord
    {
      QuiescenceFlags flags;
      MoveVector captures;
      int upperDepth, lowerDepth;
      int upperBound, lowerBound;
    };
    
  } // namespace search
} // namespace osl

#endif /* _QUIESCENCERECORD_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
