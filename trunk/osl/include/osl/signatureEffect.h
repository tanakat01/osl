#ifndef _SIGNATURE_EFFECT_H
#define _SIGNATURE_EFFECT_H

#include "osl/board.h"
#include "osl/piece.h"
#include "osl/carray.h"
#include "osl/moveSignature.h"

namespace osl 
{

  class SignatureOffsetTable{
    const CArray<int,POSITION_SIZE> positionToOffset;
  public:
    static inline int pos2offset(Position pos){
#if 0
      int x=getX(pos);
      int y=getY(pos);
      return (x+1)*32+y+6;
#else
      /* sokudo keisoku no tameno uso code */
      return static_cast<int>(pos)+(static_cast<int>(pos)&0xf0);
#endif
    }
    explicit SignatureOffsetTable(){
      for(int i=0;i<256;i++){
	Position pos=static_cast<Position>(i);
	if(isOnBoard(pos)){
	  const_cast<CArray<int,POSITION_SIZE>&>(positionToOffset)[i]=pos2offset(pos);
	}
	else const_cast<CArray<int,POSITION_SIZE>&>(positionToOffset)[i]=0;
      }
    }
    int getOffset(Position pos) const{
      assert(isOnBoard(pos));
      return positionToOffset[static_cast<int>(pos)];
    }
  };

  extern SignatureOffsetTable signatureOffsetTable;
  /**
   *
   */
  class SignatureTable{
    CArray<MoveSignature,32*(9+4)> signatures;
  public:
    template<typename State>
    SignatureTable(State& state){
      std::fill(signatures.begin(),signatures.end(),signature_EDGE);
      for(int y=1;y<=9;y++)
	for(int x=1;x<=9;x++){
	  Position pos=newPosition(x,y);
	  PtypeO ptypeO=getPtypeO(state.getPieceAt(pos));
	  set(pos,moveSignatureTable.getSignature(ptypeO));
	}
    }
    MoveSignature get(Position pos) const{
#if 0
      return signatures[signatureOffsetTable.getOffset(pos)];
#else
      return signatures[SignatureOffsetTable::pos2offset(pos)];
#endif
    }
    void set(Position pos,MoveSignature signature){ 
#if 0
      signatures[signatureOffsetTable.getOffset(pos)]=signature;
#else
      signatures[SignatureOffsetTable::pos2offset(pos)]=signature;
#endif
    }
  };

  template <Player P,class State>
  struct ApplyDoUndoSimpleMove;
  template <Player P,class State>
  struct ApplyDoUndoCaptureMove;
  template <Player P,class State>
  struct ApplyDoUndoDropMove;

  template<class State>
  class SignatureEffect: public State{
  public:
    SignatureTable signatureTable;
    /** 継承したクラスから effect を実装した先祖を取り出すために使用する */
    typedef SignatureEffect<State> effect_state_t;
  public:
    template<typename OrigState>
    explicit SignatureEffect(OrigState const& st) :State(st),signatureTable(st){}
    MoveSignature getSignature(Position pos) const{
      return signatureTable.get(pos);
    }
    void setSignature(Position pos,MoveSignature signature){ 
      signatureTable.set(pos,signature);
    }

  };

  template<Player P,typename BaseState>
  struct ApplyDoUndoSimpleMove<P,SignatureEffect<BaseState> >
  {
    typedef SignatureEffect<BaseState> state_t;
    template <typename F>
    static void doUndoSimpleMove(state_t& s, 
				 Position from, Position to, int promoteMask,F& func){
      /* signatureのset */
      Piece oldPiece=s.getPieceAt(from);
      PtypeO ptypeO=getPtypeO(promoteWithMask(oldPiece,promoteMask));
      MoveSignature oldSignature=s.getSignature(from);
      s.setSignature(from,signature_EMPTY);
      s.setSignature(to,moveSignatureTable.getSignature(ptypeO));

      ApplyDoUndoSimpleMove<P,BaseState>::doUndoSimpleMove(s,from,to,promoteMask,func);

      /* signatureの書き戻し */
      s.setSignature(from,oldSignature);
      s.setSignature(to,signature_EMPTY);
    }
  };
  
  template<Player P,typename BaseState>
  struct ApplyDoUndoDropMove<P,SignatureEffect<BaseState> >
  {
    typedef SignatureEffect<BaseState> state_t;
    template <typename F>
    static void doUndoDropMove(state_t& s, 
			       Position to, Ptype ptype,F func){
      /* signatureのset */
      PtypeO ptypeO=newPtypeO(P,ptype);
      s.setSignature(to,moveSignatureTable.getSignature(ptypeO));

      ApplyDoUndoDropMove<P,BaseState>::doUndoDropMove(s,to,ptype,func);
      /* signatureのundo */
      s.setSignature(to,signature_EMPTY);

    }
  };

  template<Player P,typename BaseState>
  struct ApplyDoUndoCaptureMove<P,SignatureEffect<BaseState> >
  {
    typedef SignatureEffect<BaseState> state_t;
    template <typename F>
    static void doUndoCaptureMove(state_t& s,
				  Position from,Position to, Piece p1, int promoteMask,F func){
      /* signatureのset */
      Piece oldPiece=s.getPieceAt(from);
      PtypeO ptypeO=getPtypeO(promoteWithMask(oldPiece,promoteMask));
      MoveSignature oldSignatureFrom=s.getSignature(from);
      s.setSignature(from,signature_EMPTY);
      MoveSignature oldSignatureTo=s.getSignature(to);
      s.setSignature(to,moveSignatureTable.getSignature(ptypeO));
      /* base classの呼び出し */
      ApplyDoUndoCaptureMove<P,BaseState>::doUndoCaptureMove(s,from,to,p1,promoteMask,func);
      /* signatureの書き戻し */
      s.setSignature(from,oldSignatureFrom);
      s.setSignature(to,oldSignatureTo);
    }
  };
}
#endif // _SIGNATURE_EFFECT_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
