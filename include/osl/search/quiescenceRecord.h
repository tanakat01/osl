/* quiescenceRecord.h
 */
#ifndef _QUIESCENCERECORD_H
#define _QUIESCENCERECORD_H

#include "osl/ptype.h"
#include "osl/move.h"
#include "osl/container/moveVector.h"
#include "osl/stl/vector.h"
#include <iosfwd>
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
    class QuiescenceRecord
    {
    public:
      enum StaticValueType { UNKOWN, UPPER_BOUND, EXACT };
      static const char *toString(StaticValueType);
    private:
      int upper_bound, lower_bound;
      vector<Move> move_cache;
      QuiescenceFlags flags;
      Move best_move;
      int static_value;
      /** upper_bound, lower_bound を探索した深さ */
      char upper_depth, lower_depth;
      char static_value_type;
    public:
      /**  oracle を試した数 */
      unsigned short oracle_age_castle, oracle_age_lastmove;
      unsigned short oracle_age_castle_after_pass;

      /**
       * 使えない深さ.
       * CAVEAT: -1 だと王手延長で depth が-1になった時にはまる
       */
      enum { InitialDepth = -128, };
      QuiescenceRecord () : best_move(Move::INVALID()), 
			    upper_depth(InitialDepth), lower_depth(InitialDepth),
			    static_value_type(UNKOWN), 
			    oracle_age_castle(0), oracle_age_lastmove(0),
			    oracle_age_castle_after_pass(0)
      {
      }
      void clear()
      {
	move_cache.clear();
	flags.clear();
	upper_depth = InitialDepth;
	lower_depth = InitialDepth;
      }
      void setStaticValue(StaticValueType type, int value)
      {
	static_value_type = type;
	static_value = value;
      }
      void setLowerBound(int depth, int bound, Move best_move)
      {
	if (depth >= lower_depth)
	{
	  lower_depth = depth;
	  lower_bound = bound;
	  this->best_move = best_move;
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
      template <class MOVE_TYPE>
      void addMoves(MOVE_TYPE type, const MoveVector& new_moves)
      {
	assert(! flags.isGenerated(type));
	flags.recordGeneration(type);
	move_cache.reserve(move_cache.size()+new_moves.size());
	move_cache.insert(move_cache.end(), 
			  new_moves.begin(), new_moves.end());
      }

      StaticValueType staticValueType() const { 
	return static_cast<StaticValueType>(static_value_type); 
      }
      bool hasStaticValue() const { return staticValueType() != UNKOWN; }
      int staticValue() const { assert(hasStaticValue()); return static_value; }
      int upperDepth() const { return upper_depth; }
      int lowerDepth() const { return lower_depth; }
      int upperBound() const { return upper_bound; }
      int lowerBound() const { return lower_bound; }
      const Move bestMove() const { return best_move; }
      const vector<Move>& moves() const { return move_cache; }
      QuiescenceFlags cacheFlags() const { return flags; }

      void dump(std::ostream&) const;
    };
    
  } // namespace search
} // namespace osl

#endif /* _QUIESCENCERECORD_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
