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
      enum Flags { 
	ESCAPE = KING, PROMOTE = PTYPE_EMPTY, 
      };      
      QuiescenceFlags() : data(0)
      {
      }
    private:
      bool isGenerated(int type) const
      {
	return data & (1u << type);
      }
      void recordGeneration(int type)
      {
	data |= (1u << type);
      }
    public:
      bool isGenerated(Ptype ptype) const
      {
	return isGenerated(static_cast<int>(ptype));
      }
      void recordGeneration(Ptype ptype)
      {
	recordGeneration(static_cast<int>(ptype));
      }
      bool isGenerated(Flags f) const
      {
	return isGenerated(static_cast<int>(f));
      }
      void recordGeneration(Flags f)
      {
	recordGeneration(static_cast<int>(f));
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
      enum StaticValueType { UNKOWN, UPPER_BOUND, EXACT };

      int upper_bound, lower_bound;
      vector<Move> moves;
      QuiescenceFlags flags;
      Move bestMove;
      int static_value;
      /** upper_bound, lower_bound を探索した深さ */
      char upper_depth, lower_depth;
      char static_value_type;
      /**  oracle を試した数 */
      unsigned short oracle_age_castle, oracle_age_lastmove;
      unsigned short oracle_age_castle_after_pass;
      /**
       * 使えない深さ.
       * CAVEAT: -1 だと王手延長で depth が-1になった時にはまる
       */
      enum { InitialDepth = -128, };
      QuiescenceRecord () : bestMove(Move::PASS()), 
			    upper_depth(InitialDepth), lower_depth(InitialDepth),
			    static_value_type(UNKOWN), 
			    oracle_age_castle(0), oracle_age_lastmove(0),
			    oracle_age_castle_after_pass(0)
      {
      }
      void clear()
      {
	moves.clear();
	flags.clear();
	upper_depth = InitialDepth;
	lower_depth = InitialDepth;
      }
      void setLowerBound(int depth, int bound, Move bestMove)
      {
	if (depth >= lower_depth)
	{
	  lower_depth = depth;
	  lower_bound = bound;
	  this->bestMove = bestMove;
	}
      }
      void setUpperBound(int depth, int bound)
      {
	if (depth >= upper_depth)
	{
	  upper_depth = depth;
	  upper_bound = bound;
	}
      }
    };
    
  } // namespace search
} // namespace osl

#endif /* _QUIESCENCERECORD_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
