/* hashKey.h
 */
#ifndef _HASH_KEY_H
#define _HASH_KEY_H

#include "osl/config.h"

#include "osl/mask.h"
#ifdef FAST_INT64
#  include "osl/hashKey64.h"
#else
#  include "osl/hashKey32.h"
#endif

#include "osl/piece.h"
#include "osl/move.h"
#include "osl/pieceStand.h"
#include "osl/simpleState.h"
#include "osl/carray.h"


namespace osl
{
#ifdef FAST_INT64
  typedef HashKey64 HashKeyBase;
#else
  typedef HashKey32 HashKeyBase;
#endif
  class HashKey : public HashKeyBase{
  public:
    HashKey() :HashKeyBase(){}
    HashKey(unsigned int v0,unsigned int v1,
	    unsigned int v2,unsigned int v3) :HashKeyBase(v0,v1,v2,v3){}
    void setRandom();
    HashKey newHashWithMove(Move move) const;

    PtypeO doSimpleMove(const SimpleState& state,
			Position from, Position to, int promoteMask);
    void doDropMove(const SimpleState&, Position to,Ptype ptype);
    void doCaptureMove(const SimpleState& state,
		       Position from, Position to, Piece p1, int promoteMask);
    static HashKey calcHash(const SimpleState& state);

  };
  std::ostream& operator<<(std::ostream& os,const HashKey& h);

  class HashGenTable
  {
    CArray2d<HashKey,POSITION_SIZE,PTYPEO_SIZE> hashKey;
  public:
    HashGenTable();
    void addHashKey(HashKey& hk,Position pos,PtypeO ptypeo) const{
      assert(isValid(pos) && isValidPtypeO(ptypeo));
      hk+=hashKey[pos][ptypeo-PTYPEO_MIN];
    }
    void subHashKey(HashKey& hk,Position pos,PtypeO ptypeo) const{
      assert(isValid(pos) && isValidPtypeO(ptypeo));
      hk-=hashKey[pos][ptypeo-PTYPEO_MIN];
    }
  };
  extern const HashGenTable hashGenTable;

  inline 
  PtypeO HashKey::
  doSimpleMove(const SimpleState& state,
	       Position from, Position to, int promoteMask) 
  {
    const PtypeO ptypeo=getPtypeO(state.getPieceAt(from));
    const PtypeO newPtypeo=promoteWithMask(ptypeo,promoteMask);
    hashGenTable.subHashKey(*this,from,ptypeo);
    hashGenTable.addHashKey(*this,to,newPtypeo);
    return newPtypeo;
  }
  inline
  void HashKey::
  doDropMove(const SimpleState& state, Position to,Ptype ptype)
  {
    const Player p=state.getTurn();
    hashGenTable.subHashKey(*this,OFFBOARD,newPtypeO(p,ptype));
    hashGenTable.addHashKey(*this,to,newPtypeO(p,ptype));
  }
  inline
  void HashKey::
  doCaptureMove(const SimpleState& state,
		Position from, Position to, Piece p1, int promoteMask)
  {
    const Ptype capturePtype=getPtype(p1);
    const Piece p0=state.getPieceAt(from);
    const Piece newPiece=promoteWithMask(p0,promoteMask);
    const Player p=state.getTurn();
    // 取った駒
    hashGenTable.subHashKey(*this,to,newPtypeO(alt(p),capturePtype));
    hashGenTable.addHashKey(*this,OFFBOARD,newPtypeO(p,unpromote(capturePtype)));
    // 移動した駒
    hashGenTable.subHashKey(*this,from,getPtypeO(p0));
    hashGenTable.addHashKey(*this,to,getPtypeO(newPiece));
  }
} // namespace osl


#if __GNUG__ >= 3
namespace __gnu_cxx
#else
namespace std
#endif
{
  template <typename T> struct hash;
  template <>
  struct hash<osl::HashKey>{
    unsigned long operator()(const osl::HashKey& h) const{
      return h.value(0);
    }
  };
  // for icc
  inline size_t hash_value(const osl::HashKey& val){
    return val.value(0);
  }
}

#endif /* _HASH_KEY_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
