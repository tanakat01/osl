/* numEffectState.tcc
 */
#ifndef OSL_NUM_EFFECT_STATE_TCC
#define OSL_NUM_EFFECT_STATE_TCC

#include "osl/state/numEffectState.h"
#include "osl/effect/numSimpleEffect.tcc"
namespace osl
{
  namespace num_effect_state_detail
  {
    template <bool checkDone> struct CheckDoneIf;
    template <> struct CheckDoneIf<true>
    {
      template <class Action>
      static bool done(Action& a) { return a.done(); }
    };
    template <> struct CheckDoneIf<false>
    {
      template <class Action>
      static bool done(Action&) { return false; }
    };
    /**
     * あらかじめ登録したPositionと一致する場合はemptyと見なす functor
     */
    class PositionIsEmpty{
      Position position;
    public:
      explicit PositionIsEmpty(Position position) : position(position) {}
      bool operator()(Position pos) const{ return position==pos; }  
    };
  
  } 
}

 
template <osl::Player P, class Action,bool checkDone, class PositionCheck>
inline
void osl::NumEffectState::
forEachEffectWithCheck(Position pos,Action & action,PositionCheck const& positionCheck) const 
{
  for (int i=0;i<U;i++) {
    Direction dir=static_cast<Direction>(i);
    Position pos1=pos-Board_Table.template getOffset<P>(dir);
    Piece p=this->getPieceAt(pos1);
    PtypeO ptypeo=p.ptypeO();
    if (Ptype_Table.getShortMoveMask(P,ptypeo,dir)!=0) {
      action.template doAction<P>(p,pos);
      if (num_effect_state_detail::CheckDoneIf<checkDone>::done(action)) return;
    }
  }
  for (int i=U+1;i<=SHORT_DIRECTION_MAX;i++) {
    Direction dir=static_cast<Direction>(i);
    Position pos1=pos-Board_Table.template getOffset<P>(dir);
    Piece p=this->getPieceAt(pos1);
    PtypeO ptypeo=p.ptypeO();
    if (Ptype_Table.getShortMoveMask(P,ptypeo,dir)!=0) {
      action.template doAction<P>(p,pos);
      if (num_effect_state_detail::CheckDoneIf<checkDone>::done(action)) return;
    }
  }
  // U
  {
    Position pos1=pos-DirectionPlayerTraits<U,P>::offset();
    Piece p=this->getPieceAt(pos1);
    if (p.isEmpty() || positionCheck(pos1)) {
      pos1-=DirectionPlayerTraits<U,P>::offset();
      while((p=this->getPieceAt(pos1), p.isEmpty()) || positionCheck(pos1)) {
	pos1-=DirectionPlayerTraits<U,P>::offset();
      }
      PtypeO ptypeo=p.ptypeO();
      int moveMask=Ptype_Table.getMoveMask(getPtype(ptypeo))&
	DirectionTraits<LONG_U>::mask;
      int playerMask= (~(static_cast<signed int>(ptypeo)>>31)) ^
	PlayerTraits<P>::mask;
      if ((moveMask&playerMask)!=0) {
	action.template doAction<P>(p,pos);
	if (num_effect_state_detail::CheckDoneIf<checkDone>::done(action)) return;
      }
    }
    else{
      PtypeO ptypeo=p.ptypeO();
      int moveMask=Ptype_Table.getMoveMask(getPtype(ptypeo))&
	(DirectionTraits<U>::mask|DirectionTraits<LONG_U>::mask);
      int playerMask= (~(static_cast<signed int>(ptypeo)>>31)) ^
	PlayerTraits<P>::mask;
      if ((moveMask&playerMask)!=0) {
	action.template doAction<P>(p,pos);
	if (num_effect_state_detail::CheckDoneIf<checkDone>::done(action)) return;
      }
    }
  }
  for (int num=36;num<=39;num++) {
    Piece p=getPieceOf(num);
    if (p.isOnBoardByOwner<P>()) {
      Position pos1=p.position();
      EffectContent effect=Ptype_Table.getEffectNotLongU(p.ptypeO(),pos1,pos);
      if (effect.hasEffect()) {
	Offset offset=effect.offset();
	Position pos2=pos1+offset;
	do{
	  if (! this->getPieceAt(pos2).isEmpty() && !positionCheck(pos2)) goto retry;
	  pos2+=offset;
	} while(pos2!=pos);
	action.template doAction<P>(p,pos);
	if (num_effect_state_detail::CheckDoneIf<checkDone>::done(action)) return;
      }
    retry:;
    }
  }
}

template <osl::Player P>
bool osl::NumEffectState::
hasEffectByWithRemove(Position target,Position removed) const
{
  Piece ret=Piece::EMPTY();
  typedef effect_action::GetPiece action_t;
  action_t getPieceAction(ret);
  forEachEffectWithCheck<P,action_t,true,num_effect_state_detail::PositionIsEmpty>
    (target,getPieceAction,num_effect_state_detail::PositionIsEmpty(removed));
  return ret!=Piece::EMPTY();
}

#endif /* OSL_NUM_EFFECT_STATE_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
