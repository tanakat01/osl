/* safeFilter.h
 */
#ifndef _MOVE_ACTION_SAFE_FILTER_H
#define _MOVE_ACTION_SAFE_FILTER_H
#include "osl/position.h"
#include "osl/player.h"
#include "osl/ptype.h"
#include "osl/move_action/concept.h"

namespace osl
{
  namespace move_action
  {
    template <Player P>
    struct SafeMove
    {
      template <class State>
      static bool isSafeMove(const State& state, 
			     Ptype ptype,Position from,Position to)
      {
	assert(! isOffBoard(from));
	assert(getOwner(state.getPieceOnBoard(from)) == P);
	if (ptype==KING)
	  return ! state.template hasEffectBy<PlayerTraits<P>::opponent>(to);

	Position kingPosition=state.template getKingPosition<P>();
	Offset offset=directionTable.getShortOffsetNotKnight(positionDiff(kingPosition,from));
	if(offset==OFFSET_ZERO ||
	   offset==directionTable.getShortOffsetNotKnight(positionDiff(kingPosition,to)))
	  return true;
	Position pos=kingPosition-offset;
	/**
	 * 次のループは必ず終了するはず
	 */
	for(;isEmpty(state.getPieceAt(pos));pos-=offset){
	  assert(isOnBoard(pos));
	}
	if(pos!=from) return true;
	Piece p;
	for(pos-=offset;isEmpty(p=state.getPieceAt(pos));pos-=offset){
	  assert(isOnBoard(pos));
	}
	/**
	 * そのptypeoがそのoffsetを動きとして持つか
	 * 注: 持つ => safe でない => false を返す
	 */
	if (isEdge(p) || (getOwner(p) == P))
	  return true;
	return ! hasEffect(ptypeTable.getEffect(getPtypeO(p),pos,kingPosition));
      }
    };
    
    /**
     * 自玉に王手がかかっていない状況から
     * 着手して自殺手になる手を除く
     */
    template<Player P,class State,class OrigAction>
    struct SafeFilter
    {
      BOOST_CLASS_REQUIRE(OrigAction,osl::move_action,Concept);
      const State& state;
      OrigAction & action;
    public:
      SafeFilter(const State& s, OrigAction & action) 
	: state(s), action(action) {
	assert(!state.template 
	       hasEffectBy<PlayerTraits<P>::opponent>(state.template
						      getKingPosition<P>()));
      }
      bool isSafeMove(Ptype ptype,Position from,Position to)
      {
	return SafeMove<P>::isSafeMove(state, ptype, from, to);
      }
      void simpleMove(Position from,Position to,Ptype ptype, bool isPromote,Player p){
	assert(p == P);
	if(isSafeMove(ptype,from,to))
	  action.simpleMove(from,to,ptype,isPromote,P);
      
      }
      void unknownMove(Position from,Position to,Piece p1,Ptype ptype,bool isPromote,Player p){
	assert(p == P);
	if(isSafeMove(ptype,from,to))
	  action.unknownMove(from,to,p1,ptype,isPromote,P);
      }
      /**
       * dropMoveが自殺手になることはない
       */
      void dropMove(Position to,Ptype ptype,Player p){
	assert(p == P);
	action.dropMove(to,ptype,P);
      }
    };
  } // namespace move_action
} // namespace osl

#endif /* _MOVE_ACTION_SAFE_FILTER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
