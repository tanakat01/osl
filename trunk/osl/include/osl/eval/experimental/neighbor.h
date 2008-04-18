/* neighbor.h
 */
#ifndef OSL_EVAL_NEIGHBOR_H
#define OSL_EVAL_NEIGHBOR_H

#include "osl/eval/experimental/weights.h"
#include "osl/state/numEffectState.h"
#include "osl/eval/evalTraits.h"
#include "osl/misc/carray.h"
namespace osl
{
  namespace eval
  {
    namespace experimental
    {
#if 0
      struct PiecePropertyConcept
      {
	static int dim;
	static int index(const NumEffectState&, PtypeO, Position);
      };
#endif
      struct Identity
      {
	enum { dim = 1 };
	static int index(const NumEffectState&, PtypeO, Position) { return 0; }
      };
      template <class L, class R>
      struct ConceptPair
      {
	enum { dim = L::dim*R::dim };
	static int index(const NumEffectState& state, PtypeO ptypeo, Position position) 
	{
	  return L::index(state,ptypeo,position)*R::dim() 
	    + R::index(state,ptypeo,position);
	}
      };
      struct PositionX
      {
	enum { dim = 5 };
	static int index(const NumEffectState&, PtypeO, Position position) 
	{
	  assert(position.isOnBoard());
	  return abs(5-position.x());
	}
      };
      struct PositionY
      {
	enum { dim = 9 };
	static int index(const NumEffectState&, PtypeO ptypeo, Position position) 
	{
	  assert(position.isOnBoard());
	  return getOwner(ptypeo) == BLACK ? (position.y()-1) : (9-position.y());
	}
      };
      struct DefenseX
      {
	enum { dim = 7 };
	static int index(const NumEffectState& state, PtypeO ptypeo, Position position) 
	{
	  assert(position.isOnBoard());
	  const Position king = state.getKingPosition(getOwner(ptypeo));
	  return std::min(3, std::max(-3, king.x()-position.x()))*eval::delta(getOwner(ptypeo))+3;
	}
      };
      struct DefenseY
      {
	enum { dim = 7 };
	static int index(const NumEffectState& state, PtypeO ptypeo, Position position) 
	{
	  assert(position.isOnBoard());
	  const Position king = state.getKingPosition(getOwner(ptypeo));
	  return std::min(3, std::max(-3, king.y()-position.y()))*eval::delta(getOwner(ptypeo))+3;
	}
      };

      template <class Atom>
      struct Size1Property : public Atom
      {
	enum { size = 1 };
	static void index(const NumEffectState& state, PtypeO ptypeo, Position position,
		   int *out) 
	{
	  out[0] = Atom::index(state, ptypeo, position);
	}
      };
      template <class L, class R>
      struct PropertiUnion
      {
	enum { size = L::size + R::size, dim = L::dim + R::dim };
	static void index(const NumEffectState& state, PtypeO ptypeo, Position position,
			  int *out) 
	{
	  L::index(state, ptypeo, position, out);
	  R::index(state, ptypeo, position, out+L::size);
	}
      };
      template <class E0, class E1>
      struct U2 : public PropertiUnion<Size1Property<E0>, Size1Property<E1> >
      {
      };
      template <class E0, class E1, class E2>
      struct U3 : public PropertiUnion<U2<E0,E1>, Size1Property<E2> >
      {
      };
      template <class E0, class E1, class E2, class E3>
      struct U4 : public PropertiUnion<U3<E0,E1,E2>, Size1Property<E3> >
      {
      };
      template <class E0, class E1, class E2, class E3, class E4>
      struct U5 : public PropertiUnion<U4<E0,E1,E2,E3>, Size1Property<E4> >
      {
      };

      template <class PieceProperty>
      struct NeighborCommon
      {
	enum {
	  // self * all
	  PAIR_DIM = (PTYPE_MAX+1-PTYPE_PIECE_MIN)*(PTYPE_MAX+1-PTYPE_MIN)*2,
	  DIM = PAIR_DIM*PieceProperty::dim,
	}; 
      };

      template <class PieceProperty, Direction dir1, Direction dir2=dir1>
      class Neighbor : public NeighborCommon<PieceProperty>
      {
      public:
	enum { DIM = NeighborCommon<PieceProperty>::DIM };
	typedef CArray<int, PieceProperty::size> index_t;
	typedef PieceProperty property_t;

	static int eval(const NumEffectState&, const Weights& values);
	template <Player P>
	static int evalWithUpdate(const NumEffectState& state, Move moved, int last_value, const Weights& values);
	static int evalWithUpdate(const NumEffectState& state, Move moved, int last_value, const Weights& values)
	{
	  if (moved.player() == BLACK)
	    return evalWithUpdate<BLACK>(state, moved, last_value, values);
	  else
	    return evalWithUpdate<WHITE>(state, moved, last_value, values);
	}
	static int pieceValue(const NumEffectState& state, Piece p, const Weights& values);

	template <Player Owner, Direction D>
	static index_t index(Piece p, const NumEffectState& state);
	static index_t index(Piece, Direction, const NumEffectState& state);
	static index_t index(const NumEffectState& state, PtypeO me, Position me_pos, PtypeO pair);
	
	static int weight(Player owner, index_t index, const Weights& values)
	{
	  int sum = 0;
	  for (size_t i=0; i<index.size(); ++i)
	    sum += values.value(index[i]);
	  return osl::eval::delta(owner) * sum;
	}

	template <Player P, Direction D>
	static int update(const NumEffectState& state, Move moved, const Weights& values);
      };

      typedef NeighborCommon<U5<Identity,PositionX,PositionY,DefenseX,DefenseY> > NeighborAll;
      typedef Neighbor<U5<Identity,PositionX,PositionY,DefenseX,DefenseY>, U> NeighborU;
      typedef Neighbor<U5<Identity,PositionX,PositionY,DefenseX,DefenseY>, UL,UR> NeighborUL;
      typedef Neighbor<U5<Identity,PositionX,PositionY,DefenseX,DefenseY>, L,R> NeighborL;
      typedef Neighbor<U5<Identity,PositionX,PositionY,DefenseX,DefenseY>, DL,DR> NeighborDL;
      typedef Neighbor<U5<Identity,PositionX,PositionY,DefenseX,DefenseY>, D> NeighborD;
      typedef Neighbor<U5<Identity,PositionX,PositionY,DefenseX,DefenseY>, UUL,UUR> NeighborUUL;
    }
  }
}

#endif /* OSL_EVAL_NEIGHBOR_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
