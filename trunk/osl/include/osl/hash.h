#ifndef _HASH_H
#define _HASH_H

#include "osl/hashKey.h"
#include "osl/board.h"
#include "osl/ptype.h"
#include "osl/piece.h"
#include "osl/move.h"
#include "osl/carray2d.h"
#include "osl/doUndoMoveLock.h"

namespace osl
{
  template <class State>  struct ApplyDoUndoSimpleMove;
  template <class State>  struct ApplyDoUndoCaptureMove;
  template <class State>  struct ApplyDoUndoDropMove;
  template <class State>  struct DoUndoMoveLockSimple;
  template <class State>  struct DoUndoMoveLockCapture;
  template <class State>  struct DoUndoMoveLockDrop;

  template<class State>
  class HashState : public State
  {
  public:
    /** 継承したクラスから hash を実装した先祖を取り出すために使用する */
    typedef HashState hash_state_t;
  private:
    HashKey hash;
    friend bool operator==(const HashState& s1,
			   const HashState& s2){
      if(s1.hash != s2.hash) return false;
      // assertを入れたいが
      return true;
    }
    friend class ApplyDoUndoSimpleMove<HashState>;
    friend class ApplyDoUndoCaptureMove<HashState>;
    friend class ApplyDoUndoDropMove<HashState>;
    friend class DoUndoMoveLockSimple<HashState>;
    friend class DoUndoMoveLockCapture<HashState>;
    friend class DoUndoMoveLockDrop<HashState>;
  public:
    typedef HashKey HashType;
    typedef State base_t;
    
    explicit HashState(State const& state) :State(state){
      hash=HashKey::calcHash(*this);
    }
    virtual ~HashState(){}
  private:
    PtypeO modifyHashSimpleMove(Position from, Position to, int promoteMask) {
      PtypeO ptypeo=getPtypeO(getPieceAt(from));
      PtypeO newPtypeo=promoteWithMask(ptypeo,promoteMask);
      hashGenTable.subHashKey(hash,from,ptypeo);
      hashGenTable.addHashKey(hash,to,newPtypeo);
      hash.xorPlayer();
      return newPtypeo;
    }
    void modifyHashDropMove(Position to,Ptype ptype){
      const Player p=getTurn();
      hashGenTable.subHashKey(hash,OFFBOARD,newPtypeO(p,ptype));
      hashGenTable.addHashKey(hash,to,newPtypeO(p,ptype));
      hash.xorPlayer();
    }
    void modifyHashCaptureMove(Position from, Position to, Piece p1,int promoteMask){
      Ptype capturePtype=getPtype(p1);
      Piece p0=getPieceAt(from);
      Piece newPiece=promoteWithMask(p0,promoteMask);
      const Player p=getTurn();
      // 取った駒
      hashGenTable.subHashKey(hash,to,newPtypeO(alt(p),capturePtype));
      hashGenTable.addHashKey(hash,OFFBOARD,newPtypeO(p,unpromote(capturePtype)));
      // 移動した駒
      hashGenTable.subHashKey(hash,from,getPtypeO(p0));
      hashGenTable.addHashKey(hash,to,getPtypeO(newPiece));
      hash.xorPlayer();
    }
  public:
    // move methods
    void doSimpleMove(Position from, Position to, int promoteMask);
    void undoSimpleMove(Position from, Position to, int promoteMask);
    void doDropMove(Position to,Ptype ptype);
    void undoDropMove(Position to,Ptype ptype);
    void doCaptureMove(Position from, Position to, Piece p1,int promoteMask);
    void undoCaptureMove(Position from, Position to, Ptype capturePtype,int promoteMask);
    void doMove(Move move);
    void undoMove(Move move);
    HashKey const& getHash() const{ return hash;}
    bool isConsistent(bool showError=true) const;
    void print(std::ostream&) const;
  };

  // doUndoMoves
  /**
   * default 版に比べて hash の再計算をサボっている 
   */
  template <typename Base>
  struct ApplyDoUndoSimpleMove<HashState<Base> >
  {
    typedef HashState<Base> state_t;
    template <typename F>
    static void doUndoSimpleMove(state_t& s,
				 Position from, Position to, int promoteMask,F func)
    {
      HashKey oldHash = s.hash;
      s.modifyHashSimpleMove(from, to, promoteMask);
      ApplyDoUndoSimpleMove<Base>::template doUndoSimpleMove<F>
	(s,from,to,promoteMask,func);
      s.hash = oldHash;
    }
  };
  
  template <class Base>
  struct ApplyDoUndoDropMove<HashState<Base> >
  {
    typedef HashState<Base> state_t;
    template <typename F>
    static void doUndoDropMove(state_t& s,
			      Position to, Ptype ptype,F func)
    {
      HashKey oldHash = s.hash;
      s.modifyHashDropMove(to,ptype);
      ApplyDoUndoDropMove<Base>::template doUndoDropMove<F>
	(s,to,ptype,func);
      s.hash = oldHash;
    }
  };

  template <class Base>
  struct ApplyDoUndoCaptureMove<HashState<Base> >
  {
    typedef HashState<Base> state_t;
    template <typename F>
    static void doUndoCaptureMove(state_t& s, Position from, Position to, 
				  Piece target, int promoteMask, F func)
    {
      HashKey oldHash = s.hash;
      s.modifyHashCaptureMove(from, to, target, promoteMask);
      ApplyDoUndoCaptureMove<Base>::template doUndoCaptureMove<F>
	(s, from, to, target, promoteMask, func);
      s.hash = oldHash;
    }
  };

  template <class BaseState>
  class DoUndoMoveLockSimple<HashState<BaseState> >
    : public DoUndoMoveLockCleanUp
  {
    typedef HashState<BaseState> state_t;
    state_t& state;
    HashKey oldHash;
    typedef DoUndoMoveLockSimple<BaseState> baselock_t;
    boost::scoped_ptr<baselock_t> baselock;
  public:
    DoUndoMoveLockSimple(state_t& s, 
			 Position from, Position to, int promoteMask);
    ~DoUndoMoveLockSimple();
  };

  template <class BaseState>
  class DoUndoMoveLockDrop<HashState<BaseState> >
    : public DoUndoMoveLockCleanUp
  {
    typedef HashState<BaseState> state_t;
    state_t& state;
    HashKey oldHash;
    typedef DoUndoMoveLockDrop<BaseState> baselock_t;
    boost::scoped_ptr<baselock_t> baselock;
  public:
    DoUndoMoveLockDrop(state_t& s, Position to, Ptype ptype);
    ~DoUndoMoveLockDrop();
  };
  template <class BaseState>
  class DoUndoMoveLockCapture<HashState<BaseState> >
    : public DoUndoMoveLockCleanUp
  {
    typedef HashState<BaseState> state_t;
    state_t& state;
    HashKey oldHash;
    typedef DoUndoMoveLockCapture<BaseState> baselock_t;
    boost::scoped_ptr<baselock_t> baselock;
  public:
    DoUndoMoveLockCapture(state_t& s, Position from, Position to, Piece target,
			  int promoteMask);
    ~DoUndoMoveLockCapture();
  };
} // namespace osl

#endif /* _HASH_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
