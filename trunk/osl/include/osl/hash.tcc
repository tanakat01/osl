#ifndef _HASH_TCC
#define _HASH_TCC

#include "osl/hash.h"
#include "osl/doUndoMoveLock.h"
#include <iostream>

namespace osl
{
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
			 Position from, Position to, int promoteMask)
      : state(s), oldHash(s.hash)
    {
      state.modifyHashSimpleMove(from, to, promoteMask);
      baselock.reset(new baselock_t(s, from, to, promoteMask));
    }
    ~DoUndoMoveLockSimple()
    {
      baselock.reset();
      state.hash = oldHash;
    }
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
    DoUndoMoveLockDrop(state_t& s, Position to, Ptype ptype)
      : state(s), oldHash(s.hash)
    {
      state.modifyHashDropMove(to, ptype);
      baselock.reset(new baselock_t(s, to, ptype));
    }
    ~DoUndoMoveLockDrop()
    {
      baselock.reset();
      state.hash = oldHash;
    }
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
			  int promoteMask)
      : state(s), oldHash(s.hash)
    {
      state.modifyHashCaptureMove(from, to, target, promoteMask);
      baselock.reset(new baselock_t(s, from, to, target, promoteMask));
    }
    ~DoUndoMoveLockCapture()
    {
      baselock.reset();
      state.hash = oldHash;
    }
  };
} // namespace osl

template<class State>
bool osl::HashState<State>::isConsistent(bool showError) const
{
  if (!State::isConsistent(showError)) 
    return false;
  if (hash != HashKey::calcHash(*this))
  {
    if(showError) 
      std::cerr << "hash missmatch" << std::endl;
    return false;
  }
  PieceStand blackStand;
  for (int num=0;num<40;num++)
  {
    if (getOffBoardMask(BLACK).isSet(num))
      blackStand.add(numTable.getPtype(num));
  }
  if (hash.blackStand() != blackStand)
  {
    if(showError) 
      std::cerr << "stand missmatch" << std::endl;
    return false;
  }
  return true;
}

template<class State>
void osl::HashState<State>::print(std::ostream& os) const {
  os << hash << std::endl;
  os<<static_cast<State>(*this);
}

template<class State>
void osl::HashState<State>::
doSimpleMove(Position from, Position to, int promoteMask)
{
#ifndef NDEBUG
  PtypeO newPtypeo = 
#endif
    modifyHashSimpleMove(from,to,promoteMask);
  State::doSimpleMove(from,to,promoteMask);
  assert(newPtypeo==getPtypeO(getPieceAt(to)));
}

template<class State>
void osl::HashState<State>::
undoSimpleMove(Position from, Position to, int promoteMask)
{
  PtypeO ptypeo=getPtypeO(getPieceAt(to));
  PtypeO oldPtypeo=unpromoteWithMask(ptypeo,promoteMask);
  State::undoSimpleMove(from,to,promoteMask);
  assert(oldPtypeo==getPtypeO(getPieceAt(from)));
  hashGenTable.subHashKey(hash,to,ptypeo);
  hashGenTable.addHashKey(hash,from,oldPtypeo);
  hash.xorPlayer();
}

template<class State>
void osl::HashState<State>::
doDropMove(Position to,Ptype ptype)
{
  modifyHashDropMove(to,ptype);
  State::doDropMove(to,ptype);
}
template<class State>
void osl::HashState<State>::
undoDropMove(Position to,Ptype ptype)
{
  const Player p=getTurn();
  State::undoDropMove(to,ptype);
  hashGenTable.addHashKey(hash,OFFBOARD,newPtypeO(p,ptype));
  hashGenTable.subHashKey(hash,to,newPtypeO(p,ptype));
  hash.xorPlayer();
}
template<class State>
void osl::HashState<State>::
doCaptureMove(Position from, Position to, Piece p1,int promoteMask)
{
  modifyHashCaptureMove(from,to,p1,promoteMask);
  State::doCaptureMove(from,to,p1,promoteMask);
}
template<class State>
void osl::HashState<State>::
undoCaptureMove(Position from, Position to, Ptype capturePtype,int promoteMask)
{
  Piece p0=getPieceAt(to);
  Piece oldPiece=unpromoteWithMask(p0,promoteMask);
  const Player p=getTurn();
  State::undoCaptureMove(from,to,capturePtype,promoteMask);
  // 取った駒
  hashGenTable.subHashKey(hash,OFFBOARD,newPtypeO(p,unpromote(capturePtype)));
  hashGenTable.addHashKey(hash,to,newPtypeO(alt(p),capturePtype));
  // 移動した駒
  hashGenTable.subHashKey(hash,to,getPtypeO(p0));
  hashGenTable.addHashKey(hash,from,getPtypeO(oldPiece));
  hash.xorPlayer();
}

template<class State>
void osl::HashState<State>::
doMove(Move move)
{
  doMoveFun(*this,move); 
}
template<class State>
void osl::HashState<State>::
undoMove(Move move)
{
  undoMoveFun(*this,move);  
}

template<class State> inline
bool operator!=(const osl::HashState<State>& s1, const osl::HashState<State>& s2){
  return !(s1==s2);
}

template<class State>
std::ostream& operator<<(std::ostream& os,const osl::HashState<State>& state){
  state.print(os);
  return os;
}


#endif /* _HASH_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
