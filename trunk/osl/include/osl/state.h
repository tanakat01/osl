#ifndef _STATE_H
#define _STATE_H
#include "direction.h"
#include "board.h"
#include "ptype.h"
#include "piece.h"
#include "move.h"
#include "player.h"
#include "loki.h"
#include <vector>
#include <iostream>
namespace osl{
  template<typename Xmask>
    class SimpleState{
    friend inline std::ostream& operator<<(std::ostream& os,const SimpleState<Xmask>& state){
      for(int y=1;y<=9;y++){
	os << 'P' << y;  
	for(int x=1;x<=9;x++){
	  csaShow(os,state.getPieceAt(newPosition(x,y)));
	}
	os << std::endl;
      }
      // 持ち駒の表示
      for(int num=0;num<PIECE_SIZE;num++){
	if(state.offBoardMask[0].isSet(num)){
	  os << "P+00";
	  csaShow(os,numTable.getPtype(num));
	  os << std::endl;
	}
	else if(state.offBoardMask[1].isSet(num)){
	  os << "P-00";
	  csaShow(os,numTable.getPtype(num));
	  os << std::endl;
	}
      }
      return os;
    }
    private:
    friend inline bool operator==(const SimpleState& st1,const SimpleState& st2){
      assert(st1.isConsistent(false));
      assert(st2.isConsistent(false));
      if(st1.turn!=st2.turn) return false;
      if(st1.pawnMask[0]!=st2.pawnMask[0]) return false;
      if(st1.pawnMask[1]!=st2.pawnMask[1]) return false;
      for(int y=1;y<=9;y++)
	for(int x=1;x<=9;x++){
	  Piece p1=st1.getPieceAt(newPosition(x,y));
	  Piece p2=st2.getPieceAt(newPosition(x,y));
	  if(getPtypeO(p1)!=getPtypeO(p2)) return false;
	}
      return true;

    }
    Player turn;
    Xmask pawnMask[2];
    PieceMask onBoardMask[2];
    PieceMask offBoardMask[2];
    PieceMask usedMask;
    Piece board[POSITION_SIZE];
    Piece pieces[PIECE_SIZE];
    // for test
    int counter;
    
    public:
    // 生成に関するもの
    explicit SimpleState();
    template<typename OtherXmask>
      explicit SimpleState<Xmask>(const SimpleState<OtherXmask>& otherstate);
    void init();
    // setter getter
    Piece getPieceOf(int num) const;
    void setPieceOf(int num,Piece p){
      pieces[num]=p;
    }
    void setBoard(Position pos,Piece piece);
    bool isPawnMaskSet(int index, int x)const {return isSet(pawnMask[index],x);}
    void clearPawn(Player pl,Position pos){
      clearPos(pawnMask[playerToIndex(pl)],pos);
    }
    void setPawn(Player pl,Position pos){
      setPos(pawnMask[playerToIndex(pl)],pos);
    }
    PieceMask& getOnBoardMaskRef(int index) {return onBoardMask[index];}
    PieceMask& getOffBoardMaskRef(int index) {return offBoardMask[index];}
    PieceMask& getUsedMaskRef() {return usedMask;}
    const PieceMask& getOnBoardMask(int index) const {return onBoardMask[index];}
    const PieceMask& getOffBoardMask(int index) const {return offBoardMask[index];}
    const PieceMask& getUsedMask() const {return usedMask;}
    void setPiece(Player player,Position pos,Ptype ptype);
    void setPieceAll(Player player);
    void setTurn(Player player);
    Player getTurn() const;
    Piece getPieceAt(Position pos) const;
    
    void incCounter(){counter++;}
    // check
    bool isConsistent(bool showError=true) const;
    // move methods
    void doSimpleMove(Position from, Position to, int promoteMask);
    void undoSimpleMove(Position from, Position to, int promoteMask);
    void doPutMove(Position to,Ptype ptype);
    void undoPutMove(Position to,Ptype ptype);
    void doCaptureMove(Position from, Position to, Piece p1,int promoteMask);
    void undoCaptureMove(Position from, Position to, Ptype capturePtype,int promoteMask);
    void doMove(Move move);
    void undoMove(Move move);
    template <class T,class F>
      T doUndoSimpleMove(F func,Position from, Position to, int promoteMask);
    template <class T,class F>
      T doUndoPutMove(F func,Position to, Ptype ptype);
    template <class T,class F>
      T doUndoCaptureMove(F func,Position from, Position to, Piece p1,int promoteMask);
    template<class T,class F>
      T doUndoMove(F func,Move move);
#if 0
    // effect
    template<Player P>
      inline bool hasEffectPos(Position p);
    bool hasEffectBy(Player player,Position p);
    template<Player P>
      inline bool hasEffectPosBoard(Position p);
    bool hasEffectByBoard(Player player,Position p);
#endif
  };
  
  // 生成
  
  template<typename Xmask>
    inline SimpleState<Xmask>::SimpleState(){
    init();
  }
  
  
  template<typename Xmask>
    template<typename OtherXmask>
    inline SimpleState<Xmask>::SimpleState(const SimpleState<OtherXmask>& state){
    turn=state.getTurn();
    onBoardMask[0]=state.getOnBoardMask(0);
    onBoardMask[1]=state.getOnBoardMask(1);
    offBoardMask[0]=state.getOffBoardMask(0);
    offBoardMask[1]=state.getOffBoardMask(1);
    usedMask=state.getUsedMask();
    for(int pos=0;pos<POSITION_SIZE;pos++)
      setBoard(static_cast<Position>(pos),state.getPieceAt(static_cast<Position>(pos)));
    for(int num=0;num<PIECE_SIZE;num++)
      setPieceOf(num,state.getPieceOf(num));
    clearAll(pawnMask[0]);
    for(int i=0;i<10;i++)
      if(state.isPawnMaskSet(0,i))
	set(pawnMask[0],i);
    clearAll(pawnMask[1]);
    for(int i=0;i<10;i++)
      if(state.isPawnMaskSet(1,i))
	set(pawnMask[1],i);
  }
  
  template<typename Xmask>
    inline void SimpleState<Xmask>::init(){
    turn=BLACK;
    for(int ipos=0;ipos<POSITION_SIZE;ipos++){
      setBoard(static_cast<Position>(ipos),PIECE_EDGE);
    }
    for(int y=1;y<=9;y++)
      for(int x=1;x<=9;x++){
	setBoard(newPosition(x,y),PIECE_EMPTY);
      }
    clearAll(pawnMask[0]);
    clearAll(pawnMask[1]);
    onBoardMask[0].clearAll();
    onBoardMask[1].clearAll();
    //  promoteMask.clearAll();
    offBoardMask[0].clearAll();
    offBoardMask[1].clearAll();
    usedMask.clearAll();
  }
  
  // setter getter
  
  template<typename Xmask>
    inline Piece SimpleState<Xmask>::getPieceOf(int num) const{
    return pieces[num];
  }
  
  template<typename Xmask>
    inline void SimpleState<Xmask>::setBoard(Position pos,Piece piece){
    board[static_cast<int>(pos)]=piece;
  }
  
  template<typename Xmask>
    inline void SimpleState<Xmask>::setTurn(Player player){
    turn=player;
  }
  template<typename Xmask>
    inline Player SimpleState<Xmask>::getTurn() const{
    return turn;
  }
  template<typename Xmask>
    inline Piece SimpleState<Xmask>::getPieceAt(Position pos) const{
    return board[static_cast<int>(pos)];
  }
  
  template<typename Xmask>
    inline void SimpleState<Xmask>::setPiece(Player player,Position pos,Ptype ptype){
    int num;
    for(num=0;num<40;num++){
      if(!usedMask.isSet(num) && numTable.getPtype(num)==unpromote(ptype)
	 && (ptype!=KING || 
	     num==PtypeTraits<KING>::indexMin+playerToIndex(player))){
	usedMask.setNum(num);
	//      std::cout << num << std::endl;
	//std::cout << "usedMask=" << usedMask << std::endl;
	//std::cout << "onBoardMask[0]=" << onBoardMask[0] << std::endl;
	//std::cout << "onBoardMask[1]=" << onBoardMask[1] << std::endl;
	//std::cout << "offBoardMask[0]=" << offBoardMask[0] << std::endl;
	//std::cout << "offBoardMask[1]=" << offBoardMask[1] << std::endl;
	
	Piece p=newPiece(player,ptype,num,pos);
	setPieceOf(num,p);
	setBoard(pos,p);
	if(pos==OFFBOARD)
	  offBoardMask[playerToIndex(player)].setNum(num);
	else{
	  if(ptype==PAWN)
	    setPos(pawnMask[playerToIndex(player)],pos);
	  onBoardMask[playerToIndex(player)].setNum(num);
	}
	return;
      }
    }
    assert(0);
  }
  
  template<typename Xmask>
    inline void SimpleState<Xmask>::setPieceAll(Player player){
    for(int num=0;num<40;num++){
      if(!usedMask.isSet(num)){
	offBoardMask[playerToIndex(player)].setNum(num);
      }
    }
  }
  
  // check
  
  template<typename Xmask>
    inline bool SimpleState<Xmask>::isConsistent(bool showError) const{
    // board上の要素のconsistency
    for(int i=0;i<POSITION_SIZE;i++){
      Piece p0=getPieceAt(static_cast<Position>(i));
      if(isPiece(p0)){
	if(getPosition(p0)!=static_cast<Position>(i)){
	  if(showError) std::cout << "Position" << getPosition(p0) << "!=" << static_cast<Position>(i) << std::endl;
	  return false;
	}
	int num=getNum(p0);
	if(!validNum(num) || !usedMask.isSet(num)){
	  if(showError) std::cout << "NotUsed, num=" << num << std::endl;
	  return false;
	}
	Piece p1=getPieceOf(num);
	if(p0!=p1){
	  if(showError) std::cout << "board[" << static_cast<Position>(i) << "]!=" 
				  << "piece[" << num << "]" << std::endl;
	  return false;
	}
      }
    }
    // piecesのconsistency
    for(int num0=0;num0<PIECE_SIZE;num0++){
      if(usedMask.isSet(num0)){
	Piece p0=getPieceOf(num0);
	Ptype ptype=getPtype(p0);
	if( unpromote(ptype)!=numTable.getPtype(num0)){
	  if(showError) std::cout << "ptype of piece[" << num0 << "]=" 
				  << ptype << std::endl;
	  return false;
	}
	if(onBoardMask[0].isSet(num0) || onBoardMask[1].isSet(num0)){
	  if(!isOnBoard(p0)){
	    if(showError) std::cout << "mochigoma[" << num0 << "]=true" << std::endl;
	    return false;
	  }
	  Position pos=getPosition(p0);
	  if(!isOnBoard(pos)) {
	    if(showError) std::cout << "position " << pos << " is not onboard" << std::endl;
	    return false;
	  }
	  Piece p1=getPieceAt(pos);
	  int num1=getNum(p1);
	  if(num0 !=num1){
	    if(showError) std::cout << "pieces[" << num0 << "]=" << p0 << ",board[" << pos << "] is " << p1 << std::endl;
	    return false;
	  }
	}
	//      Player owner=getOwner(p0);
	// pawnMask;
	// blackMask;
      }
    }
    return true;
  }
  
  
  // moveによるstateを変化させるメソッド群
  // 別ファイルに移した方がよいかも
  template<typename Xmask>
    template <class T,class F>
    inline  T SimpleState<Xmask>::doUndoSimpleMove(F func,Position from, Position to, int promoteMask){
    Piece p0=getPieceAt(from);
    Piece newPiece=promoteWithMask(p0,promoteMask);
    newPiece+=(to-from);
    int num0=getNum(p0);
    setBoard(from,PIECE_EMPTY);
    setBoard(to,newPiece);
    setPieceOf(num0,newPiece);
    turn=alt(turn);
    T ret=func();
    turn=alt(turn);
    setBoard(from,p0);
    setBoard(to,PIECE_EMPTY);
    setPieceOf(num0,p0);
    return ret;
  }
  
  
  template<typename Xmask>
    template <class T,class F>
    inline T SimpleState<Xmask>::doUndoPutMove(F func,Position to, Ptype ptype){
    T ret;
    int numIndex=ptypeTable.getIndex(ptype);
    unsigned int ownMochigoma=
      offBoardMask[playerToIndex(turn)].getMask(numIndex) & ptypeTable.getMaskLow(ptype);
    assert(ownMochigoma!=0);
    int numLow=bsf(ownMochigoma);
    int num=numLow|(numIndex<<5);
    Piece p=newPiece(turn,ptype,num,to);
    int numMask=1<< numLow;
    setPieceOf(num,p);
    setBoard(to,p);
    offBoardMask[playerToIndex(turn)].xorMask(numIndex,numMask);
    onBoardMask[playerToIndex(turn)].xorMask(numIndex,numMask);
    
    if(ptype==PAWN){
      int index=playerToIndex(turn);
      setPos(pawnMask[index],to);
      turn=alt(turn);
      ret=func();
      turn=alt(turn);
      clearPos(pawnMask[index],to);
    }
    else{
      turn=alt(turn);
      ret=func();
      turn=alt(turn);
    }
    offBoardMask[playerToIndex(turn)].xorMask(numIndex,numMask);
    onBoardMask[playerToIndex(turn)].xorMask(numIndex,numMask);
    setBoard(to,PIECE_EMPTY);
    //
    return ret;
  }
  template<typename Xmask>
    template <class T,class F>
    inline T SimpleState<Xmask>::doUndoCaptureMove(F func,Position from, Position to, Piece p1,int promoteMask){
    T ret;
    
    Ptype capturePtype=getPtype(p1);
    Piece p0=getPieceOf(from);
    Piece newPiece=promoteWithMask(p0,promoteMask);
    newPiece+=(to-from);
    int num0=getNum(p0);
    setBoard(from,PIECE_EMPTY);
    setPieceOf(num0,newPiece);
    setBoard(to,newPiece);
    
    int num1=getNum(p1);
    int num1Index=numToIndex(num1);
    int num1Mask=numToMask(num1);
    onBoardMask[playerToIndex(alt(turn))].xorMask(num1Index,num1Mask);
    offBoardMask[playerToIndex(turn)].xorMask(num1Index,num1Mask);
    if(capturePtype==PAWN){
      clearPos(pawnMask[playerToIndex(alt(turn))],to);
      turn=alt(turn);
      ret=func();
      turn=alt(turn);
      setPos(pawnMask[playerToIndex(alt(turn))],to);
    }
    else{
      turn=alt(turn);
      ret=func();
      turn=alt(turn);
    }
    onBoardMask[playerToIndex(alt(turn))].xorMask(num1Index,num1Mask);
    offBoardMask[playerToIndex(turn)].xorMask(num1Index,num1Mask);
    setBoard(from,p0);
    setPieceOf(num0,p0);
    setBoard(to,p1);
    setPieceOf(num1,p1);
    
    return ret;
  }
  template<typename Xmask>
    template <class T,class F>
    inline T SimpleState<Xmask>::doUndoMove(F func,Move move){
    Position from=getFrom(move);
    Position to=getTo(move);
    if(from==OFFBOARD){
      return doUndoPutMove<T,F>(func,to,getPtype(move));
    }
    else{
      Piece p1=getPieceAt(to);
      if(p1 != PIECE_EMPTY){
	return doUndoCaptureMove<T,F>(func,from,to,p1,getPromoteMask(move));
      }
      else{
	return doUndoSimpleMove<T,F>(func,from,to,getPromoteMask(move));
      }
    }
  }
  template<typename Xmask>
    inline void SimpleState<Xmask>::doSimpleMove(Position from, Position to, int promoteMask){
    Piece p0=getPieceAt(from);
    Piece newPiece=promoteWithMask(p0,promoteMask);
    newPiece+=(to-from);
    int num0=getNum(p0);
    setBoard(from,PIECE_EMPTY);
    setBoard(to,newPiece);
    setPieceOf(num0,newPiece);
  }
  template<typename Xmask>
    inline void SimpleState<Xmask>::undoSimpleMove(Position from, Position to, int promoteMask){
    Piece p0=getPieceAt(to);
    Piece oldPiece=unpromoteWithMask(p0,promoteMask);
    oldPiece+=(from-to);
    int num0=getNum(p0);
    setBoard(from,oldPiece);
    setBoard(to,PIECE_EMPTY);
    setPieceOf(num0,oldPiece);
  }
  
  template<typename Xmask>
    inline void SimpleState<Xmask>::doMove(Move move){
    Position from=getFrom(move);
    Position to=getTo(move);
    if(from==OFFBOARD){
      doPutMove(to,getPtype(move));
    }
    else{
      Piece p1=getPieceAt(to);
      if(p1 != PIECE_EMPTY){
	doCaptureMove(from,to,p1,getPromoteMask(move));
      }
      else{
	doSimpleMove(from,to,getPromoteMask(move));
      }
    }
    turn=alt(turn);
  }
  template<typename Xmask>
    inline void SimpleState<Xmask>::undoMove(Move move){
    turn=alt(turn);
    Position from=getFrom(move);
    Position to=getTo(move);
    if(from==OFFBOARD){
      undoPutMove(to,getPtype(move));
    }
    else{
      Ptype capturePtype=getCapturePtype(move);
      if(capturePtype!=PTYPE_EMPTY){
	undoCaptureMove(from,to,capturePtype,getPromoteMask(move));
      }
      else{
	undoSimpleMove(from,to,getPromoteMask(move));
      }
    }
  }
  
  template<typename Xmask>
    inline void SimpleState<Xmask>::doPutMove(Position to,Ptype ptype){
    int numIndex=ptypeTable.getIndex(ptype);
    unsigned int ownMochigoma=
      offBoardMask[playerToIndex(turn)].getMask(numIndex) & ptypeTable.getMaskLow(ptype);
    assert(ownMochigoma!=0 || (std::cout << *this << std::endl, 0));
    int numLow=bsf(ownMochigoma);
    int num=numLow|(numIndex<<5);
    Piece p=newPiece(turn,ptype,num,to);
    setBoard(to,p);
    setPieceOf(num,p);
    offBoardMask[playerToIndex(turn)].xorMask(numIndex,1<<numLow);
    onBoardMask[playerToIndex(turn)].xorMask(numIndex,1<<numLow);
    if(ptype==PAWN)
      setPos(pawnMask[playerToIndex(turn)],to);
  }
  
  template<typename Xmask>
    inline void SimpleState<Xmask>::undoPutMove(Position to,Ptype ptype){
    Piece p=getPieceAt(to);
    int num=getNum(p);
    
    int numIndex=num>>5;
    int numLow=num&31;
    
    offBoardMask[playerToIndex(turn)].xorMask(numIndex,1<<numLow);
    onBoardMask[playerToIndex(turn)].xorMask(numIndex,1<<numLow);
    setBoard(to,PIECE_EMPTY);
    if(ptype==PAWN)
      clearPos(pawnMask[playerToIndex(turn)],to);
  }
  
  template<typename Xmask>
    inline void SimpleState<Xmask>::doCaptureMove(Position from, Position to, Piece p1,int promoteMask){
    Ptype capturePtype=getPtype(p1);
    if(capturePtype==PAWN)
      clearPos(pawnMask[playerToIndex(alt(turn))],to);
    int num1=getNum(p1);
    int num1Index=numToIndex(num1);
    int num1Mask=numToMask(num1);
    onBoardMask[playerToIndex(alt(turn))].xorMask(num1Index,num1Mask);
    offBoardMask[playerToIndex(turn)].xorMask(num1Index,num1Mask);
    Piece p0=getPieceAt(from);
    Piece newPiece=promoteWithMask(p0,promoteMask);
    newPiece+=(to-from);
    int num0=getNum(p0);
    setBoard(from,PIECE_EMPTY);
    setPieceOf(num0,newPiece);
    setBoard(to,newPiece);
  }
  
  template<typename Xmask>
    inline void SimpleState<Xmask>::undoCaptureMove(Position from, Position to, Ptype capturePtype,int promoteMask){
    if(capturePtype==PAWN)
      setPos(pawnMask[playerToIndex(alt(turn))],to);
    int numIndex=ptypeTable.getIndex(capturePtype);
    unsigned int ownMochigoma=
      offBoardMask[playerToIndex(turn)].getMask(numIndex) & ptypeTable.getMaskLow(capturePtype);
    assert(ownMochigoma!=0);
    int numLow=bsf(ownMochigoma);
    int num1=numLow|(numIndex<<5);
    int numMask=1<<numLow;
    Piece p1=newPiece(alt(turn),capturePtype,num1,to);
    offBoardMask[playerToIndex(turn)].xorMask(numIndex,numMask);
    onBoardMask[playerToIndex(alt(turn))].xorMask(numIndex,numMask);
    Piece p0=getPieceAt(to);
    Piece oldPiece=unpromoteWithMask(p0,promoteMask);
    oldPiece+=(from-to);
    int num0=getNum(p0);
    setBoard(from,oldPiece);
    setPieceOf(num0,oldPiece);
    setBoard(to,p1);
    setPieceOf(num1,p1);
  }
  
#if 0
  // effect
  
  // NullEffectでどこまでいけるか?
  // Number baseでやってみる．
  template<typename Xmask>
    template<Player P>
    bool SimpleState<Xmask>::hasEffectPos(Position pos){
    // short
    int onMask0=onBoardMask[playerToIndex(P)].getMask(0);
    while(onMask0){
      int num=bsf(onMask0);
      onMask0 ^= (1<<num);
      Piece p=getPieceOf(num);
      Position pos1=getPosition(p);
      if(hasEffect(ptypeTable.getEffect(getPtypeO(p),pos-pos1)))
	return true;
    }
    
    // long
    int onMask1=onBoardMask[playerToIndex(P)].getMask(1);
    while(onMask1){
      int num=bsf(onMask1);
      onMask1 ^= (1<<num);
      Piece p=getPieceOf(num+32);
      Position pos1=getPosition(p);
      EffectContent effect=ptypeTable.getEffect(getPtypeO(p),pos-pos1);
      if(hasEffect(effect)){
	if(directEffect(effect)) return true;
	else{
	  Offset offset=effectOffset(effect);
	  Position pos2=pos1+offset;
	  do{
	    if(!isEmpty(getPieceAt(pos2))) goto retry;
	    pos2+=offset;
	  } while(pos2!=pos);
	  return true;
	}
      }
    retry:;
    }
    return false;
  }
  
  template<typename Xmask>
    bool SimpleState<Xmask>::hasEffectBy(Player pl,Position pos){
    if(pl==BLACK)
      return hasEffectPos<BLACK>(pos);
    else
      return hasEffectPos<WHITE>(pos);
  }
#endif
  
#if 0
  // NullEffectでどこまでいけるか?
  // Number baseでやってみる．
  template<typename Xmask>
    template<Player P>
    bool SimpleState<Xmask>::hasEffectPosBoard(Position pos){
    unsigned int shortMask=0;
    for(int i=0;i<=SHORT_DIRECTION_MAX;i++){
      Direction dir=static_cast<Direction>(i);
      Position pos1=pos-static_cast<Offset>(DirectionTable::getOffset(dir)*PlayerTraits<P>::offsetMul);
      PtypeO ptypeo=getPtypeO(getPieceAt(pos1));
      shortMask|=ptypeTable.getShortMoveMask(P,ptypeo,dir);
    }
    if(shortMask!=0) return true;
    int onMask1=onBoardMask[playerToIndex(P)].getMask(1);
    while(onMask1){
      int num=bsf(onMask1);
      onMask1 ^= (1<<num);
      Piece p=getPieceOf(num+32);
      Position pos1=getPosition(p);
      EffectContent effect=ptypeTable.getEffectNotLongU(getPtypeO(p),pos-pos1);
      if(hasEffect(effect)){
	Offset offset=effectOffset(effect);
	Position pos2=pos1+offset;
	do{
	  if(!isEmpty(getPieceAt(pos2))) goto retry;
	  pos2+=offset;
	} while(pos2!=pos);
	return true;
      }
    retry:;
    }
    return false;
  }
  
  template<typename Xmask>
    bool SimpleState<Xmask>::hasEffectByBoard(Player pl,Position pos){
    if(pl==BLACK)
      return hasEffectPosBoard<BLACK>(pos);
    else
      return hasEffectPosBoard<WHITE>(pos);
  }
  
#endif  
  
  
  
  typedef SimpleState<BitXmask> BitSimpleState;
}
#endif /* _STATE_H */
