#ifndef _HASH_H
#define _HASH_H

#include "osl/hashKey.h"
#include "osl/board.h"
#include "osl/ptype.h"
#include "osl/piece.h"
#include "osl/move.h"

#ifdef APPLY_MOVE_DEBUG
#  include <boost/type_traits/is_base_and_derived.hpp>
#  include <boost/static_assert.hpp>
#endif
#include <iostream>
    
namespace osl{
  class HashGenTable{
    HashKey hashKey[POSITION_SIZE][PTYPEO_SIZE];
  public:
    HashGenTable();
    void addHashKey(HashKey& hk,Position pos,PtypeO ptypeo) const{
      assert(isValid(pos) && isValid(ptypeo));
      assert((0 <= pos)&&(pos < POSITION_SIZE));
      hk+=hashKey[pos][ptypeo-PTYPEO_MIN];
    }
    void subHashKey(HashKey& hk,Position pos,PtypeO ptypeo) const{
      assert((0 <= pos)&&(pos < POSITION_SIZE));
      assert(isValid(pos) && isValid(ptypeo));
      hk-=hashKey[pos][ptypeo-PTYPEO_MIN];
    }
  };
  extern const HashGenTable hashGenTable;

  /**
   * どこに入れるのが適当かわからないのでここに入れる
   * 2003.4.29 田中
   */
  static inline HashKey newHashWithMove(HashKey const& hash,Move move){
#if 0
    std::cerr << "hash=" << hash << std::endl;
#endif
    HashKey ret(hash);
#if 0
    std::cerr << "ret=" << ret << std::endl;
#endif
    Position from=getFrom(move);
    Position to=getTo(move);
    Ptype capturePtype=getCapturePtype(move);
    PtypeO ptypeO=getPtypeO(move);
    PtypeO oldPtypeO=getOldPtypeO(move) ;
#if 0
    std::cerr << "move= " << move << ",from=" << from <<
      ",to=" << to << ",capturePtype=" << capturePtype << ",ptypeO="
	      << ptypeO << ",oldPtypeO="<<oldPtypeO << std::endl;
#endif
    if(capturePtype!=PTYPE_EMPTY){
      PtypeO capturePtypeO=newPtypeO(alt(getPlayer(move)),capturePtype);
      PtypeO capturedPtypeO=captured(capturePtypeO);
#if 0      
      std::cerr << "capturePtypeO= " << capturePtypeO << 
	",capturedPtypeO=" << capturedPtypeO << std::endl;
#endif
      hashGenTable.subHashKey(ret,to,capturePtypeO);
      hashGenTable.addHashKey(ret,OFFBOARD,capturedPtypeO);

      hashGenTable.subHashKey(ret,from,oldPtypeO);
      hashGenTable.addHashKey(ret,to,ptypeO);
    }
    else{
      hashGenTable.subHashKey(ret,from,oldPtypeO);
      hashGenTable.addHashKey(ret,to,ptypeO);
    }
    ret.xorPlayer();
#if 0
    std::cerr << "final ret=" << ret << std::endl;
#endif
    return ret;
  }
  
  template <class State>
  struct ApplyDoUndoSimpleMove;
  template <class State>
  struct ApplyDoUndoCaptureMove;
  template <class State>
  struct ApplyDoUndoPutMove;

  template<class State,class HashT>
  class HashState : public State{
  public:
    /** 継承したクラスから hash を実装した先祖を取り出すために使用する */
    typedef HashState hash_state_t;
  private:
    HashT hash;
    friend bool operator==(const HashState& s1,
			   const HashState& s2){
      if(s1.hash != s2.hash) return false;
      // assertを入れたいが
      return true;
    }
    friend class ApplyDoUndoSimpleMove<HashState>;
    friend class ApplyDoUndoCaptureMove<HashState>;
    friend class ApplyDoUndoPutMove<HashState>;
  public:
    typedef HashT HashType;
    typedef State base_t;
    
    explicit HashState(State const& state) :State(state){
      hash=HashT::calcHash(*this);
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
    void modifyHashPutMove(Position to,Ptype ptype){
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
    void doSimpleMove(Position from, Position to, int promoteMask){
#ifndef NDEBUG
      PtypeO newPtypeo = 
#endif
	modifyHashSimpleMove(from,to,promoteMask);
      State::doSimpleMove(from,to,promoteMask);
      assert(newPtypeo==getPtypeO(getPieceAt(to)));
    }
    void undoSimpleMove(Position from, Position to, int promoteMask){
      PtypeO ptypeo=getPtypeO(getPieceAt(to));
      PtypeO oldPtypeo=unpromoteWithMask(ptypeo,promoteMask);
      State::undoSimpleMove(from,to,promoteMask);
      assert(oldPtypeo==getPtypeO(getPieceAt(from)));
      hashGenTable.subHashKey(hash,to,ptypeo);
      hashGenTable.addHashKey(hash,from,oldPtypeo);
      hash.xorPlayer();
    }
    void doPutMove(Position to,Ptype ptype){
      modifyHashPutMove(to,ptype);
      State::doPutMove(to,ptype);
    }
    void undoPutMove(Position to,Ptype ptype){
      const Player p=getTurn();
      State::undoPutMove(to,ptype);
      hashGenTable.addHashKey(hash,OFFBOARD,newPtypeO(p,ptype));
      hashGenTable.subHashKey(hash,to,newPtypeO(p,ptype));
      hash.xorPlayer();
    }
    void doCaptureMove(Position from, Position to, Piece p1,int promoteMask){
      modifyHashCaptureMove(from,to,p1,promoteMask);
      State::doCaptureMove(from,to,p1,promoteMask);
    }
    void undoCaptureMove(Position from, Position to, Ptype capturePtype,int promoteMask){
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
    void doMove(Move move){ doMoveFun(*this,move); }
    void undoMove(Move move){ undoMoveFun(*this,move);  }
    HashT const& getHash() const{ return hash;}
    bool isConsistent(bool showError=true) const;
    void print(std::ostream&) const;
  };

  // doUndoMoves
  /**
   * default 版に比べて hash の再計算をサボっている 
   */
  template <typename Base, typename HashT>
  struct ApplyDoUndoSimpleMove<HashState<Base,HashT> >
  {
    typedef HashState<Base,HashT> state_t;
    template <class ActualState, typename F>
    static void doUndoSimpleMove(ActualState& realState,
				 Position from, Position to, int promoteMask,F func){
#ifdef APPLY_MOVE_DEBUG
      BOOST_STATIC_ASSERT((boost::is_base_and_derived<state_t,ActualState>::value));
#endif
      state_t& s(realState);
      
      HashT oldHash = s.hash;
      s.modifyHashSimpleMove(from, to, promoteMask);
      ApplyDoUndoSimpleMove<Base>::template doUndoSimpleMove<ActualState,F>
	(realState,from,to,promoteMask,func);
      s.hash = oldHash;
    }
  };

  template <class Base, class HashT>
  struct ApplyDoUndoPutMove<HashState<Base,HashT> >
  {
    typedef HashState<Base,HashT> state_t;
    template <class ActualState, typename F>
    static void doUndoPutMove(ActualState& realState,
			      Position to, Ptype ptype,F func){
#ifdef APPLY_MOVE_DEBUG
      BOOST_STATIC_ASSERT((boost::is_base_and_derived<state_t,ActualState>::value));
#endif
      state_t& s(realState);
      
      HashT oldHash = s.hash;
      s.modifyHashPutMove(to,ptype);
      ApplyDoUndoPutMove<Base>::template doUndoPutMove<ActualState,F>
	(realState,to,ptype,func);
      s.hash = oldHash;
    }
  };
  template <class Base, class HashT>
  struct ApplyDoUndoCaptureMove<HashState<Base,HashT> >
  {
    typedef HashState<Base,HashT> state_t;
    template <class ActualState, typename F>
    static void doUndoCaptureMove(ActualState& realState,
				  Position from, Position to, Piece p1, int promoteMask, F func){
#ifdef APPLY_MOVE_DEBUG
      BOOST_STATIC_ASSERT((boost::is_base_and_derived<state_t,ActualState>::value));
#endif
      state_t& s(realState);
      
      HashT oldHash = s.hash;
      s.modifyHashCaptureMove(from, to, p1, promoteMask);
      ApplyDoUndoCaptureMove<Base>::template doUndoCaptureMove<ActualState,F>
	(realState, from, to, p1, promoteMask, func);
      s.hash = oldHash;
    }
  };


} // namespace osl

template<class State,class HashT>
bool osl::HashState<State,HashT>::isConsistent(bool showError) const{
  if(!State::isConsistent(showError)) return false;
  if(hash != HashT::calcHash(*this)){
    if(showError) 
	std::cerr << "hash missmatch" << std::endl;
    return false;
  }
  return true;
}

template<class State,class HashT>
void osl::HashState<State,HashT>::print(std::ostream& os) const {
  os << hash << std::endl;
  os<<static_cast<State>(*this);
}

template<class State,class HashT> inline
bool osl::operator!=(const osl::HashState<State,HashT>& s1, const osl::HashState<State,HashT>& s2){
  return !(s1==s2);
}

template<class State,class HashT>
std::ostream& osl::operator<<(std::ostream& os,const osl::HashState<State,HashT>& state){
  state.print(os);
  return os;
}

#endif /* _HASH_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
