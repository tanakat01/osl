/* pawnMaskState.cc
 */

#include "osl/pawnMaskState.h"
#include "osl/applyMove.h"
#include "osl/doUndoMoveLock.h"
#include "osl/doUndoMoveLock.tcc"
#include <iostream>

namespace osl 
{
  // explicit instantiation
  template DoUndoMoveLock::DoUndoMoveLock(PawnMaskState&, Move);

} // namespace osl

osl::PawnMaskState::PawnMaskState(){
  init();
}

osl::PawnMaskState::PawnMaskState(Handicap h){
  init(h);
}

void osl::PawnMaskState::init(){
  turn=BLACK;
#if 1
  SimpleState::init();
  clearAll(pawnMask[0]);
  clearAll(pawnMask[1]);
#else
  for (int ipos=0;ipos<POSITION_SIZE;ipos++){
    setBoard(static_cast<Position>(ipos),PIECE_EDGE);
  }
  for (int y=1;y<=9;y++)
    for (int x=9;x>0;x--){
      setBoard(newPosition(x,y),PIECE_EMPTY);
    }

  //  promoteMask.clearAll();
  offBoardMask[playerToIndex(BLACK)].clearAll();
  offBoardMask[playerToIndex(WHITE)].clearAll();
  usedMask.clearAll();
#endif
}
  

void osl::PawnMaskState::init(Handicap h){
  SimpleState::init(h);
  turn=BLACK;
  clearAll(pawnMask[0]);
  clearAll(pawnMask[1]);
  for(int num=PtypeTraits<PAWN>::indexMin;
      num< PtypeTraits<PAWN>::indexLimit; num++){
    Piece p=getPieceOf(num);
    Player player=getOwner(p);
    Position pos=getPosition(p);
    if(!isOffBoard(pos)){
      assert(!isPawnMaskSet(player,getX(pos)));
      setPos(pawnMask[playerToIndex(player)],pos);
    }
  }
#if 0
  // 歩
  for (int x=9;x>0;x--){
    setPiece(BLACK,newPosition(x,7),PAWN);
    setPiece(WHITE,newPosition(x,3),PAWN);
  }
  // 
  setPiece(BLACK,newPosition(1,9),LANCE);
  setPiece(BLACK,newPosition(9,9),LANCE);
  setPiece(WHITE,newPosition(1,1),LANCE);
  setPiece(WHITE,newPosition(9,1),LANCE);
  //
  setPiece(BLACK,newPosition(2,9),KNIGHT);
  setPiece(BLACK,newPosition(8,9),KNIGHT);
  setPiece(WHITE,newPosition(2,1),KNIGHT);
  setPiece(WHITE,newPosition(8,1),KNIGHT);
  //
  setPiece(BLACK,newPosition(3,9),SILVER);
  setPiece(BLACK,newPosition(7,9),SILVER);
  setPiece(WHITE,newPosition(3,1),SILVER);
  setPiece(WHITE,newPosition(7,1),SILVER);
  //
  setPiece(BLACK,newPosition(4,9),GOLD);
  setPiece(BLACK,newPosition(6,9),GOLD);
  setPiece(WHITE,newPosition(4,1),GOLD);
  setPiece(WHITE,newPosition(6,1),GOLD);
  //
  setPiece(BLACK,newPosition(5,9),KING);
  setPiece(WHITE,newPosition(5,1),KING);
  //
  setPiece(BLACK,newPosition(8,8),BISHOP);
  setPiece(WHITE,newPosition(2,2),BISHOP);
  //
  setPiece(BLACK,newPosition(2,8),ROOK);
  setPiece(WHITE,newPosition(8,2),ROOK);
#endif
}
  

osl::PawnMaskState::~PawnMaskState(){}

void osl::PawnMaskState::setPiece(Player player,Position pos,Ptype ptype){
  int num;
  for (num=0;num<40;num++){
    if (!usedMask.isSet(num) && numTable.getPtype(num)==unpromote(ptype)
	&& (ptype!=KING || 
	    num==PtypeTraits<KING>::indexMin+playerToIndex(player))){
      usedMask.setNum(num);
	
      Piece p=newPiece(player,ptype,num,pos);
      setPieceOf(num,p);
      setBoard(pos,p);
      if (pos==OFFBOARD)
	offBoardMask[playerToIndex(player)].setNum(num);
      else{
	if (ptype==PAWN)
	  setPos(pawnMask[playerToIndex(player)],pos);

      }
      return;
    }
  }
  std::cerr << "osl::PawnMaskState::setPiece! maybe too many pieces " 
	    << ptype << " " << pos << " " << player << "\n";
  abort();
}

void osl::PawnMaskState::setPieceAll(Player player){
  for (int num=0;num<40;num++){
    if (!usedMask.isSet(num)){
      usedMask.setNum(num);
      offBoardMask[playerToIndex(player)].setNum(num);
      Piece p=newPiece(player,numTable.getPtype(num),num,OFFBOARD);
      setPieceOf(num,p);
    }
  }
}
// check

bool osl::PawnMaskState::isConsistent(bool showError) const
{
#if 1
  if(!SimpleState::isConsistent(showError)) return false;
#else
  // board上の要素のconsistency
  for (int y=1;y<=9;y++)
  {
    for (int x=9;x>=1;x--)
    {
      const Position pos=newPosition(x,y);
      const Piece p0=getPieceOnBoard(pos);
      if (isPiece(p0))
      {
	if (getPosition(p0)!=pos)
	{
	  if (showError) 
	    std::cerr << "Position " << getPosition(p0) << "!=" << pos << std::endl;
	  return false;
	}
	int num=getNum(p0);
	if (!validNum(num) || !usedMask.isSet(num)){
	  if (showError) std::cerr << "NotUsed, num=" << num << std::endl;
	  return false;
	}
	Piece p1=getPieceOf(num);
	if (p0!=p1){
	  if (showError) std::cerr << "board[" << pos << "]!=" 
				   << "piece[" << num << "]" << std::endl;
	  return false;
	}
      }
    }
  }
  // piecesのconsistency
  for (int num0=0;num0<PIECE_SIZE;num0++)
  {
    if (isOnBoardNum(num0))
    {
      Piece p0=getPieceOf(num0);
      Ptype ptype=getPtype(p0);
      if (unpromote(ptype)!=numTable.getPtype(num0)){
	if (showError) std::cerr << "ptype of piece[" << num0 << "]=" 
				 << ptype << std::endl;
	return false;
      }
      if (!isOnBoard(p0)){
	if (showError) std::cerr << "mochigoma[" << num0 << "]=true" << std::endl;
	return false;
      }
      Position pos=getPosition(p0);
      if (!isOnBoard(pos)) {
	if (showError) std::cerr << "position " << pos << " is not onboard" << std::endl;
	return false;
      }
      Piece p1=getPieceAt(pos);
      int num1=getNum(p1);
      if (num0 !=num1){
	if (showError) std::cerr << "pieces[" << num0 << "]=" << p0 << ",board[" << pos << "] is " << p1 << std::endl;
	return false;
      }
    }
    else
    {
      Piece p0=getPieceOf(num0);
      Ptype ptype=getPtype(p0);
      if (getNum(p0)!=num0){
	if (showError) 
	  std::cerr << "pieces[" << num0 << "="
		    << p0 << std::endl;
	return false;
	  
      }
      if (ptype!=numTable.getPtype(num0)){
	if (showError) std::cerr << "ptype of piece[" << num0 << "]=" 
				 << ptype << std::endl;
	return false;
      }
      if (getPosition(p0)!=OFFBOARD){
	if (showError) std::cerr << p0 << " must be offboard" << std::endl;
	return false;
      }
    }
  }
#endif
  //      Player owner=getOwner(p0);
  // pawnMask;
  {
    BitXmask pawnMask1[2];
    clearAll(pawnMask1[0]);
    clearAll(pawnMask1[1]);
    for (int num=PtypeTraits<PAWN>::indexMin;
	 num<PtypeTraits<PAWN>::indexLimit;num++){
      if (isOnBoardNum(num)){
	Piece p=getPieceOf(num);
	if (!isPromoted(p)){
	  setPos(pawnMask1[playerToIndex(getOwner(p))],
		 getPosition(p));
	}
      }
    }
    if ((pawnMask[0]!=pawnMask1[0])
	|| (pawnMask[1]!=pawnMask1[1]))
    {
      if (showError) 
	std::cerr << "pawnMask "
		  << pawnMask[0] << "!=" << pawnMask1[0] 
		  << " || " <<  pawnMask[1] << "!=" << pawnMask1[1]
		  << std::endl;
      return false;
    }
  }
  // blackMask;
  return true;
}

bool osl::PawnMaskState::isAlmostValidMove(Move move,bool showError) const
{
  if (showError)
  {
    const bool valid = 
      osl::PawnMaskState::template isAlmostValidMove<true>(move);
    if (! valid)
      std::cerr << *this << " " << move << std::endl;
    return valid;
  }
  else
    return osl::PawnMaskState::template isAlmostValidMove<false>(move);
}
template <bool showError>
bool osl::PawnMaskState::isAlmostValidMove(Move move) const
{
  assert(move);		// guard for MOVE_INVALID
  assert(getTurn() == getPlayer(move));
  return SimpleState::isAlmostValidMove<showError>(move);
}
bool osl::PawnMaskState::isValidMove(Move move,bool showError) const
{
  if (getTurn() != getPlayer(move)){
    if (showError) std::cerr << "invalid player move : " << move << std::endl;
    return false;
  }
  return SimpleState::isValidMove(move,showError);
}

bool osl::PawnMaskState::dump()
{
  return std::cerr << *this << "\n";
}
  
bool osl::operator==(const PawnMaskState& st1,const PawnMaskState& st2){
  assert(st1.isConsistent(false));
  assert(st2.isConsistent(false));
  if (st1.turn!=st2.turn) return false;
  if (st1.pawnMask[0]!=st2.pawnMask[0]) return false;
  if (st1.pawnMask[1]!=st2.pawnMask[1]) return false;
  for (int y=1;y<=9;y++)
    for (int x=9;x>0;x--){
      Piece p1=st1.getPieceOnBoard(newPosition(x,y));
      Piece p2=st2.getPieceOnBoard(newPosition(x,y));
      if (getPtypeO(p1)!=getPtypeO(p2)) return false;
    }
  return true;
      
}

std::ostream& osl::operator<<(std::ostream& os,const PawnMaskState& state){
  os << static_cast<SimpleState>(state);
  os << state.getTurn() << std::endl;
  return os;
}

void osl::PawnMaskState::doMove(Move move)
{
  ApplyMoveOfTurn::doMove(*this,move);
}
  
void osl::PawnMaskState::doSimpleMove(Position from, Position to, int promoteMask)
{
  Piece oldPiece;
  int num;
  if(getTurn()==BLACK){
    ApplyDoUndoSimpleMove<BLACK,PawnMaskState>::
      prologue(*this, from, to, promoteMask, oldPiece, num);
  }
  else{
    ApplyDoUndoSimpleMove<WHITE,PawnMaskState>::
      prologue(*this, from, to, promoteMask, oldPiece, num);
  }

  if (promoteMask!=0 && num<PtypeTraits<PAWN>::indexLimit)
    clearPawn(getTurn(), from);
}

void osl::PawnMaskState::doDropMove(Position to,Ptype ptype)
{
  Piece oldPiece;
  int num, numIndex, numLow;
  if(getTurn()==BLACK){
    ApplyDoUndoDropMove<BLACK,PawnMaskState>::
      prologue(*this, ptype, to, oldPiece, num, numIndex, numLow);
  }
  else{
    ApplyDoUndoDropMove<WHITE,PawnMaskState>::
      prologue(*this, ptype, to, oldPiece, num, numIndex, numLow);
  }
  if (ptype==PAWN)
    setPawn(getTurn(),to);
}

void osl::PawnMaskState::doCaptureMove(Position from, Position to, Piece target,int promoteMask)
{
  Piece oldPiece;
  int num0, num1;
  int num1Index, num1Mask;
  Ptype capturePtype;
  if(getTurn()==BLACK){
    ApplyDoUndoCaptureMove<BLACK,PawnMaskState>::
      prologue(*this, from, to, target, promoteMask,
	       capturePtype, oldPiece, num0, num1, num1Index, num1Mask);
  }
  else{
    ApplyDoUndoCaptureMove<WHITE,PawnMaskState>::
      prologue(*this, from, to, target, promoteMask,
	       capturePtype, oldPiece, num0, num1, num1Index, num1Mask);
  }

  if (capturePtype==PAWN)
    clearPawn(alt(getTurn()),to);
  if (promoteMask!=0 && num0<PtypeTraits<PAWN>::indexLimit)
    clearPawn(getTurn(),from);
}

osl::DoUndoMoveLockSimple<osl::PawnMaskState>::
DoUndoMoveLockSimple(PawnMaskState& s, 
		     Position f, Position t, int promoteMask)
  : state(s), from(f), to(t)
{
  if(s.getTurn()==BLACK){
    ApplyDoUndoSimpleMove<BLACK,PawnMaskState>::
      prologue(state, from, to, promoteMask, oldPiece, num);
  }
  else{
    ApplyDoUndoSimpleMove<WHITE,PawnMaskState>::
      prologue(state, from, to, promoteMask, oldPiece, num);
  }
  clearPawn = (promoteMask!=0) && (num < PtypeTraits<PAWN>::indexLimit);
  if (clearPawn)
    s.clearPawn(s.getTurn(),from);
}

osl::DoUndoMoveLockSimple<osl::PawnMaskState>::
~DoUndoMoveLockSimple()
{
  if (clearPawn)
    state.setPawn(state.getTurn(),from);
  if(state.getTurn()==BLACK){
    ApplyDoUndoSimpleMove<BLACK,PawnMaskState>::
      epilogue(state, from, to, oldPiece, num);
  }
  else{
    ApplyDoUndoSimpleMove<WHITE,PawnMaskState>::
      epilogue(state, from, to, oldPiece, num);
  }
}

osl::DoUndoMoveLockDrop<osl::PawnMaskState>::
DoUndoMoveLockDrop(PawnMaskState& s, Position t, Ptype ptype)
  : state(s), to(t)
{
  if(state.getTurn()==BLACK){
    ApplyDoUndoDropMove<BLACK,PawnMaskState>::
      prologue(s, ptype, to, oldPiece, num, numIndex, numLow);
  }
  else{
    ApplyDoUndoDropMove<WHITE,PawnMaskState>::
      prologue(s, ptype, to, oldPiece, num, numIndex, numLow);
  }
  pawnDrop = (ptype==PAWN);
  if (pawnDrop)
    s.setPawn(state.getTurn(),to);
}

osl::DoUndoMoveLockDrop<osl::PawnMaskState>::
~DoUndoMoveLockDrop()
{
  if (pawnDrop)
    state.clearPawn(state.getTurn(),to);
  if(state.getTurn()==BLACK){
    ApplyDoUndoDropMove<BLACK,PawnMaskState>::
      epilogue(state, to, oldPiece, num, numIndex, numLow);
  }
  else{
    ApplyDoUndoDropMove<WHITE,PawnMaskState>::
      epilogue(state, to, oldPiece, num, numIndex, numLow);
  }
}

osl::DoUndoMoveLockCapture<osl::PawnMaskState>::
DoUndoMoveLockCapture(PawnMaskState& s, 
		      Position f, Position t, Piece tg,
		      int promoteMask)
  : state(s), from(f), to(t), target(tg)
{
  if(state.getTurn()==BLACK){
    ApplyDoUndoCaptureMove<BLACK,PawnMaskState>::
      prologue(s, from, to, target, promoteMask,
	       capturePtype, oldPiece, num0, num1, num1Index, num1Mask);
  }
  else{
    ApplyDoUndoCaptureMove<WHITE,PawnMaskState>::
      prologue(s, from, to, target, promoteMask,
	       capturePtype, oldPiece, num0, num1, num1Index, num1Mask);
  }
  pawnCapture = (capturePtype==PAWN);
  if (pawnCapture)
    s.clearPawn(alt(s.getTurn()),to);
  pawnPromotion = (promoteMask!=0) && (num0<PtypeTraits<PAWN>::indexLimit);
  if (pawnPromotion)
    s.clearPawn(s.getTurn(),from);
}
osl::DoUndoMoveLockCapture<osl::PawnMaskState>::
~DoUndoMoveLockCapture()
{
  if (pawnPromotion)
    state.setPawn(state.getTurn(), from);
  if (pawnCapture)
    state.setPawn(alt(state.getTurn()), to);
  if(state.getTurn()==BLACK){
    ApplyDoUndoCaptureMove<BLACK,PawnMaskState>::
      epilogue(state, from, to, target, oldPiece, num0, num1, num1Index, num1Mask);
  }
  else{
    ApplyDoUndoCaptureMove<WHITE,PawnMaskState>::
      epilogue(state, from, to, target, oldPiece, num0, num1, num1Index, num1Mask);
  }
}

    

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
