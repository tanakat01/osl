#ifndef _STATE_H
#define _STATE_H
#include "direction.h"
#include "board.h"
#include "ptype.h"
#include "piece.h"
#include "move.h"
#include "player.h"
#include "loki.h"
#include "handicap.h"
#include <iosfwd>
// Note: no-inline functions are moved into state.tcc

namespace osl{
  template<typename Xmask,typename Trail>
  class SimpleState;
  template<typename Xmask,typename Trail>
  std::ostream& operator<<(std::ostream& os,const SimpleState<Xmask,Trail>& state);
  template<typename Xmask,typename Trail>
  bool operator==(const SimpleState<Xmask,Trail>& st1,const SimpleState<Xmask,Trail>& st2);

  template <class State>
  struct ApplyDoUndoSimpleMove;
  template <class State>
  struct ApplyDoUndoCaptureMove;
  template <class State>
  struct ApplyDoUndoPutMove;

  template<typename Xmask,typename Trail>
  class SimpleState{
  public:
    /** 継承したクラスから 先祖を取り出すために使用する */
    typedef SimpleState simple_state_t;
  private:
    friend std::ostream& operator<< <>(std::ostream& os,const SimpleState& state);
    friend bool operator== <>(const SimpleState& st1,const SimpleState& st2);
    typedef SimpleState<Xmask,Trail> state_t;
  private:
    Player turn;
    Xmask pawnMask[2];
    PieceMask onBoardMask[2];
    PieceMask offBoardMask[2];
    PieceMask usedMask;
    Piece board[POSITION_SIZE];
    /**
     * 以前はonboard pieceのみ登録してあったが，やめる
     */
    Piece pieces[PIECE_SIZE];
    // for test
    int counter;
    
    Trail trail;
    friend class ApplyDoUndoSimpleMove<SimpleState>;
    friend class ApplyDoUndoCaptureMove<SimpleState>;
    friend class ApplyDoUndoPutMove<SimpleState>;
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
    
    /** 盤面が空の状態に初期化 */
    void init();
    /** ハンディに応じた初期状態に初期化 */
    void init(Handicap h);
    // setter getter
    Piece getPieceOf(int num) const;
    void setPieceOf(int num,Piece p){
      pieces[num]=p;
    }
    template<Player P>
    Piece getKingPiece() const{
      return getPieceOf(KingTraits<P>::index);
    }
    template<Player P>
    Position getKingPosition() const{
      return getPosition(getKingPiece<P>());
    }

    void setBoard(Position pos,Piece piece);
    bool isPawnMaskSet(Player player, int x)const {return isSet(pawnMask[playerToIndex(player)],x);}
    void clearPawn(Player pl,Position pos){
      clearPos(pawnMask[playerToIndex(pl)],pos);
    }
    void setPawn(Player pl,Position pos){
      setPos(pawnMask[playerToIndex(pl)],pos);
    }
    PieceMask& getOnBoardMaskRef(Player p) {
      return onBoardMask[playerToIndex(p)];
    }
    PieceMask& getOffBoardMaskRef(Player p) {
      return offBoardMask[playerToIndex(p)];
    }
    PieceMask& getUsedMaskRef() {return usedMask;}
    const PieceMask& getOnBoardMask(Player p) const {
      return onBoardMask[playerToIndex(p)];
    }
    const PieceMask& getOffBoardMask(Player p) const {
      return offBoardMask[playerToIndex(p)];
    }
    const PieceMask& getUsedMask() const {return usedMask;}
    bool isOnBoardNum(int num) const{
      return getOnBoardMask(BLACK).isSet(num) ||
	getOnBoardMask(WHITE).isSet(num);
    }
    bool isOffBoardNum(int num) const{
      return getOffBoardMask(BLACK).isSet(num) ||
	getOffBoardMask(WHITE).isSet(num);
    }
    void setPiece(Player player,Position pos,Ptype ptype);
    void setPieceAll(Player player);
    void setTurn(Player player);
    Player getTurn() const;
    Piece getPieceAt(Position pos) const;
    bool hasOffBoardFun(Player player,Ptype ptype) const{
      return (getOffBoardMask(player).getMask(ptypeTable.getIndex(ptype))
	      & ptypeTable.getMaskLow(ptype))!=0;
    }
    template<Player P,Ptype T>
    bool hasOffBoard(){
#if 1
      return (getOffBoardMask(P).getMask(PtypeFuns<T>::indexNum) & PtypeFuns<T>::indexMask)!=0;
#else
      return (getOffBoardMask(P).getMask(0) &  PtypeTraits<T>::indexMask) !=0;
#endif
    }
    int countOffBoard(Player pl,Ptype ptype) const{
      return countBit(getOffBoardMask(pl).getMask(ptypeTable.getIndex(ptype))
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

#if 0
    /** obsolete, user should use ApplyMove directly */
    template <typename F>
    void doUndoMove(Move move,F func){
      ApplyMove::doUndoMove(*this, move, func);
    }
#endif
    // effect
    template<Player P>
    bool hasEffectPosBoard(Position p);
    bool hasEffectByBoard(Player player,Position p);
    // 繰返し
    //
#if 0
    template<Player P,Ptype T,typename F>
    void forEachOnBoard(F & func){
      for(int num=PtypeTraits<T>::indexMin;num<PtypeTraits<T>::indexLimit;num++){
	Piece p=getPieceOf(num);
	if(onBoardBy<P>(p)){
	  func(p);
	}
      }
    }
#else
    template<Player P,Ptype T,typename F>
    void forEachOnBoard(F & func){
      int onMask=getOnBoardMask(P).getMask(PtypeFuns<T>::indexNum) & PtypeFuns<T>::indexMask;
    
      while(onMask){
	int numLow=bsf(onMask);
	onMask ^= (1<<numLow);
	int num=numLow+((PtypeFuns<T>::indexNum)<<5);
	Piece p=getPieceOf(num);
	func(p);
      }
    }
#endif
  };
  
  /** 
   * onBoardでない場合も得られることにする
   */
  template<typename Xmask, typename Trail>
  inline Piece SimpleState<Xmask,Trail>::getPieceOf(int num) const{
    //    assert(isOnBoardNum(num));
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
  inline void doMoveFun(State & state,Move move){
    assert(state.isAlmostValidMove(move) ||
	   (std::cerr << state << move << std::endl,0)
	   );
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
  inline void undoMoveFun(State & state,Move move){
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
  void SimpleState<Xmask,Trail>::doPutMove(Position to,Ptype ptype){
    int numIndex=ptypeTable.getIndex(ptype);
    unsigned int ownMochigoma=
      offBoardMask[playerToIndex(turn)].getMask(numIndex) & ptypeTable.getMaskLow(ptype);
    assert(ownMochigoma!=0 || (std::cerr << *this << std::endl, 0));
    int numLow=bsf(ownMochigoma);
    int num=numLow|(numIndex<<5);
#if 0
    Piece p=newPiece(turn,ptype,num,to);
#else
    Piece p=getPieceOf(num);
    p+=to-OFFBOARD;
#endif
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
#if 1
    p+=OFFBOARD-to;
    setPieceOf(num,p);
#endif
    
    offBoardMask[playerToIndex(turn)].xorMask(numIndex,1<<numLow);
    onBoardMask[playerToIndex(turn)].xorMask(numIndex,1<<numLow);
    setBoard(to,PIECE_EMPTY);
    if(ptype==PAWN)
      clearPos(pawnMask[playerToIndex(turn)],to);
  }
  

  template<typename Xmask, typename Trail> 
  inline bool SimpleState<Xmask,Trail>::hasEffectByBoard(Player player,Position pos){
    if(player==BLACK)
      return hasEffectPosBoard<BLACK>(pos);
    else
      return hasEffectPosBoard<WHITE>(pos);
  }

  /**
   * doUndoMove の func 中から，通常の doMove, undoMove が呼ばれると
   * 駒番号が変わって破綻する
   */

  template<typename Xmask,typename Trail>
  struct ApplyDoUndoSimpleMove<SimpleState<Xmask,Trail> >
  {
    typedef SimpleState<Xmask,Trail> state_t;
    template <class ActualState, typename F>
    static void doUndoSimpleMove(ActualState& realState, 
				 Position from, Position to, int promoteMask,F func);
  };
  
  
  template<typename Xmask,typename Trail>
  template <class ActualState, typename F>
  void ApplyDoUndoSimpleMove<SimpleState<Xmask,Trail> >::
  doUndoSimpleMove(ActualState& realState, 
		   Position from, Position to, int promoteMask,F func)
  {
#ifdef APPLY_MOVE_DEBUG
    BOOST_STATIC_ASSERT((boost::is_base_and_derived<state_t,ActualState>::value));
#endif
    state_t& s(realState);		// キャスト

    Piece oldPiece=s.getPieceAt(from);
    Piece newPiece=promoteWithMask(oldPiece,promoteMask);
    newPiece+=(to-from);
    int num=getNum(oldPiece);
    s.setPieceOf(num,newPiece);
    s.setBoard(to,newPiece);
    s.setBoard(from,PIECE_EMPTY);
    // 
    if(promoteMask!=0 && num < PtypeTraits<PAWN>::indexLimit){
      s.clearPawn(s.getTurn(),from);
      s.setTurn(alt(s.getTurn()));
      func(realState,to);
      s.setTurn(alt(s.getTurn()));
      s.setPawn(s.getTurn(),from);
    }
    else{
      s.setTurn(alt(s.getTurn()));
      func(realState,to);
      s.setTurn(alt(s.getTurn()));
    }
    // 自分自身の効きを外す
    s.setPieceOf(num,oldPiece);
    s.setBoard(from,oldPiece);
    s.setBoard(to,PIECE_EMPTY);
    // 
  }

  template<typename Xmask,typename Trail>
  struct ApplyDoUndoPutMove<SimpleState<Xmask,Trail> >
  {
    typedef SimpleState<Xmask,Trail> state_t;
    template <class ActualState, typename F>
    static void doUndoPutMove(ActualState& realState, 
			      Position to, Ptype ptype,F func);
  };
  
  template<typename Xmask,typename Trail>
  template <class ActualState, typename F>
  void ApplyDoUndoPutMove<SimpleState<Xmask,Trail> >::
  doUndoPutMove(ActualState& realState, 
		Position to, Ptype ptype,F func)
  {
  
#ifdef APPLY_MOVE_DEBUG
    BOOST_STATIC_ASSERT((boost::is_base_and_derived<state_t,ActualState>::value));
#endif
    state_t& s(realState);		// キャスト

    int numIndex=ptypeTable.getIndex(ptype);
    unsigned int ownMochigoma=
      s.getOffBoardMask(s.getTurn()).getMask(numIndex) & ptypeTable.getMaskLow(ptype);
    assert(ownMochigoma!=0 || (std::cerr << s << std::endl, 0));
    int numLow=bsf(ownMochigoma);
    int num=numLow|(numIndex<<5);
#if 0
    Piece p=newPiece(s.getTurn(),ptype,num,to);
#else
    Piece oldPiece=s.getPieceOf(num);
    Piece p=oldPiece;
    p+=to-OFFBOARD;
#endif

    s.setPieceOf(num,p);
    s.setBoard(to,p);
    s.getOffBoardMaskRef(s.getTurn()).xorMask(numIndex,1<<numLow);
    s.getOnBoardMaskRef(s.getTurn()).xorMask(numIndex,1<<numLow);
    if(ptype==PAWN){
      s.setPawn(s.getTurn(),to);
      s.setTurn(alt(s.getTurn()));
      func(realState,to);
      s.setTurn(alt(s.getTurn()));
      s.clearPawn(s.getTurn(),to);
    }
    else{
      s.setTurn(alt(s.getTurn()));
      func(realState,to);
      s.setTurn(alt(s.getTurn()));
    }
    s.getOffBoardMaskRef(s.getTurn()).xorMask(numIndex,1<<numLow);
    s.getOnBoardMaskRef(s.getTurn()).xorMask(numIndex,1<<numLow);
    s.setBoard(to,PIECE_EMPTY);
#if 1
    s.setPieceOf(num,oldPiece);
#endif
  }

  template<typename Xmask,typename Trail>
  struct ApplyDoUndoCaptureMove<SimpleState<Xmask,Trail> >
  {
    typedef SimpleState<Xmask,Trail> state_t;
    template <class ActualState, typename F>
    static void doUndoCaptureMove(ActualState& realState,
				  Position from,Position to, Piece p1, int promoteMask,F func);
  };
  
  template<typename Xmask,typename Trail>
  template <class ActualState, typename F>
  void ApplyDoUndoCaptureMove<SimpleState<Xmask,Trail> >::
  doUndoCaptureMove(ActualState& realState,
		    Position from,Position to, Piece p1, int promoteMask,F func)
  {
#ifdef APPLY_MOVE_DEBUG
    BOOST_STATIC_ASSERT((boost::is_base_and_derived<state_t,ActualState>::value));
#endif
    state_t& s(realState);		// キャスト

    Ptype capturePtype=getPtype(p1);
    int num1=getNum(p1);
    int num1Index=numToIndex(num1);
    int num1Mask=numToMask(num1);
    s.getOnBoardMaskRef(alt(s.getTurn())).xorMask(num1Index,num1Mask);
    s.getOffBoardMaskRef(s.getTurn()).xorMask(num1Index,num1Mask);
    Piece oldPiece=s.getPieceAt(from);
    Piece newPiece=promoteWithMask(oldPiece,promoteMask);
    newPiece+=(to-from);
    int num0=getNum(oldPiece);
    s.setPieceOf(num0,newPiece);
#if 1
    s.setPieceOf(num1,captured(p1));
#endif
    s.setBoard(to,newPiece);
    s.setBoard(from,PIECE_EMPTY);

    s.setTurn(alt(s.getTurn()));
    if(capturePtype==PAWN){
      s.clearPawn(s.getTurn(),to);
      if(promoteMask!=0 && num0<PtypeTraits<PAWN>::indexLimit){
	s.clearPawn(alt(s.getTurn()),from);
	func(realState,to);
	s.setPawn(alt(s.getTurn()),from);
      }
      else{
	func(realState,to);
      }
      s.setPawn(s.getTurn(),to);
    }
    else if(promoteMask!=0 && num0<PtypeTraits<PAWN>::indexLimit){
      s.clearPawn(alt(s.getTurn()),from);
      func(realState,to);
      s.setPawn(alt(s.getTurn()),from);
    }
    else{
      func(realState,to);
    }
    s.setTurn(alt(s.getTurn()));

    s.getOffBoardMaskRef(s.getTurn()).xorMask(num1Index,num1Mask);
    s.getOnBoardMaskRef(alt(s.getTurn())).xorMask(num1Index,num1Mask);
    s.setPieceOf(num0,oldPiece);
    s.setPieceOf(num1,p1);
    s.setBoard(from,oldPiece);
    s.setBoard(to,p1);
  }

}
#endif /* _STATE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
