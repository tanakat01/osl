/* quiescenceRecord.h
 */
#ifndef _QUIESCENCERECORD_H
#define _QUIESCENCERECORD_H

#include "osl/ptype.h"
#include "osl/move.h"
#include "osl/stl/vector.h"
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
      void clear() 
      {
	data = 0;
      }
    };
      
    /**
     * QuiescenceSearch で表に保存するデータ
     */
    struct QuiescenceRecord
    {
      vector<Move> captures;
      QuiescenceFlags flags;
      int upperDepth, lowerDepth;
      int upperBound, lowerBound;
      QuiescenceRecord () : upperDepth(-1), lowerDepth(-1)
      {
	captures.reserve(8);
      }
      void clear()
      {
	captures.clear();
	flags.clear();
	upperDepth = -1;
	lowerDepth = -1;
      }
    };
    
  } // namespace search
} // namespace osl

#endif /* _QUIESCENCERECORD_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
