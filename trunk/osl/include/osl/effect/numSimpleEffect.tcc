#ifndef _NUM_SIMPLE_EFFECT_TCC
#define _NUM_SIMPLE_EFFECT_TCC

#include "osl/effect/numSimpleEffect.h"
#include "osl/effect_util/pin.h"
#include "osl/effect_action/checkMultiple.h"
#include "osl/effect_action/getPiece.h"
#include "osl/checkmate/king8Info.h"
#include "osl/apply_move/doUndoMoveLock.h"
#include "osl/pieceTable.h"
#include "osl/record/csa.h"
#include <iostream>

/**
 * posに駒を設置/削除して長い利きをブロック/延長する際の利きデータの更新.
 * xorなのでposに元々駒があって，取り除く時にも呼び出せる．
 * @param state - 局面の状態 posに駒を置く前でも後でもよい
 * @param pos - 変化する位置
 */
template<class State>
template<osl::effect::NumBitmapEffect::Op OP,bool UC>
void
#ifdef __GNUC__
__attribute__ ((used))
#endif
osl::effect::
NumSimpleEffectTable<State>::doBlockAt(const State& state,Position pos)
{
  if(UC){
    setChangedPieces(effects[pos.index()]);
  }
  mask_t mask1 =((effects[pos.index()].getMask(1))
		 & NumBitmapEffect::longEffectMask());
  while (mask1.any()){
    int num=mask1.takeOneBit()+NumBitmapEffect::longToNumOffset;
    assert(32<=num && num<=39);
    Piece p1=state.getPieceOf(num);
    //	Player pl1=p1.owner();
    assert(p1.ptype()!=PPAWN);
    Position pos1=p1.position();
    Offset offset0=Board_Table.getShortOffset(Offset32(pos,pos1));
    assert(! offset0.zero());
    NumBitmapEffect effect=NumBitmapEffect::makeLongEffect(p1.owner(),num);
    int pos2Index;
    int offset81;
    Position pos2=pos+offset0;
    if(UC){
      int posIndex=BoardMask::index(pos);
      pos2Index=BoardMask::index(pos2);
      changed_effects[p1.owner()].set(pos2Index);
      offset81=pos2Index-posIndex;
    }
    effects[pos2.index()].template opEqual<OP>(effect);
    for(;;){
      if (! state.getPieceAt(pos2).isEmpty()) break;
      pos2+=offset0;
      if(UC){
	pos2Index+=offset81;
	changed_effects[p1.owner()].set(pos2Index);
      }
      effects[pos2.index()].template opEqual<OP>(effect);
    }
  }
}
template<class State>
template<osl::effect::NumBitmapEffect::Op OP,bool UC>
void  osl::effect::
NumSimpleEffectTable<State>::doEffect(const State& state,PtypeO ptypeo,Position pos,int num)
{
  switch(ptypeo){
  case NEW_PTYPEO(WHITE,PAWN): doEffectBy<WHITE,PAWN,OP,UC>(state,pos,num); break;
  case NEW_PTYPEO(WHITE,LANCE): doEffectBy<WHITE,LANCE,OP,UC>(state,pos,num); break;
  case NEW_PTYPEO(WHITE,KNIGHT): doEffectBy<WHITE,KNIGHT,OP,UC>(state,pos,num); break;
  case NEW_PTYPEO(WHITE,SILVER): doEffectBy<WHITE,SILVER,OP,UC>(state,pos,num); break;
  case NEW_PTYPEO(WHITE,PPAWN):
  case NEW_PTYPEO(WHITE,PLANCE):
  case NEW_PTYPEO(WHITE,PKNIGHT):
  case NEW_PTYPEO(WHITE,PSILVER):
  case NEW_PTYPEO(WHITE,GOLD): doEffectBy<WHITE,GOLD,OP,UC>(state,pos,num); break;
  case NEW_PTYPEO(WHITE,BISHOP): doEffectBy<WHITE,BISHOP,OP,UC>(state,pos,num); break;
  case NEW_PTYPEO(WHITE,PBISHOP): doEffectBy<WHITE,PBISHOP,OP,UC>(state,pos,num); break;
  case NEW_PTYPEO(WHITE,ROOK): doEffectBy<WHITE,ROOK,OP,UC>(state,pos,num); break;
  case NEW_PTYPEO(WHITE,PROOK): doEffectBy<WHITE,PROOK,OP,UC>(state,pos,num); break;
  case NEW_PTYPEO(WHITE,KING): doEffectBy<WHITE,KING,OP,UC>(state,pos,num); break;
  case NEW_PTYPEO(BLACK,PAWN): doEffectBy<BLACK,PAWN,OP,UC>(state,pos,num); break;
  case NEW_PTYPEO(BLACK,LANCE): doEffectBy<BLACK,LANCE,OP,UC>(state,pos,num); break;
  case NEW_PTYPEO(BLACK,KNIGHT): doEffectBy<BLACK,KNIGHT,OP,UC>(state,pos,num); break;
  case NEW_PTYPEO(BLACK,SILVER): doEffectBy<BLACK,SILVER,OP,UC>(state,pos,num); break;
  case NEW_PTYPEO(BLACK,PPAWN):
  case NEW_PTYPEO(BLACK,PLANCE):
  case NEW_PTYPEO(BLACK,PKNIGHT):
  case NEW_PTYPEO(BLACK,PSILVER):
  case NEW_PTYPEO(BLACK,GOLD): doEffectBy<BLACK,GOLD,OP,UC>(state,pos,num); break;
  case NEW_PTYPEO(BLACK,BISHOP): doEffectBy<BLACK,BISHOP,OP,UC>(state,pos,num); break;
  case NEW_PTYPEO(BLACK,PBISHOP): doEffectBy<BLACK,PBISHOP,OP,UC>(state,pos,num); break;
  case NEW_PTYPEO(BLACK,ROOK): doEffectBy<BLACK,ROOK,OP,UC>(state,pos,num); break;
  case NEW_PTYPEO(BLACK,PROOK): doEffectBy<BLACK,PROOK,OP,UC>(state,pos,num); break;
  case NEW_PTYPEO(BLACK,KING): doEffectBy<BLACK,KING,OP,UC>(state,pos,num); break;
  default: assert(0);
  }
  return;
}

template<class State>
template<osl::Player P, osl::Ptype T, osl::effect::NumBitmapEffect::Op OP,bool UC>
void  osl::effect::
NumSimpleEffectTable<State>::doEffectBy(const State& state,Position pos,int num)
{
  if(UC){
    if(T==LANCE || T==BISHOP || T==PBISHOP || T==ROOK || T==PROOK)
      setChangedPieces(NumBitmapEffect::makeLongEffect<P>(num));
    else
      setChangedPieces(NumBitmapEffect::makeEffect<P>(num));
  }
  doEffectShort<P,T,UL,OP,UC>(pos,num);
  doEffectShort<P,T,U,OP,UC>(pos,num);
  doEffectShort<P,T,UR,OP,UC>(pos,num);
  doEffectShort<P,T,L,OP,UC>(pos,num);
  doEffectShort<P,T,R,OP,UC>(pos,num);
  doEffectShort<P,T,DL,OP,UC>(pos,num);
  doEffectShort<P,T,D,OP,UC>(pos,num);
  doEffectShort<P,T,DR,OP,UC>(pos,num);
  doEffectShort<P,T,UUL,OP,UC>(pos,num);
  doEffectShort<P,T,UUR,OP,UC>(pos,num);
  doEffectLong<P,T,LONG_UL,OP,UC>(state,pos,num);
  doEffectLong<P,T,LONG_U,OP,UC>(state,pos,num);
  doEffectLong<P,T,LONG_UR,OP,UC>(state,pos,num);
  doEffectLong<P,T,LONG_L,OP,UC>(state,pos,num);
  doEffectLong<P,T,LONG_R,OP,UC>(state,pos,num);
  doEffectLong<P,T,LONG_DL,OP,UC>(state,pos,num);
  doEffectLong<P,T,LONG_D,OP,UC>(state,pos,num);
  doEffectLong<P,T,LONG_DR,OP,UC>(state,pos,num);
}

template<class State>
void osl::effect::
NumSimpleEffectTable<State>::init(const State& state)
{
  std::fill(effects.begin(), effects.end(),NumBitmapEffect());
  for(int num=0;num<40;num++){
    if (state.isOnBoard(num)){
      Piece p=state.getPieceOf(num);
      doEffect<NumBitmapEffect::Add,false>(state,p);
    }
  }
}
template<class State>
bool osl::effect::operator==(const NumSimpleEffectTable<State>& et1,const NumSimpleEffectTable<State>& et2)
{
  for(int y=1;y<=9;y++)
    for(int x=9;x>0;x--){
      Position pos(x,y);
      if (!(et1.getEffect(pos)==et2.getEffect(pos))) return false;
    }
  return true;
}

template<class State>
std::ostream& osl::effect::operator<<(std::ostream& os,const NumSimpleEffectTable<State> & effectTable)
{
  os << "EffectPass" << std::endl;
  for(int y=1;y<=9;y++){
    for(int x=9;x>0;x--){
      Position pos(x,y);
      os << static_cast<unsigned int>(effectTable.getEffectPass(pos)) << " ";
    }
    os << std::endl;
  }
  os << "Effect" << std::endl;
  for(int y=1;y<=9;y++){
    for(int x=9;x>0;x--){
      Position pos(x,y);
      os << effectTable.getEffect(pos) << " ";
    }
    os << std::endl;
  }
  return os;
}

template<class State>
bool osl::effect::operator==(const NumSimpleEffect<State>& st1,
			     const NumSimpleEffect<State>& st2)
{
  assert(st1.isConsistent(false));
  assert(st2.isConsistent(false));
  if (!(st1.effects == st2.effects)) 
    return false;
  if (!(st1.onBoardMask == st2.onBoardMask)) 
    return false;
  return (static_cast<const State&>(st1)
	  == static_cast<const State&>(st2));
}

template<class State>
osl::effect::
NumSimpleEffect<State>::NumSimpleEffect(const SimpleState& st) 
  : State(st),effects(st)
{
  onBoardMask[0].resetAll();
  onBoardMask[1].resetAll();
  promoted.resetAll();
  for(int num=0;num<40;num++){
    Piece p=State::getPieceOf(num);
    if (p.isOnBoard()){
      getOnBoardMask(p.owner()).set(num);
      if (p.isPromoted())
	promoted.set(num);
    }
  }
  valid_pin[BLACK] = valid_pin[WHITE] = false;
  valid_king8info[BLACK] = valid_king8info[WHITE] = false;
}

template<class State>
osl::effect::
NumSimpleEffect<State>::~NumSimpleEffect() 
{
}

template<class State>
void osl::effect::
NumSimpleEffect<State>::makePin(Player king) const
{
  pin_cache[king] = effect_util::Pin::make(*this, king);
  valid_pin[king] = true;
}

template<class State>
const osl::checkmate::King8Info osl::effect::
NumSimpleEffect<State>::king8Info(Player king) const
{
  if (! valid_king8info[king]) {
    king8info_cache[king] = King8Info::make(alt(king), *this).value;
    valid_king8info[king] = true;
  }
  return King8Info(king8info_cache[king]);
}

template<class State>
void osl::effect::NumSimpleEffect<State>::
doSimpleMove(Position from, Position to, int promoteMask)
{
  Piece oldPiece;
  int num;
  PtypeO oldPtypeO, newPtypeO;
  CArray<PieceMask,2> pin_backup;
  CArray<bool,2> valid_pin_backup;
  PieceMask promoted_backup;
  if (State::getTurn()==BLACK){
    apply_move::ApplyDoUndoSimpleMove<BLACK,NumSimpleEffect<State> >
      ::prologue(*this, from, to, promoteMask, 
		 oldPiece, num, oldPtypeO, newPtypeO, 
		 pin_backup, valid_pin_backup, promoted_backup);
  }
  else{
    apply_move::ApplyDoUndoSimpleMove<WHITE,NumSimpleEffect<State> >
      ::prologue(*this, from, to, promoteMask, 
		 oldPiece, num, oldPtypeO, newPtypeO, 
		 pin_backup, valid_pin_backup, promoted_backup);
  }
  if (promoteMask!=0 && num < PtypeTraits<PAWN>::indexLimit)
    clearPawn(State::getTurn(),from);
}
template<class State>
void osl::effect::NumSimpleEffect<State>::
doCaptureMove(Position from, Position to, Piece target, int promoteMask)
{
  Piece oldPiece;
  PtypeO oldPtypeO, capturePtypeO, newPtypeO;
  int num0, num1, num1Index;
  mask_t num1Mask;
  CArray<PieceMask,2> pin_backup;
  CArray<bool,2> valid_pin_backup;
  PieceMask promoted_backup;
  if(State::getTurn()==BLACK){
    apply_move::ApplyDoUndoCaptureMove<BLACK,NumSimpleEffect<State> >
      ::prologue(*this, from, to, target, promoteMask, oldPiece, oldPtypeO, 
		 capturePtypeO, newPtypeO, num0, num1, num1Index,num1Mask, 
		 pin_backup, valid_pin_backup, promoted_backup);
  }
  else{
    apply_move::ApplyDoUndoCaptureMove<WHITE,NumSimpleEffect<State> >
      ::prologue(*this, from, to, target, promoteMask, oldPiece, oldPtypeO, 
		 capturePtypeO, newPtypeO, num0, num1, num1Index,num1Mask, 
		 pin_backup, valid_pin_backup, promoted_backup);
  }
  const Ptype capturePtype=target.ptype();
  if (capturePtype==PAWN)
    clearPawn(alt(State::getTurn()),to);
  if (promoteMask!=0 && num0<PtypeTraits<PAWN>::indexLimit)
    clearPawn(State::getTurn(),from);
}
template <class State>
void osl::effect::NumSimpleEffect<State>::
doDropMove(Position to,Ptype ptype)
{
  Piece oldPiece;
  PtypeO ptypeO;
  int num, numIndex;
  mask_t numMask;
  CArray<PieceMask,2> pin_backup;
  CArray<bool,2> valid_pin_backup;
  if(State::getTurn()==BLACK){
    apply_move::ApplyDoUndoDropMove<BLACK,NumSimpleEffect<State> >
      ::prologue(*this, to, ptype, oldPiece, num, ptypeO, numIndex, numMask, pin_backup, valid_pin_backup);
  }
  else{
    apply_move::ApplyDoUndoDropMove<WHITE,NumSimpleEffect<State> >
      ::prologue(*this, to, ptype, oldPiece, num, ptypeO, numIndex, numMask, pin_backup, valid_pin_backup);
  }
  if (ptype==PAWN)
    setPawn(State::getTurn(),to);
}
template<class State>
bool osl::effect::NumSimpleEffect<State>::isConsistent(bool showError) const
{
  if (!State::isConsistent(showError)) 
  {
    if (showError)
      std::cerr << "error before effect\n";
    return false;
  }
  NumSimpleEffectTable<typename State::simple_state_t> effects1(*this);
  if (!(effects1==effects))
  {
    if (showError)
    {
      std::cerr << "Effect error 1" << std::endl;
      std::cerr << *this;
      for(int y=1;y<=9;y++)
	for(int x=9;x>0;x--)
	{
	  Position pos(x,y);
	  if (!(effects1.getEffect(pos)==effects.getEffect(pos)))
	  {
	    std::cerr << pos << ",real=" << effects.getEffect(pos) << ",ideal=" << effects1.getEffect(pos) << std::endl;
	  }
	}
    }
    return false;
  }
  for (int z=0; z<2; ++z) {
    const Player p = indexToPlayer(z);
    const PieceMask pin2 = effect_util::Pin::make(*this, p);
    if (pin(p) != pin2) {
      if (showError)
	std::cerr << "pin for " << p << " differs " << pin(p) << " " << pin2 << "\n";
      return false;
    }
    King8Info king8info2 = King8Info::make(alt(p), *this);
    if (king8Info(p).value != king8info2.value) {
      if (showError)
	std::cerr << "king8info for " << p << " differs " << king8Info(p) << " " << king8info2 << "\n";
      return false;
    }      
  }
  for (int i=0; i<Piece::SIZE; ++i) {
    const Piece p = getPieceOf(i);
    if (p.isOnBoard()) {
      if (promoted.test(i) != p.isPromoted()) {
	if (showError)
	  std::cerr << "promoted differs " << p << " " << promoted << " " << promoted.test(i) << "\n";
	return false;
      }
    }
  }
  return true;
}

template<class State>
bool osl::effect::NumSimpleEffect<State>::isValidMoveByRule(Move move,bool showError) const
{
  return State::isValidMoveByRule(move,showError);
}


template<class State>
template <bool show_error>
bool
#ifdef __GNUC__
__attribute__ ((used))
#endif
osl::effect::NumSimpleEffect<State>::isAlmostValidMove(Move move) const{
  assert(move.isValid());
  assert(move.isNormal());
  assert(this->getTurn() == move.player());
  assert(isValidMoveByRule(move, true));

  const Position from=move.from();
  const Position to=move.to();
  const Piece toPiece=this->getPieceAt(to);
  const Ptype ptype=move.ptype();
  const Player turn = move.player();
    
  if (from.isPieceStand()){ // 打つ手
    // ターゲットが空白か
    if (! toPiece.isEmpty()) {
      if (show_error) std::cerr << "drop on to piece : " << move << std::endl;
      return false;
    }
    // そもそもその駒を持っているか?
    if (! this->hasPieceOnStand(turn,ptype)) {
      if (show_error) std::cerr << turn << " don't have : " << ptype << std::endl;
      return false;
    }
    // 二歩のチェック
    if (ptype==PAWN && State::isPawnMaskSet(turn, to.x())) {
      if (show_error) std::cerr << " Double Pawn : " << move << std::endl;
      return false;
    }
  }
  else{
    const Piece from_piece = this->getPieceAt(from);
    // fromにあるのがその駒か
    if (from_piece.isEmpty() || (from_piece.owner() != turn)){
      if (show_error) 
	std::cerr << " No such piece0 : " << move << std::endl;
      return false;
    }
    // promoteしている時にpromote可能か
    if (move.isPromote()){
      // fromにあるのがその駒か
      if (from_piece.ptype() != unpromote(move.ptype()))
	{
	  if (show_error) 
	    std::cerr << " No such piece1  : " << move << std::endl;
	  return false;
	}
      if (from_piece.isPromotedNotKingGold()){
	if (show_error) 
	  std::cerr << " can't promote promoted piece : " << move << std::endl;
	return false;
      }
    }
    else{
      // fromにあるのがその駒か
      if (from_piece.ptype() != move.ptype()){
	if (show_error) 
	  std::cerr << " No such piece2  : " << move << std::endl;
	return false;
      }
    }
    // toにあるのが，相手の駒か空白か?
    if (!toPiece.isEmpty() && toPiece.owner()==turn) {
      if (show_error) std::cerr << " No move on  : " << move << std::endl;
      return false;
    }
    if(!hasEffectByPiece(from_piece,to)){
      if (show_error) {
	std::cerr << " No such move2 : " << move << std::endl;
      }
      return false;
    }
    // capturePtypeが一致しているか?
    if (toPiece.ptype()!=move.capturePtype()) {
      if (show_error) std::cerr << " Not such capture : " << move 
				<< std::endl << *this;
      return false;
    }
  }

  assert(isValidMoveByRule(move, true));
  return true;
}

template<class State>
bool osl::effect::NumSimpleEffect<State>::
isAlmostValidMove(Move move,bool show_error) const{
  if(show_error)
    return isAlmostValidMove<true>(move);
  else
    return isAlmostValidMove<false>(move);
}

template<class State>
std::ostream& 
osl::effect::operator<<(std::ostream& os,const NumSimpleEffect<State>& state)
{
  os<< static_cast<State const&>(state);
  for(int y=1;y<=9;y++){
    os << 'P' << y;  
    for(int x=9;x>0;x--){
      Position pos(x,y);
      os << record::csa::show(state.getPieceAt(pos)) << state.getEffect(pos);
    }
    os << std::endl;
  }
  // 持ち駒の表示
  for(int num=0;num<Piece::SIZE;num++){
    if (state.standMask(BLACK).test(num)){
      os << "P+00" << record::csa::show(Piece_Table.getPtypeOf(num))
	 << std::endl;
    }
    else if (state.standMask(WHITE).test(num)){
      os << "P-00" << record::csa::show(Piece_Table.getPtypeOf(num))
	 << std::endl;
    }
  }
  return os;
}

template <class BaseState>
class osl::apply_move::DoUndoMoveLockSimple<osl::effect::NumSimpleEffect<BaseState> >
  : public apply_move::DoUndoMoveLockCleanUp
{
  typedef NumSimpleEffect<BaseState> state_t;
  state_t& state;
  Position from, to;
  Piece oldPiece;
  PtypeO oldPtypeO, newPtypeO;
  int num;
  bool pawnPromotion;
  CArray<PieceMask,2> pin_backup; 
  CArray<bool,2> valid_pin_backup;
  PieceMask promoted_backup;
public:
  DoUndoMoveLockSimple(state_t& s, 
		       Position f, Position t, int promoteMask)
    : state(s), from(f), to(t)
  {
    if(state.getTurn()==BLACK){
      apply_move::ApplyDoUndoSimpleMove<BLACK,NumSimpleEffect<BaseState> >::
	prologue(s, from, to, promoteMask, oldPiece, num, oldPtypeO, newPtypeO, 
		 pin_backup, valid_pin_backup, promoted_backup);
    }
    else{
      apply_move::ApplyDoUndoSimpleMove<WHITE,NumSimpleEffect<BaseState> >::
	prologue(s, from, to, promoteMask, oldPiece, num, oldPtypeO, newPtypeO, 
		 pin_backup, valid_pin_backup, promoted_backup);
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
      apply_move::ApplyDoUndoSimpleMove<BLACK,NumSimpleEffect<BaseState> >::
	epilogue(state, from, to, oldPiece, num, oldPtypeO, newPtypeO, 
		 pin_backup, valid_pin_backup, promoted_backup);
    }
    else{
      apply_move::ApplyDoUndoSimpleMove<WHITE,NumSimpleEffect<BaseState> >::
	epilogue(state, from, to, oldPiece, num, oldPtypeO, newPtypeO, 
		 pin_backup, valid_pin_backup, promoted_backup);
    }
  }

};

template <class BaseState>
class osl::apply_move::DoUndoMoveLockDrop<osl::effect::NumSimpleEffect<BaseState> >
  : public apply_move::DoUndoMoveLockCleanUp
{
  typedef NumSimpleEffect<BaseState> state_t;
  state_t& state;
  Position to;
  Piece oldPiece;
  PtypeO ptypeO;
  int num, numIndex;
  mask_t numMask;
  bool pawnDrop;
  CArray<PieceMask,2> pin_backup; 
  CArray<bool,2> valid_pin_backup;
public:
  DoUndoMoveLockDrop(state_t& s, Position t, Ptype ptype)
    : state(s), to(t)
  {
    if(state.getTurn()==BLACK){
      apply_move::ApplyDoUndoDropMove<BLACK,NumSimpleEffect<BaseState> >::
	prologue(s, to, ptype, oldPiece, num, ptypeO, numIndex, numMask, pin_backup, valid_pin_backup);
    }
    else{
      apply_move::ApplyDoUndoDropMove<WHITE,NumSimpleEffect<BaseState> >::
	prologue(s, to, ptype, oldPiece, num, ptypeO, numIndex, numMask, pin_backup, valid_pin_backup);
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
      apply_move::ApplyDoUndoDropMove<BLACK,NumSimpleEffect<BaseState> >::
	epilogue(state, to, oldPiece, num, ptypeO, numIndex, numMask, pin_backup, valid_pin_backup);
    }
    else{
      apply_move::ApplyDoUndoDropMove<WHITE,NumSimpleEffect<BaseState> >::
	epilogue(state, to, oldPiece, num, ptypeO, numIndex, numMask, pin_backup, valid_pin_backup);
    }
  }
};

template <class BaseState>
class osl::apply_move::DoUndoMoveLockCapture<osl::effect::NumSimpleEffect<BaseState> >
  : public apply_move::DoUndoMoveLockCleanUp
{
  typedef NumSimpleEffect<BaseState> state_t;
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
public:
  DoUndoMoveLockCapture(state_t& s, Position f, Position t, Piece tg,
			int promoteMask)
    : state(s), from(f), to(t), target(tg)
  {
    if(state.getTurn()==BLACK){
      apply_move::ApplyDoUndoCaptureMove<BLACK,NumSimpleEffect<BaseState> >::
	prologue(s, from, to, target, promoteMask, oldPiece, oldPtypeO, 
		 capturePtypeO, newPtypeO, num0, num1, num1Index,num1Mask, 
		 pin_backup, valid_pin_backup, promoted_backup);
    }
    else{
      apply_move::ApplyDoUndoCaptureMove<WHITE,NumSimpleEffect<BaseState> >::
	prologue(s, from, to, target, promoteMask, oldPiece, oldPtypeO, 
		 capturePtypeO, newPtypeO, num0, num1, num1Index,num1Mask, 
		 pin_backup, valid_pin_backup, promoted_backup);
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
      apply_move::ApplyDoUndoCaptureMove<BLACK,NumSimpleEffect<BaseState> >::
	epilogue(state, from, to, target, oldPiece, 
		 oldPtypeO, capturePtypeO, newPtypeO, 
		 num0, num1, num1Index,num1Mask, 
		 pin_backup, valid_pin_backup, promoted_backup);
    }
    else{
      apply_move::ApplyDoUndoCaptureMove<WHITE,NumSimpleEffect<BaseState> >::
	epilogue(state, from, to, target, oldPiece, 
		 oldPtypeO, capturePtypeO, newPtypeO, 
		 num0, num1, num1Index,num1Mask, 
		 pin_backup, valid_pin_backup, promoted_backup);
    }
  }
};

namespace osl
{
  namespace simple_state_detail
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
  } // simple_state_detail namespace
}


template<class State>
template <osl::Player P, class Action,bool checkDone, class PositionCheck>
inline
void osl::NumSimpleEffect<State>::
forEachEffectWithCheck(Position pos,Action & action,PositionCheck const& positionCheck) const 
{
  for (int i=0;i<U;i++) {
    Direction dir=static_cast<Direction>(i);
    Position pos1=pos-Board_Table.template getOffset<P>(dir);
    Piece p=this->getPieceAt(pos1);
    PtypeO ptypeo=p.ptypeO();
    if (Ptype_Table.getShortMoveMask(P,ptypeo,dir)!=0) {
      action.template doAction<P>(p,pos);
      if (simple_state_detail::CheckDoneIf<checkDone>::done(action)) return;
    }
  }
  for (int i=U+1;i<=SHORT_DIRECTION_MAX;i++) {
    Direction dir=static_cast<Direction>(i);
    Position pos1=pos-Board_Table.template getOffset<P>(dir);
    Piece p=this->getPieceAt(pos1);
    PtypeO ptypeo=p.ptypeO();
    if (Ptype_Table.getShortMoveMask(P,ptypeo,dir)!=0) {
      action.template doAction<P>(p,pos);
      if (simple_state_detail::CheckDoneIf<checkDone>::done(action)) return;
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
	if (simple_state_detail::CheckDoneIf<checkDone>::done(action)) return;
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
	if (simple_state_detail::CheckDoneIf<checkDone>::done(action)) return;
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
	if (simple_state_detail::CheckDoneIf<checkDone>::done(action)) return;
      }
    retry:;
    }
  }
}

namespace osl 
{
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

template <class State>
template <osl::Player P>
bool osl::NumSimpleEffect<State>::
hasEffectByWithRemove(Position target,Position removed) const
{
  Piece ret=Piece::EMPTY();
  typedef effect_action::GetPiece action_t;
  action_t getPieceAction(ret);
  forEachEffectWithCheck<P,action_t,true,PositionIsEmpty>(target,getPieceAction,PositionIsEmpty(removed));
  return ret!=Piece::EMPTY();
}


#endif /* _NUM_SIMPLE_EFFECT_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
