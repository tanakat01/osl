#ifndef _HASH_H
#define _HASH_H

#include "osl/hashKey.h"
#include "osl/board.h"
#include "osl/ptype.h"
#include "osl/piece.h"
#include "osl/move.h"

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


  template<class State,class HashT>
  class HashState : public State{
    HashT hash;
    friend bool operator==(const HashState& s1,
			   const HashState& s2){
      if(s1.hash != s2.hash) return false;
      // assertを入れたいが
      return true;
    }
    friend bool operator!=(const HashState& s1,
			   const HashState& s2){
      return !(s1==s2);
    }
  public:
    typedef HashT HashType;
    explicit HashState(State const& state) :State(state){
      hash=HashT::calcHash(*this);
    }
    virtual ~HashState(){}
    // move methods
    void doSimpleMove(Position from, Position to, int promoteMask){
      PtypeO ptypeo=getPtypeO(getPieceAt(from));
      PtypeO newPtypeo=promoteWithMask(ptypeo,promoteMask);
      const Player p=getTurn();
      hash.xorPlayer(p);
      State::doSimpleMove(from,to,promoteMask);
      assert(newPtypeo==getPtypeO(getPieceAt(to)));
      hashGenTable.subHashKey(hash,from,ptypeo);
      hashGenTable.addHashKey(hash,to,newPtypeo);
      hash.xorPlayer(alt(p));
    }
    void undoSimpleMove(Position from, Position to, int promoteMask){
      PtypeO ptypeo=getPtypeO(getPieceAt(to));
      PtypeO oldPtypeo=unpromoteWithMask(ptypeo,promoteMask);
      const Player p=getTurn();
      hash.xorPlayer(alt(p));
      State::undoSimpleMove(from,to,promoteMask);
      assert(oldPtypeo==getPtypeO(getPieceAt(from)));
      hashGenTable.subHashKey(hash,to,ptypeo);
      hashGenTable.addHashKey(hash,from,oldPtypeo);
      hash.xorPlayer(p);
    }
    void doPutMove(Position to,Ptype ptype){
      const Player p=getTurn();
      hash.xorPlayer(p);
      State::doPutMove(to,ptype);
      hashGenTable.subHashKey(hash,OFFBOARD,newPtypeO(p,ptype));
      hashGenTable.addHashKey(hash,to,newPtypeO(p,ptype));
      hash.xorPlayer(alt(p));
    }
    void undoPutMove(Position to,Ptype ptype){
      const Player p=getTurn();
      hash.xorPlayer(alt(p));
      State::undoPutMove(to,ptype);
      hashGenTable.addHashKey(hash,OFFBOARD,newPtypeO(p,ptype));
      hashGenTable.subHashKey(hash,to,newPtypeO(p,ptype));
      hash.xorPlayer(p);
    }
    void doCaptureMove(Position from, Position to, Piece p1,int promoteMask){
      Ptype capturePtype=getPtype(p1);
      Piece p0=getPieceAt(from);
      Piece newPiece=promoteWithMask(p0,promoteMask);
      const Player p=getTurn();
      hash.xorPlayer(p);
      State::doCaptureMove(from,to,p1,promoteMask);
      // 取った駒
      hashGenTable.subHashKey(hash,to,newPtypeO(alt(p),capturePtype));
      hashGenTable.addHashKey(hash,OFFBOARD,newPtypeO(p,unpromote(capturePtype)));
      // 移動した駒
      hashGenTable.subHashKey(hash,from,getPtypeO(p0));
      hashGenTable.addHashKey(hash,to,getPtypeO(newPiece));
      hash.xorPlayer(alt(p));
    }
    void undoCaptureMove(Position from, Position to, Ptype capturePtype,int promoteMask){
      Piece p0=getPieceAt(to);
      Piece oldPiece=unpromoteWithMask(p0,promoteMask);
      const Player p=getTurn();
      hash.xorPlayer(alt(p));
      State::undoCaptureMove(from,to,capturePtype,promoteMask);
      // 取った駒
      hashGenTable.subHashKey(hash,OFFBOARD,newPtypeO(p,unpromote(capturePtype)));
      hashGenTable.addHashKey(hash,to,newPtypeO(alt(p),capturePtype));
      // 移動した駒
      hashGenTable.subHashKey(hash,to,getPtypeO(p0));
      hashGenTable.addHashKey(hash,from,getPtypeO(oldPiece));
      hash.xorPlayer(p);
    }
    void doMove(Move move){ doMoveFun(*this,move); }
    void undoMove(Move move){ undoMoveFun(*this,move);  }
    template <class T,class F>
    T doUndoSimpleMove(F func,Position from, Position to, int promoteMask);
    template <class T,class F>
    T doUndoPutMove(F func,Position to, Ptype ptype);
    template <class T,class F>
    T doUndoCaptureMove(F func,Position from, Position to, Piece p1,int promoteMask);
    template<class T,class F>
    T doUndoMove(F func,Move move);
    HashT const& getHash() const{ return hash;}
    bool isConsistent(bool showError=true) const;
    void print(std::ostream&) const;
  };
}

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

template<class State,class HashT>
std::ostream& osl::operator<<(std::ostream& os,const osl::HashState<State,HashT>& state){
  state.print(os);
  return os;
}

#endif /* _HASH_H */
