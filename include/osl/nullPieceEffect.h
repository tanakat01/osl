#ifndef _NULL_PIECE_EFFECT_H
#define _NULL_PIECE_EFFECT_H
#include <osl/effect.h>
namespace osl {

  class NullPieceEffect{
  };

#if 1
  template<class State>
  class EffectState<State,NullPieceEffect> {
    State state;
    friend inline std::ostream& operator<<(std::ostream& os,const EffectState& state){
      return os << state.state;
    }
    friend bool operator==(const EffectState& s1,
			   const EffectState& s2){
      return s1.state==s2.state;
    }
    friend bool operator!=(const EffectState& s1,
			   const EffectState& s2){
      return s1.state!=s2.state;
    }
  public:
    typedef typename State::TrailPtr TrailPtr;
    TrailPtr getPtr() const{return state.getPtr();}
    void unwind(TrailPtr ptr){ state.unwind(ptr); }

    //    explicit EffectState();
    explicit EffectState(State& st):state(st){
    }
;
    // move methods
    void doSimpleMove(Position from, Position to, int promoteMask){
      state.doSimpleMove(from,to,promoteMask);
    }
    void undoSimpleMove(Position from, Position to, int promoteMask){
      state.undoSimpleMove(from,to,promoteMask);
    }
    void doPutMove(Position to,Ptype ptype){
      state.undoSimpleMove(from,to,promoteMask);
    }
    void undoPutMove(Position to,Ptype ptype){
      state.undoPutMove(to,ptype);
    }
    void doCaptureMove(Position from, Position to, Piece p1,int promoteMask){
      state.doCaptureMove(from,to,p1,promoteMask);
    }
    void undoCaptureMove(Position from, Position to, Ptype capturePtype,int promoteMask){
      state.undoCaptureMove(from,to,capturePtype,promoteMask);
    }
    void doMove(Move move){
      state.doMove(move);
    }
    void undoMove(Move move){
      state.undoMove(move);
    }
    // effect
    template<Player P>
      bool hasEffectPos(Position pos){
      // short
      int onMask0=state.getOnBoardMask(playerToIndex(P)).getMask(0);
      while(onMask0){
	int num=bsf(onMask0);
	onMask0 ^= (1<<num);
	Piece p=getPieceOf(num);
	Position pos1=getPosition(p);
	if(hasEffect(ptypeTable.getEffect(getPtypeO(p),pos-pos1)))
	  return true;
      }
      
      // long
      int onMask1=state.getOnBoardMask(playerToIndex(P)).getMask(1);
      while(onMask1){
	int num=bsf(onMask1);
	onMask1 ^= (1<<num);
	Piece p=getPieceOf(num+32);
	Position pos1=getPosition(p);
	EffectContent effect=ptypeTable.getEffect(getPtypeO(p),pos-pos1);
	if(hasEffect(effect)){
	  if(directEffect(effect)) return true;
	  else{
	    Offset offset=effectOffset(effect);
	    Position pos2=pos1+offset;
	    do{
	      if(!isEmpty(getPieceAt(pos2))) goto retry;
	      pos2+=offset;
	    } while(pos2!=pos);
	    return true;
	  }
	}
      retry:;
      }
      return false;
    }
    bool hasEffectBy(Player pl,Position pos){
      if(pl==BLACK)
	return hasEffectPos<BLACK>(pos);
      else
	return hasEffectPos<WHITE>(pos);
    }
    bool isConsistent(bool showError) const{
      return state.isConsistent(showError);
    }
    Piece getPieceAt(Position pos)const{
      return state.getPieceAt(pos);
    }
    Piece getPieceOf(int num)const{
      return state.getPieceOf(num);
    }
    Player getTurn() const{
      return state.getTurn();
    }
  };
#else
  template<class State>
    bool EffectState<State,NullPieceEffect>::hasEffectBy(Player player,Position p){
    return state.hasEffectBy(player,p);
  }
  template<class State>
    bool EffectState<State,NullPieceEffect>::isConsistent(bool showError) const{
    return state.isConsistent(showError);
  }
#endif

}
#endif // _NULL_PIECE_EFFECT_H
