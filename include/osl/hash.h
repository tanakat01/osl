#ifndef _HASH_H
#define _HASH_H
#if __GNUG__ >= 3
#  include <ext/hash_map>
#else
#  include <hash_map>
#endif
#include <osl/board.h>
#include <osl/ptype.h>
#include <osl/piece.h>
#include <osl/move.h>

#include <cstdlib>
#include <iostream>
#include <iomanip>
namespace osl{
  // HashKeyのクラス
  // とりあえず96bitでやってみる?
  class HashKey{
  public:
    unsigned int v[4];
    HashKey(){
      v[0]=0;
      v[1]=0;
      v[2]=0;
    }
    HashKey(int v0,int v1,int v2){
      v[0]=v0; v[1]=v1; v[2]=v2;
    }
    void setRandom(){
      v[0]=(unsigned int)random(); 
      v[1]=(unsigned int)random(); 
      v[2]=(unsigned int)random();
    }
    friend std::ostream& operator<<(std::ostream& os,const HashKey& h){
      return os << std::hex << std::setfill('0') << std::setw(8) <<
	h.v[0] << ':' << h.v[1] << ':' << h.v[2];
    }
    friend bool operator==(const HashKey& h1,const HashKey& h2){
      if(h1.v[1]!=h2.v[1]) return false;
      if(h1.v[2]!=h2.v[2]){
	std::cerr << "Hash collision detected" << std::endl;
	return false;
      }
      return true;
    }
    friend bool operator!=(const HashKey& h1,const HashKey& h2){
      return !(h1==h2);
    }
    friend HashKey operator+(const HashKey& h1,const HashKey& h2){
      return HashKey(h1.v[0]+h2.v[0],h1.v[1]+h2.v[1],h1.v[2]+h2.v[2]);
    }
    friend HashKey operator-(const HashKey& h1,const HashKey& h2){
      return HashKey(h1.v[0]-h2.v[0],h1.v[1]-h2.v[1],h1.v[2]-h2.v[2]);
    }
    friend HashKey& operator+=(HashKey& h1,const HashKey& h2){
      h1.v[0]+=h2.v[0];
      h1.v[1]+=h2.v[1];
      h1.v[2]+=h2.v[2];
      return h1;
    }
    friend HashKey& operator-=(HashKey& h1,const HashKey& h2){
      h1.v[0]-=h2.v[0];
      h1.v[1]-=h2.v[1];
      h1.v[2]-=h2.v[2];
      return h1;
    }
  };
  class HashGenTable{
    HashKey hashKey[POSITION_SIZE][PTYPEO_SIZE];
  public:
    HashGenTable(){
      srandom(0);
      for(int j=0;j<PTYPEO_SIZE;j++){
	for(int i=0;i<POSITION_SIZE;i++)
	  hashKey[i][j].setRandom();
      }
    }
    void addHashKey(HashKey& hk,Position pos,PtypeO ptypeo) const{
      assert(isValid(pos) && isValid(ptypeo));
      hk+=hashKey[pos][ptypeo-PTYPEO_MIN];
    }
    void subHashKey(HashKey& hk,Position pos,PtypeO ptypeo) const{
      assert(isValid(pos) && isValid(ptypeo));
      hk-=hashKey[pos][ptypeo-PTYPEO_MIN];
    }
  };
  extern const HashGenTable hashGenTable;

  template<typename State,typename HashT>
    HashT calculateHash(State const& state,Type2Type<HashT>){
    HashT v(0,0,0);
    for(int num=0;num<40;num++){
      if(state.getOffBoardMask(0).isSet(num)){
	hashGenTable.addHashKey(v,OFFBOARD,
				newPtypeO(BLACK,numTable.getPtype(num)));
      }
      else if(state.getOffBoardMask(1).isSet(num)){
	hashGenTable.addHashKey(v,OFFBOARD,
				newPtypeO(WHITE,numTable.getPtype(num)));
      }
      else{
	Piece p=state.getPieceOf(num);
	//	PtypeO ptypeo=getPtypeO(p);
	hashGenTable.addHashKey(v,getPosition(p),getPtypeO(p));
      }
    }
    return v;
  }

  template<class State,class HashT>
  class HashState : public State{
    HashT hash;
    friend inline std::ostream& operator<<(std::ostream& os,const HashState& state){
      os << state.hash << std::endl;
      return os<<state;
    }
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
    //    explicit HashState();
    explicit HashState(State const& state) :State(state){
      hash=calculateHash(*this,Type2Type<HashT>());
    }
    virtual ~HashState(){}
    // move methods
    void doSimpleMove(Position from, Position to, int promoteMask){
      PtypeO ptypeo=getPtypeO(getPieceAt(from));
      PtypeO newPtypeo=promoteWithMask(ptypeo,promoteMask);
      State::doSimpleMove(from,to,promoteMask);
      assert(newPtypeo==getPtypeO(getPieceAt(to)));
      hashGenTable.subHashKey(hash,from,ptypeo);
      hashGenTable.addHashKey(hash,to,newPtypeo);
    }
    void undoSimpleMove(Position from, Position to, int promoteMask){
      PtypeO ptypeo=getPtypeO(getPieceAt(to));
      PtypeO oldPtypeo=unpromoteWithMask(ptypeo,promoteMask);
      State::undoSimpleMove(from,to,promoteMask);
      assert(oldPtypeo==getPtypeO(getPieceAt(from)));
      hashGenTable.subHashKey(hash,to,ptypeo);
      hashGenTable.addHashKey(hash,from,oldPtypeo);
    }
    void doPutMove(Position to,Ptype ptype){
      State::doPutMove(to,ptype);
      hashGenTable.subHashKey(hash,OFFBOARD,newPtypeO(getTurn(),ptype));
      hashGenTable.addHashKey(hash,to,newPtypeO(getTurn(),ptype));
    }
    void undoPutMove(Position to,Ptype ptype){
      State::undoPutMove(to,ptype);
      hashGenTable.addHashKey(hash,OFFBOARD,newPtypeO(getTurn(),ptype));
      hashGenTable.subHashKey(hash,to,newPtypeO(getTurn(),ptype));
    }
    void doCaptureMove(Position from, Position to, Piece p1,int promoteMask){
      Ptype capturePtype=getPtype(p1);
      Piece p0=getPieceAt(from);
      Piece newPiece=promoteWithMask(p0,promoteMask);
      State::doCaptureMove(from,to,p1,promoteMask);
      // 取った駒
      hashGenTable.subHashKey(hash,to,newPtypeO(alt(getTurn()),capturePtype));
      hashGenTable.addHashKey(hash,OFFBOARD,newPtypeO(getTurn(),unpromote(capturePtype)));
      // 移動した駒
      hashGenTable.subHashKey(hash,from,getPtypeO(p0));
      hashGenTable.addHashKey(hash,to,getPtypeO(newPiece));
    }
    void undoCaptureMove(Position from, Position to, Ptype capturePtype,int promoteMask){
      Piece p0=getPieceAt(to);
      Piece oldPiece=unpromoteWithMask(p0,promoteMask);
      State::undoCaptureMove(from,to,capturePtype,promoteMask);
      // 取った駒
      hashGenTable.subHashKey(hash,OFFBOARD,newPtypeO(getTurn(),unpromote(capturePtype)));
      hashGenTable.addHashKey(hash,to,newPtypeO(alt(getTurn()),capturePtype));
      // 移動した駒
      hashGenTable.subHashKey(hash,to,getPtypeO(p0));
      hashGenTable.addHashKey(hash,from,getPtypeO(oldPiece));
    }
    void doMove(Move move){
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
      setTurn(alt(getTurn()));
    }
    void undoMove(Move move){
      setTurn(alt(getTurn()));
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
    template <class T,class F>
    T doUndoSimpleMove(F func,Position from, Position to, int promoteMask);
    template <class T,class F>
    T doUndoPutMove(F func,Position to, Ptype ptype);
    template <class T,class F>
    T doUndoCaptureMove(F func,Position from, Position to, Piece p1,int promoteMask);
    template<class T,class F>
    T doUndoMove(F func,Move move);
    HashT getHash() const{ return hash;}
    bool isConsistent(bool showError=true) const{
      if(!State::isConsistent(showError)) return false;
      if(hash != calculateHash(*this,Type2Type<HashT>())){
	if(showError) std::cout << "hash missmatch" << std::endl;
	return false;
      }
      return true;
    }
  };
}
#if __GNUG__ >= 3
using namespace __gnu_cxx;
namespace __gnu_cxx
#else
using namespace std;
namespace std
#endif
{
  struct hash<osl::HashKey>{
    unsigned long operator()(const osl::HashKey& h) const{
      return h.v[0];
    }
  };
  // for icc
  static inline size_t hash_value(const osl::HashKey& val){
    return val.v[0];
  }
}
#endif /* _HASH_H */
