#ifndef _STATE_H
#define _STATE_H
#include "direction.h"
#include "board.h"
#include "ptype.h"
#include "piece.h"
#include "move.h"
#include "player.h"
#include "loki.h"
#include "trail.h"
#include "handicap.h"
#include <iostream>
namespace osl{
#if 1
  template<typename Xmask,typename Trail>
  class SimpleState;
  template<typename Xmask,typename Trail>
  std::ostream& operator<<(std::ostream& os,const SimpleState<Xmask,Trail>& state);
#endif
  template<typename Xmask,typename Trail>
  class SimpleState{
    friend /* inline */ std::ostream& operator<< <>(std::ostream& os,const SimpleState& state);
  private:
    friend inline bool operator==(const SimpleState& st1,const SimpleState& st2){
      assert(st1.isConsistent(false));
      assert(st2.isConsistent(false));
      if(st1.turn!=st2.turn) return false;
      if(st1.pawnMask[0]!=st2.pawnMask[0]) return false;
      if(st1.pawnMask[1]!=st2.pawnMask[1]) return false;
      for(int y=1;y<=9;y++)
	for(int x=9;x>0;x--){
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
    
    Trail trail;
  public:
    typedef typename Trail::ptr TrailPtr;
    TrailPtr getPtr() const{return trail.getPtr();}
    void unwind(TrailPtr ptr){ trail.unwind(ptr); }
    
    // 生成に関するもの
    explicit SimpleState();
    explicit SimpleState(Handicap h);
    template<typename OtherXmask,typename OtherTrail>
    explicit SimpleState<Xmask,Trail>(const SimpleState<OtherXmask,OtherTrail>& otherstate);
    // public継承させるには，virtual destructorを定義する．
    virtual ~SimpleState();
    
    // 盤面が空の状態に初期化
    void init();
    // ハンディに応じた初期状態に初期化
    void init(Handicap h);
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
    bool isOnBoardNum(int num) const{
      return getOnBoardMask(0).isSet(num) ||
	getOnBoardMask(1).isSet(num);
    }
    bool isOffBoardNum(int num) const{
      return getOffBoardMask(0).isSet(num) ||
	getOffBoardMask(1).isSet(num);
    }
    void setPiece(Player player,Position pos,Ptype ptype);
    void setPieceAll(Player player);
    void setTurn(Player player);
    Player getTurn() const;
    Piece getPieceAt(Position pos) const;
    bool hasOffBoardFun(Player pl,Ptype ptype) const{
      return (getOffBoardMask(playerToIndex(pl)).getMask(ptypeTable.getIndex(ptype))
	      & ptypeTable.getMaskLow(ptype))!=0;
    }
    template<Player P,Ptype T>
    bool hasOffBoard(){
#if 1
      return (getOffBoardMask(playerToIndex(P)).getMask(PtypeFuns<T>::indexNum) & PtypeFuns<T>::indexMask)!=0;
#else
      return (getOffBoardMask(playerToIndex(P)).getMask(0) &  PtypeTraits<T>::indexMask) !=0;
#endif
    }
    int countOffBoard(Player pl,Ptype ptype) const{
      return countBit(getOffBoardMask(playerToIndex(pl)).getMask(ptypeTable.getIndex(ptype))
		      & ptypeTable.getMaskLow(ptype));
    }
    
    void incCounter(){counter++;}
    // check
    bool isConsistent(bool showError=true) const;
    bool isAlmostValidMove(Move move,bool showError=true) const;
    bool isValidMove(Move move,bool showError=true) const;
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
    // effect
    template<Player P>
    bool hasEffectPosBoard(Position p);
    bool hasEffectByBoard(Player player,Position p);
  };
  
  // 生成
  
  template<typename Xmask, typename Trail>
  /* inline */ SimpleState<Xmask,Trail>::SimpleState(){
    init();
  }
  
  template<typename Xmask, typename Trail>
  /* inline */ SimpleState<Xmask,Trail>::SimpleState(Handicap h){
    init(h);
  }
  
  template<typename Xmask, typename Trail>
  template<typename OtherXmask,typename OtherTrail>
  /* inline */ SimpleState<Xmask,Trail>::SimpleState(const SimpleState<OtherXmask,OtherTrail>& state){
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
  
  template<typename Xmask, typename Trail>
  /* inline */ void SimpleState<Xmask,Trail>::init(){
    turn=BLACK;
    for(int ipos=0;ipos<POSITION_SIZE;ipos++){
      setBoard(static_cast<Position>(ipos),PIECE_EDGE);
    }
    for(int y=1;y<=9;y++)
      for(int x=9;x>0;x--){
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
  
  template<typename Xmask, typename Trail>
  /* inline */ void SimpleState<Xmask,Trail>::init(Handicap h){
    init();
    // 歩
    for(int x=9;x>0;x--){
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
  }
  
  template<typename Xmask, typename Trail>
  SimpleState<Xmask,Trail>::~SimpleState(){}
  
  // setter getter
  
  template<typename Xmask, typename Trail>
  inline Piece SimpleState<Xmask,Trail>::getPieceOf(int num) const{
    return pieces[num];
  }
  
  template<typename Xmask, typename Trail>
  inline void SimpleState<Xmask,Trail>::setBoard(Position pos,Piece piece){
    board[static_cast<int>(pos)]=piece;
  }
  
  template<typename Xmask, typename Trail>
  inline void SimpleState<Xmask,Trail>::setTurn(Player player){
    turn=player;
  }
  template<typename Xmask, typename Trail>
  inline Player SimpleState<Xmask,Trail>::getTurn() const{
    return turn;
  }
  template<typename Xmask, typename Trail>
  inline Piece SimpleState<Xmask,Trail>::getPieceAt(Position pos) const{
    return board[static_cast<int>(pos)];
  }
  
  template<typename Xmask, typename Trail>
  inline void SimpleState<Xmask,Trail>::setPiece(Player player,Position pos,Ptype ptype){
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
  
  template<typename Xmask, typename Trail>
  inline void SimpleState<Xmask,Trail>::setPieceAll(Player player){
    for(int num=0;num<40;num++){
      if(!usedMask.isSet(num)){
	offBoardMask[playerToIndex(player)].setNum(num);
      }
    }
  }
  
  // check
  
  template<typename Xmask, typename Trail>
  /* inline */ bool SimpleState<Xmask,Trail>::isConsistent(bool showError) const{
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
	{
	  Xmask pawnMask1[2];
	  clearAll(pawnMask1[0]);
	  clearAll(pawnMask1[1]);
	  for(int num=PtypeTraits<PAWN>::indexMin;
	      num<PtypeTraits<PAWN>::indexLimit;num++){
	    if(getOnBoardMask(0).isSet(num) || getOnBoardMask(1).isSet(num)){
	      Piece p=getPieceOf(num);
	      if(!isPromoted(p)){
		setPos(pawnMask1[playerToIndex(getOwner(p))],
		       getPosition(p));
	      }
	    }
	  }
	  if(pawnMask[0]!=pawnMask1[0] ||
	     pawnMask[1]!=pawnMask1[1]){
	    if(showError) std::cout << pawnMask[0] << "!=" << pawnMask1[0] <<
			    " || " <<  pawnMask[1] << "!=" << pawnMask1[1] <<
			    std::endl;
	    return false;
	  }
	}
	// blackMask;
      }
    }
    return true;
  }
  
  // Killer move 等が合法手かどうか
  // 王手は考えない
  template<typename Xmask, typename Trail>
  inline bool SimpleState<Xmask,Trail>::isAlmostValidMove(Move move,bool showError) const{
    assert(getTurn() == getPlayer(move) ||
	   (std::cout << *this << move << std::endl,0));
    Position from=getFrom(move);
    Position to=getTo(move);
    Piece toPiece=getPieceAt(to);
    Ptype ptype=getPtype(move);
    if(from==OFFBOARD){ // 打つ手
      // ターゲットが空白か
      if(!isEmpty(toPiece)){
	if(showError) std::cout << "put on to piece : " << move << std::endl;
	return false;
      }
      // そもそもその駒を持っているか?
      if(!hasOffBoardFun(turn,ptype)){
	if(showError) std::cout << turn << " don't have : " << ptype << std::endl;
	return false;
      }
      // 二歩のチェック
      if(ptype==PAWN && isPawnMaskSet(playerToIndex(turn),getX(to))){
	if(showError) std::cout << " Double Pawn : " << move << std::endl;
	return false;
      }
      // 動けない場所ではないか?
      if(!canPutTo(turn,ptype,to)){
	if(showError) std::cout << " cant'put to : " << move << std::endl;
	return false;
      }
    }
    else{
      // fromにあるのがその駒か
      Piece fromPiece=getPieceAt(from);
      if(isEmpty(fromPiece) || getOwner(fromPiece)!=getTurn() ||
	 getPtype(checkPromote(fromPiece,isPromote(move)))!=getPtype(move)){
	if(showError) std::cout << " No such piece  : " << move << std::endl;
	return false;
      }
      // toにあるのが，相手の駒か空白か?
      if(!isEmpty(toPiece) && getOwner(toPiece)==turn){
	if(showError) std::cout << " No move on  : " << move << std::endl;
	return false;
      }
      // その offsetの動きがptypeに関してvalidか?
      if(ptypeTable.getEffect(getPtypeO(fromPiece),to-from)!=directEffectVal){
	Offset o=effectOffset(ptypeTable.getEffect(getPtypeO(fromPiece),to-from));
	if(o==0){
	  if(showError){
	    std::cout << " No such move : " << move << std::endl;
	  }
	  return false;
	}
	// 離れた動きの時に間が全部空いているか?
	for(Position p=from+o;p!=to;p+=o){
	  if(!isEmpty(getPieceAt(p))){
	    if(showError) std::cout << " Not space to move : " << move << std::endl;
	    return false;
	  }
	}
      }
      // capturePtypeが一致しているか?
      if(getPtype(toPiece)!=getCapturePtype(move)){
	if(showError) std::cout << " Not such capture : " << move << std::endl;
	return false;
      }
      // promoteしている時にpromote可能か
      if(isPromoted(fromPiece) && isPromote(move)){
	if(showError) std::cout << " can't promote promoted piece : " << move << std::endl;
	return false;
      }
      
      // promoteしていない時に強制promoteでないか?
      if(!isPromoted(fromPiece) && (ptype!=KING && !canPutTo(turn,getPtype(fromPiece),to)) && !isPromote(move)){
	if(showError) std::cout << " must promote to this position : " << move << std::endl;
	return false;
      }
    }
    return true;
  }
  // 合法手かどうか
  // 千日手，打ち歩詰めかどうかはチェックせず
  // 直後に王が取られる手かどうかはチェックせず
  template<typename Xmask, typename Trail>
  inline bool SimpleState<Xmask,Trail>::isValidMove(Move move,bool showError) const{
    // 手番が一致しているかどうか
    if(getTurn() != getPlayer(move)){
      if(showError) std::cout << "invalid player move : " << move << std::endl;
      return false;
    }
    if(!isAlmostValidMove(move,showError)) return false;
    SimpleState<Xmask,Trail> state1(*this);
    state1.doMove(move);
    // 玉が取られる
    {
      int num=PtypeTraits<KING>::indexMin+playerToIndex(alt(state1.getTurn()));
      Position pos=getPosition(state1.getPieceOf(num));
      if(state1.hasEffectByBoard(state1.getTurn(),pos)){
	if(showError) std::cout << " King can be captured : " << move << std::endl;
	return false;
      }
    }
    return true;
  }
  
  // moveによるstateを変化させるメソッド群
  // 別ファイルに移した方がよいかも
  template<typename Xmask, typename Trail>
  template <class T,class F>
  inline  T SimpleState<Xmask,Trail>::doUndoSimpleMove(F func,Position from, Position to, int promoteMask){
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
  
  
  template<typename Xmask, typename Trail>
  template <class T,class F>
  inline T SimpleState<Xmask,Trail>::doUndoPutMove(F func,Position to, Ptype ptype){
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
  template<typename Xmask, typename Trail>
  template <class T,class F>
  inline T SimpleState<Xmask,Trail>::doUndoCaptureMove(F func,Position from, Position to, Piece p1,int promoteMask){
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
  
  template<typename Xmask, typename Trail>
  template <class T,class F>
  inline T SimpleState<Xmask,Trail>::doUndoMove(F func,Move move){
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
  template<typename Xmask, typename Trail>
  inline void SimpleState<Xmask,Trail>::doSimpleMove(Position from, Position to, int promoteMask){
    Piece p0=getPieceAt(from);
    Piece newPiece=promoteWithMask(p0,promoteMask);
    newPiece+=(to-from);
    int num0=getNum(p0);
    trail.push(&board[from]);
    setBoard(from,PIECE_EMPTY);
    trail.push(&board[to]);
    setBoard(to,newPiece);
    trail.push(&pieces[num0]);
    setPieceOf(num0,newPiece);
    if(promoteMask!=0 && num0<PtypeTraits<PAWN>::indexLimit){
      trail.push(addr(pawnMask[playerToIndex(turn)],from));
      clearPos(pawnMask[playerToIndex(turn)],from);
    }
  }
  template<typename Xmask, typename Trail>
  inline void SimpleState<Xmask,Trail>::undoSimpleMove(Position from, Position to, int promoteMask){
    Piece p0=getPieceAt(to);
    Piece oldPiece=unpromoteWithMask(p0,promoteMask);
    oldPiece+=(from-to);
    int num0=getNum(p0);
    setBoard(from,oldPiece);
    setBoard(to,PIECE_EMPTY);
    setPieceOf(num0,oldPiece);
    if(promoteMask!=0 && num0<PtypeTraits<PAWN>::indexLimit){
      setPos(pawnMask[playerToIndex(turn)],from);
    }
  }
  
  template<typename State>
  void doMoveFun(State & state,Move move){
    Position from=getFrom(move);
    Position to=getTo(move);
    if(from==OFFBOARD){
      state.doPutMove(to,getPtype(move));
    }
    else{
      Piece p1=state.getPieceAt(to);
      if(p1 != PIECE_EMPTY){
	state.doCaptureMove(from,to,p1,getPromoteMask(move));
      }
      else{
	state.doSimpleMove(from,to,getPromoteMask(move));
      }
    }
    state.setTurn(alt(state.getTurn()));
  }
  template<typename Xmask, typename Trail>
  inline void SimpleState<Xmask,Trail>::doMove(Move move){
    doMoveFun(*this,move);
  }
  
  template<typename State>
  void undoMoveFun(State & state,Move move){
    state.setTurn(alt(state.getTurn()));
    Position from=getFrom(move);
    Position to=getTo(move);
    if(from==OFFBOARD){
      state.undoPutMove(to,getPtype(move));
    }
    else{
      Ptype capturePtype=getCapturePtype(move);
      if(capturePtype!=PTYPE_EMPTY){
	state.undoCaptureMove(from,to,capturePtype,getPromoteMask(move));
      }
      else{
	state.undoSimpleMove(from,to,getPromoteMask(move));
      }
    }
  }
  
  template<typename Xmask, typename Trail>
  inline void SimpleState<Xmask,Trail>::undoMove(Move move){
    undoMoveFun(*this,move);
  }
  
  template<typename Xmask, typename Trail>
  inline void SimpleState<Xmask,Trail>::doPutMove(Position to,Ptype ptype){
    int numIndex=ptypeTable.getIndex(ptype);
    unsigned int ownMochigoma=
      offBoardMask[playerToIndex(turn)].getMask(numIndex) & ptypeTable.getMaskLow(ptype);
    assert(ownMochigoma!=0 || (std::cout << *this << std::endl, 0));
    int numLow=bsf(ownMochigoma);
    int num=numLow|(numIndex<<5);
    Piece p=newPiece(turn,ptype,num,to);
    trail.push(&board[to]);
    setBoard(to,p);
    trail.push(&pieces[num]);
    setPieceOf(num,p);
    trail.push(&offBoardMask[playerToIndex(turn)].mask[numIndex]);
    offBoardMask[playerToIndex(turn)].xorMask(numIndex,1<<numLow);
    trail.push(&onBoardMask[playerToIndex(turn)].mask[numIndex]);
    onBoardMask[playerToIndex(turn)].xorMask(numIndex,1<<numLow);
    if(ptype==PAWN){
      trail.push(addr(pawnMask[playerToIndex(turn)],to));
      setPos(pawnMask[playerToIndex(turn)],to);
    }
  }
  
  template<typename Xmask, typename Trail>
  inline void SimpleState<Xmask,Trail>::undoPutMove(Position to,Ptype ptype){
    Piece p=getPieceAt(to);
    int num=getNum(p);
    
    int numIndex=numToIndex(num);
    int numLow=numToOffset(num);
    
    offBoardMask[playerToIndex(turn)].xorMask(numIndex,1<<numLow);
    onBoardMask[playerToIndex(turn)].xorMask(numIndex,1<<numLow);
    setBoard(to,PIECE_EMPTY);
    if(ptype==PAWN)
      clearPos(pawnMask[playerToIndex(turn)],to);
  }
  
  template<typename Xmask, typename Trail>
  inline void SimpleState<Xmask,Trail>::doCaptureMove(Position from, Position to, Piece p1,int promoteMask){
    Ptype capturePtype=getPtype(p1);
    if(capturePtype==PAWN){
      trail.push(addr(pawnMask[playerToIndex(alt(turn))],to));
      clearPos(pawnMask[playerToIndex(alt(turn))],to);
    }
    int num1=getNum(p1);
    int num1Index=numToIndex(num1);
    int num1Mask=numToMask(num1);
    trail.push(&onBoardMask[playerToIndex(alt(turn))].mask[num1Index]);
    onBoardMask[playerToIndex(alt(turn))].xorMask(num1Index,num1Mask);
    trail.push(&offBoardMask[playerToIndex(turn)].mask[num1Index]);
    offBoardMask[playerToIndex(turn)].xorMask(num1Index,num1Mask);
    Piece p0=getPieceAt(from);
    Piece newPiece=promoteWithMask(p0,promoteMask);
    newPiece+=(to-from);
    int num0=getNum(p0);
    trail.push(&board[from]);
    setBoard(from,PIECE_EMPTY);
    trail.push(&pieces[num0]);
    setPieceOf(num0,newPiece);
    trail.push(&board[to]);
    setBoard(to,newPiece);
    if(promoteMask!=0 && num0<PtypeTraits<PAWN>::indexLimit){
      trail.push(addr(pawnMask[playerToIndex(turn)],from));
      clearPos(pawnMask[playerToIndex(turn)],from);
    }
  }
  
  template<typename Xmask, typename Trail> 
  inline void SimpleState<Xmask,Trail>::undoCaptureMove(Position from, Position to, Ptype capturePtype,int promoteMask){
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
    if(promoteMask!=0 && num0<PtypeTraits<PAWN>::indexLimit){
      setPos(pawnMask[playerToIndex(turn)],from);
    }
  }
  
  
  // effect
  template<typename Xmask, typename Trail> 
  template<Player P>
  bool SimpleState<Xmask,Trail>::hasEffectPosBoard(Position pos){
    unsigned int shortMask=0;
    for(int i=0;i<U;i++){
      Direction dir=static_cast<Direction>(i);
      Position pos1=pos-static_cast<Offset>(DirectionTable::getOffset(dir)*PlayerTraits<P>::offsetMul);
      PtypeO ptypeo=getPtypeO(getPieceAt(pos1));
      shortMask|=ptypeTable.getShortMoveMask(P,ptypeo,dir);
    }
    for(int i=U+1;i<=SHORT_DIRECTION_MAX;i++){
      Direction dir=static_cast<Direction>(i);
      Position pos1=pos-static_cast<Offset>(DirectionTable::getOffset(dir)*PlayerTraits<P>::offsetMul);
      PtypeO ptypeo=getPtypeO(getPieceAt(pos1));
      shortMask|=ptypeTable.getShortMoveMask(P,ptypeo,dir);
    }
    // U
    {
      Position pos1=pos-DirectionPlayerTraits<U,P>::offset;
      Piece p=getPieceAt(pos1);
      if(isEmpty(p)){
	pos1-=DirectionPlayerTraits<U,P>::offset;
	while(isEmpty(p=getPieceAt(pos1))){
	  pos1-=DirectionPlayerTraits<U,P>::offset;
	}
	PtypeO ptypeo=getPtypeO(p);
	int moveMask=ptypeTable.getMoveMask(getPtype(ptypeo))&
	  DirectionTraits<LONG_U>::mask;
	int playerMask= (~(static_cast<signed int>(ptypeo)>>31)) ^
	  PlayerTraits<P>::mask;
	shortMask|=moveMask&playerMask;
      }
      else{
	PtypeO ptypeo=getPtypeO(p);
	int moveMask=ptypeTable.getMoveMask(getPtype(ptypeo))&
	  (DirectionTraits<U>::mask|DirectionTraits<LONG_U>::mask);
	int playerMask= (~(static_cast<signed int>(ptypeo)>>31)) ^
	  PlayerTraits<P>::mask;
	shortMask|=moveMask&playerMask;
      }
    }
    if(shortMask!=0) return true;
    int onMask1=getOnBoardMask(playerToIndex(P)).getMask(1)&0xf0;
    while(onMask1){
      int num=bsf(onMask1);
      onMask1 ^= (1<<num);
      Piece p=getPieceOf(num+32);
      Position pos1=getPosition(p);
      EffectContent effect=ptypeTable.getEffectNotLongU(getPtypeO(p),pos-pos1);
      //EffectContent effect=ptypeTable.getEffect(getPtypeO(p),pos-pos1);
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
  template<typename Xmask, typename Trail> 
  bool SimpleState<Xmask,Trail>::hasEffectByBoard(Player player,Position pos){
    if(player==BLACK)
      return hasEffectPosBoard<BLACK>(pos);
    else
      return hasEffectPosBoard<WHITE>(pos);
  }

  template<typename Xmask, typename Trail> 
  /* inline */ std::ostream& operator<<(std::ostream& os,const SimpleState<Xmask,Trail>& state){
    for(int y=1;y<=9;y++){
	os << 'P' << y;  
	for(int x=9;x>0;x--){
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
  
  typedef SimpleState<BitXmask,NullTrail> BitSimpleState;
}
#endif /* _STATE_H */
