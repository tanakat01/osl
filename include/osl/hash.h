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
    friend bool operator==(const HashKey& h1,const HashKey& h2){
      if(h1.v[1]!=h2.v[1]) return false;
      if(h1.v[2]!=h2.v[2]){
	std::cerr << "Hash collision detected" << std::endl;
	return false;
      }
      return true;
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
    void addHashKey(HashKey& hk,Position pos,PtypeO ptypeo){
      assert(isValid(pos) && isValid(ptypeo));
      hk+=hashKey[pos][ptypeo-PTYPEO_MIN];
    }
    void subHashKey(HashKey& hk,Position pos,PtypeO ptypeo){
      assert(isValid(pos) && isValid(ptypeo));
      hk-=hashKey[pos][ptypeo-PTYPEO_MIN];
    }
  };
  extern const HashGenTable hashGenTable;

  template<class State,class HashT>
  class HashState : public State{
    HashT hash;
    friend inline std::ostream& operator<<(std::ostream& os,const HashState& state);
    friend bool operator==(const HashState& s1,
			   const HashState& s2);
    friend bool operator!=(const HashState& s1,
			   const HashState& s2);
  public:
    //    explicit HashState();
    explicit HashState(State& state);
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
    bool hasEffectBy(Player player,Position p);
    bool hasEffectByBoard(Player player,Position p);
    template<Player P>
    inline bool hasEffectPos(Position p);
    template<Player P>
    inline bool hasEffectPosBoard(Position p);
    bool isConsistent(bool showError);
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
