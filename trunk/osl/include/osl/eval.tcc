#ifndef _EVAL_TCC
#define _EVAL_TCC

#include "eval.h"

namespace osl
{
  template<class State>
  PieceEval::PieceEval(State const& state){
    int ret=0;
    for(int num=0;num<PIECE_SIZE;num++){
      if(state.getOffBoardMask(BLACK).isSet(num)){
	ret+=ptypeEvalTable.getVal(newPtypeO(BLACK,numTable.getPtype(num)));
      }
      else if(state.getOffBoardMask(WHITE).isSet(num)){
	ret+=ptypeEvalTable.getVal(newPtypeO(WHITE,numTable.getPtype(num)));
      }
      else{
	assert(state.isOnBoardNum(num));
	Piece p=state.getPieceOf(num);
	ret+=ptypeEvalTable.getVal(getPtypeO(p));
      }
    }
    val=ret;
  }
  template<class State,Player P>
  int PieceEval::computeValWithMove(State& state,Move move) const{
    Position to=getTo(move);
    if(!state.hasEffectBy(alt(P),to)){
      return getVal()+diffWithMove(move);
    }
    state.doMove(move);
    SortedPieces<State> myPieces,opponentPieces;
    state.template forSortedEffect<State,P,SortedPieces<State> >(to, myPieces);
    state.template forSortedEffect<State,PlayerTraits<P>::opponent,SortedPieces<State> >(to, opponentPieces);
    int vals[40];
    PtypeO ptypeO=getPtypeO(move);
    int val=getVal();
    size_t i;
    for(i=0;i<opponentPieces.size();i++){
      vals[i*2]=val;
      // opponentMove
      val+=ptypeEvalTable.getCaptureVal(ptypeO);
      Piece oppPiece=opponentPieces[i];
      ptypeO=getPtypeO(oppPiece);
      if(canPromote(ptypeO) &&
	 (canPromotePosition<PlayerTraits<P>::opponent>(to) ||
	  canPromotePosition<PlayerTraits<P>::opponent>(getPosition(oppPiece)))){
	ptypeO=promote(ptypeO);
	val+=ptypeEvalTable.getPromoteVal(ptypeO);
      }
      vals[i*2+1]=val;
      // myMove
      if(i>=myPieces.size()){
	break;
      }
      val+=ptypeEvalTable.getCaptureVal(ptypeO);
      Piece myPiece=myPieces[i];
      ptypeO=getPtypeO(myPiece);
      if(canPromote(ptypeO) &&
	 (canPromotePosition<P>(to) ||
	  canPromotePosition<P>(getPosition(myPiece)))){
	ptypeO=promote(ptypeO);
	val+=ptypeEvalTable.getPromoteVal(ptypeO);
      }
    }
    for(int j=i-1;j>=0;j--){
      //
      val=betterBy<P>(val,vals[j*2+1]);
      val=betterBy<PlayerTraits<P>::opponent>(val,vals[j*2]);
    }
    state.undoMove(move);
    return val;
  }

  template<typename State,typename EvalT>
  EvalState<State,EvalT>::EvalState(State const& state) :State(state),ev(state){
  }
  template<typename State,typename EvalT>
  EvalState<State,EvalT>::~EvalState() {
  }

  template<typename State,typename EvalT>
  bool EvalState<State,EvalT>::isConsistent(bool showError) const{
    if(!State::isConsistent(showError)) return false;
    if(ev.getVal() != EvalT(*this).getVal()){
      if(showError) std::cout << "eval missmatch " << ev.getVal() <<
		      " != " << EvalT(*this).getVal() << std::endl <<
		      *this << std::endl;
      return false;
    }
    return true;
  }

} // namespace osl

#endif /* _EVAL_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
