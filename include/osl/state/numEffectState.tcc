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

class osl::apply_move::DoUndoMoveLockSimple<osl::state::NumEffectState>
  : public apply_move::DoUndoMoveLockCleanUp
{
  typedef NumEffectState state_t;
  state_t& state;
  Position from, to;
  Piece oldPiece;
  PtypeO oldPtypeO, newPtypeO;
  int num;
  bool pawnPromotion;
  CArray<PieceMask,2> pin_backup; 
  CArray<bool,2> valid_pin_backup;
  PieceMask promoted_backup;
  CArray<PieceMask,2> effected_mask_backup; 
  CArray<PieceMask,2> effected_changed_mask_backup; 
  MobilityTable mobility_backup;
public:
  DoUndoMoveLockSimple(state_t& s, 
		       Position f, Position t, int promoteMask)
    : state(s), from(f), to(t)
  {
    if(state.getTurn()==BLACK){
      apply_move::ApplyDoUndoSimpleMove<BLACK,NumEffectState>::
	prologue(s, from, to, promoteMask, oldPiece, num, oldPtypeO, newPtypeO, 
		       pin_backup, valid_pin_backup, promoted_backup,effected_mask_backup, effected_changed_mask_backup,mobility_backup);
    }
    else{
      apply_move::ApplyDoUndoSimpleMove<WHITE,NumEffectState>::
	prologue(s, from, to, promoteMask, oldPiece, num, oldPtypeO, newPtypeO, 
		       pin_backup, valid_pin_backup, promoted_backup, effected_mask_backup, effected_changed_mask_backup,mobility_backup);
    }
    pawnPromotion = (promoteMask!=0) && (num < PtypeTraits<PAWN>::indexLimit);
    if (pawnPromotion)
      s.clearPawn(s.getTurn(),from);
  }
  ~DoUndoMoveLockSimple()
  {
    if (pawnPromotion)
      state.setPawn(state.getTurn(),from);
    if(state.getTurn()==BLACK){
      apply_move::ApplyDoUndoSimpleMove<BLACK,NumEffectState>::
	epilogue(state, from, to, oldPiece, num, oldPtypeO, newPtypeO, 
		 pin_backup, valid_pin_backup, promoted_backup, effected_mask_backup, effected_changed_mask_backup,mobility_backup);
    }
    else{
      apply_move::ApplyDoUndoSimpleMove<WHITE,NumEffectState>::
	epilogue(state, from, to, oldPiece, num, oldPtypeO, newPtypeO, 
		 pin_backup, valid_pin_backup, promoted_backup, effected_mask_backup, effected_changed_mask_backup,mobility_backup);
    }
  }

};

class osl::apply_move::DoUndoMoveLockDrop<osl::state::NumEffectState>
  : public apply_move::DoUndoMoveLockCleanUp
{
  typedef NumEffectState state_t;
  state_t& state;
  Position to;
  Ptype ptype;
  Piece oldPiece;
  PtypeO ptypeO;
  int num, numIndex;
  mask_t numMask;
  bool pawnDrop;
  CArray<PieceMask,2> pin_backup; 
  CArray<bool,2> valid_pin_backup;
  CArray<PieceMask,2> effected_mask_backup; 
  CArray<PieceMask,2> effected_changed_mask_backup; 
  MobilityTable mobility_backup;
public:
  DoUndoMoveLockDrop(state_t& s, Position t, Ptype pt)
    : state(s), to(t), ptype(pt)
  {
    if(state.getTurn()==BLACK){
      apply_move::ApplyDoUndoDropMove<BLACK,NumEffectState>::
	prologue(s, to, ptype, oldPiece, num, ptypeO, numIndex, numMask, 
		       pin_backup, valid_pin_backup, effected_mask_backup, effected_changed_mask_backup,mobility_backup);
    }
    else{
      apply_move::ApplyDoUndoDropMove<WHITE,NumEffectState>::
	prologue(s, to, ptype, oldPiece, num, ptypeO, numIndex, numMask, 
		       pin_backup, valid_pin_backup, effected_mask_backup, effected_changed_mask_backup,mobility_backup);
    }
    pawnDrop = (ptype==PAWN);
    if (pawnDrop)
      s.setPawn(s.getTurn(),to);
  }
  ~DoUndoMoveLockDrop()
  {
    if (pawnDrop)
      state.clearPawn(state.getTurn(),to);
    if(state.getTurn()==BLACK){
      apply_move::ApplyDoUndoDropMove<BLACK,NumEffectState>::
	epilogue(state, to, ptype, oldPiece, num, ptypeO, numIndex, numMask, pin_backup, valid_pin_backup, effected_mask_backup, effected_changed_mask_backup,mobility_backup);
    }
    else{
      apply_move::ApplyDoUndoDropMove<WHITE,NumEffectState>::
	epilogue(state, to, ptype, oldPiece, num, ptypeO, numIndex, numMask, pin_backup, valid_pin_backup, effected_mask_backup, effected_changed_mask_backup,mobility_backup);
    }
  }
};

class osl::apply_move::DoUndoMoveLockCapture<osl::state::NumEffectState>
  : public apply_move::DoUndoMoveLockCleanUp
{
  typedef NumEffectState state_t;
  state_t& state;
  Position from, to;
  Piece target;
  Piece oldPiece;
  PtypeO oldPtypeO, capturePtypeO, newPtypeO;
  int num0, num1;
  int num1Index;
  mask_t num1Mask;
  Ptype capturePtype;
  bool pawnPromotion, pawnCapture;
  CArray<PieceMask,2> pin_backup; 
  CArray<bool,2> valid_pin_backup;
  PieceMask promoted_backup;
  CArray<PieceMask,2> effected_mask_backup; 
  CArray<PieceMask,2> effected_changed_mask_backup; 
  MobilityTable mobility_backup;
public:
  DoUndoMoveLockCapture(state_t& s, Position f, Position t, Piece tg,
			int promoteMask)
    : state(s), from(f), to(t), target(tg)
  {
    if(state.getTurn()==BLACK){
      apply_move::ApplyDoUndoCaptureMove<BLACK,NumEffectState>::
	prologue(s, from, to, target, promoteMask, oldPiece, oldPtypeO, 
		 capturePtypeO, newPtypeO, num0, num1, num1Index,num1Mask, 
		       pin_backup, valid_pin_backup, promoted_backup, effected_mask_backup, effected_changed_mask_backup,mobility_backup);
    }
    else{
      apply_move::ApplyDoUndoCaptureMove<WHITE,NumEffectState>::
	prologue(s, from, to, target, promoteMask, oldPiece, oldPtypeO, 
		 capturePtypeO, newPtypeO, num0, num1, num1Index,num1Mask, 
		       pin_backup, valid_pin_backup, promoted_backup, effected_mask_backup, effected_changed_mask_backup,mobility_backup);
    }
    capturePtype=target.ptype();
    pawnCapture = (capturePtype==PAWN);
    if (pawnCapture)
      s.clearPawn(alt(s.getTurn()),to);
    pawnPromotion = (promoteMask!=0) && (num0<PtypeTraits<PAWN>::indexLimit);
    if (pawnPromotion)
      s.clearPawn(s.getTurn(),from);
  }
  ~DoUndoMoveLockCapture()
  {
    if (pawnPromotion)
      state.setPawn(state.getTurn(),from);
    if (pawnCapture)
      state.setPawn(alt(state.getTurn()),to);
    if(state.getTurn()==BLACK){
      apply_move::ApplyDoUndoCaptureMove<BLACK,NumEffectState>::
	epilogue(state, from, to, target, oldPiece, 
		 oldPtypeO, capturePtypeO, newPtypeO, 
		 num0, num1, num1Index,num1Mask, 
		 pin_backup, valid_pin_backup, promoted_backup, effected_mask_backup, effected_changed_mask_backup,mobility_backup);
    }
    else{
      apply_move::ApplyDoUndoCaptureMove<WHITE,NumEffectState>::
	epilogue(state, from, to, target, oldPiece, 
		 oldPtypeO, capturePtypeO, newPtypeO, 
		 num0, num1, num1Index,num1Mask, 
		 pin_backup, valid_pin_backup, promoted_backup, effected_mask_backup, effected_changed_mask_backup,mobility_backup);
    }
  }
};

// 

#endif /* OSL_NUM_EFFECT_STATE_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
