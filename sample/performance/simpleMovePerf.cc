/**
 * 以前，ゲーム情報学研究会で発表した例題を高速に実行できるかどうかのチェック
 * なお，以前は
 * maxLevel=3,moveCount=444378267,putCount=357602901,sec=11.630000,count/s=38209653.224420
 * という結果だった．
 */
#include "osl/csaString.h"
#include "osl/bitSimpleState.h"
#include "osl/numSimpleEffect.h"
#include "osl/numSimpleEffect.tcc"
#include "osl/numEffectState.h"
#include "osl/evalHashEffectState.h"

#include "osl/player.h"
#include "osl/generateAllMoves.h"
#include "osl/generateAllMoves.tcc"
#include "osl/applyMove.h"
#include "osl/storeMoveAction.h"
#include "osl/doUndoMoveLock.h"
#include <time.h>
#include <sys/time.h>

using namespace osl;

int moveCount;
int putCount;
int maxLevel;

int maxVal=0;

template<Player P,typename State,bool isMoveEval>
void nextMoves(State& state,int level);

template<class State, Player P,bool isMoveEval>
struct DoUndoHelper{
  State& state;
  int level;
    
  DoUndoHelper(State& s, int level) : state(s), level(level){}
  void operator()(Position p){
    nextMoves<P,State,isMoveEval>(state,level);
  }
};

template<Player P,typename State>
void callValWithMove(State& state,Move move,Int2Type<false>){
}

template<Player P,typename State>
void callValWithMove(State& state,Move move,Int2Type<true>){
  int ret=state.template computeValWithMove<P>(move);
  if(ret>maxVal){maxVal=ret;}
}


template<Player P,typename State,bool isMoveEval>
void nextMoves(State& state,int level){
  if(level>maxLevel) return;
  MoveVector moves;
  DoUndoHelper<State,PlayerTraits<P>::opponent,isMoveEval> helper(state, level+1);
  StoreMoveAction action(moves);
  GenerateAllMoves<BitSimpleState,StoreMoveAction>::generateMoves(P,state,action);
  size_t size=moves.size();
  for(size_t i=0;i<size;i++){
    callValWithMove<P,State>(state,moves[i],Int2Type<isMoveEval>());
    moveCount++;
    ApplyMove::doUndoMove(state,moves[i],helper);
  }
}

template<Player P,typename State,bool isMoveEval>
void nextMovesDirect(State& state,int level);

template<class State,Player P,bool isMoveEval>
struct CallNextMoves{
  State& state;
  int level;
  CallNextMoves(State& s, int level) : state(s), level(level){}

  void operator()(Position p){
    nextMovesDirect<P,State,isMoveEval>(state,level);
  }
};

template<typename State,Player P,bool isMoveEval>
struct DirectCallAction{
  State& state;
  int level;
  DirectCallAction(State& s, int level) : state(s), level(level){}
  typedef CallNextMoves<State,PlayerTraits<P>::opponent,isMoveEval> next_t;
  void receiveSimpleMove(Position from,Position to,Ptype ptype, bool isPromote,Player p){

    moveCount++;
    next_t caller(state,level);
    ApplyDoUndoSimpleMove<State>::template doUndoSimpleMove<next_t>
      (state,from,to,promoteMask(isPromote),caller);
  }
  void receiveUnknownMove(Position from,Position to,Piece p1,Ptype ptype,bool isPromote,Player p){
    next_t  caller(state,level);
    moveCount++;
    if(p1==PIECE_EMPTY)
      ApplyDoUndoSimpleMove<State>::template doUndoSimpleMove<next_t>
	(state,from,to,promoteMask(isPromote),caller);
    else
      ApplyDoUndoCaptureMove<State>::template doUndoCaptureMove<next_t>
	(state,from,to,p1,promoteMask(isPromote),caller);
  }
  void receivePutMove(Position to,Ptype ptype,Player p){
    moveCount++;
    next_t  caller(state, level);
    ApplyDoUndoPutMove<State>::template doUndoPutMove<next_t>(state,to,ptype,caller);
  }
};

template<Player P,typename State,bool isMoveEval>
void nextMovesDirect(State& state,int level){
  if(level>maxLevel) return;
  DirectCallAction<State,P,isMoveEval> action(state, level+1);
  GenerateAllMoves<State,DirectCallAction<State,P,isMoveEval> >::template generateMoves<P>(state,action);
}

template<Player P>
void nextMovesDirectLock(BitSimpleState& state,int level);

template<Player P>
struct DirectLockAction
{
  BitSimpleState& state;
  int level;
  DirectLockAction(BitSimpleState& s, int level) : state(s), level(level){}
  void receiveSimpleMove(Position from,Position to,Ptype ptype, bool isPromote, Player)
  {
    moveCount++;
    DoUndoMoveLock lock(state, from, to, isPromote);
#ifndef INLINE_NEXT_MOVES_DIRECT_LOCK
    nextMovesDirectLock<PlayerTraits<P>::opponent>(state, level);
#else
    if(level>maxLevel)
      return;
    DirectLockAction<P> action(state, level+1);
    GenerateAllMoves<BitSimpleState,DirectLockAction<P> >::template generateMoves<P>(state,action);
#endif
  }
  void receiveUnknownMove(Position from,Position to,Piece captured,Ptype ptype,bool isPromote, Player)
  {
    moveCount++;
    if (captured == PIECE_EMPTY)
    {
      DoUndoMoveLock lock(state, from, to, isPromote);
#ifndef INLINE_NEXT_MOVES_DIRECT_LOCK
      nextMovesDirectLock<PlayerTraits<P>::opponent>(state, level);
#else
      if(level>maxLevel)
	return;
      DirectLockAction<P> action(state, level+1);
      GenerateAllMoves<BitSimpleState,DirectLockAction<P> >::template generateMoves<P>(state,action);
#endif
    }
    else
    {
      DoUndoMoveLock lock(state, from, to, captured, isPromote);
#ifndef INLINE_NEXT_MOVES_DIRECT_LOCK
      nextMovesDirectLock<PlayerTraits<P>::opponent>(state, level);
#else
      if(level>maxLevel)
	return;
      DirectLockAction<P> action(state, level+1);
      GenerateAllMoves<BitSimpleState,DirectLockAction<P> >::template generateMoves<P>(state,action);
#endif
    }
  }
  void receivePutMove(Position to,Ptype ptype,Player)
  {
    moveCount++;
    DoUndoMoveLock lock(state, to, ptype);
#ifndef INLINE_NEXT_MOVES_DIRECT_LOCK
    nextMovesDirectLock<PlayerTraits<P>::opponent>(state, level);
#else
    if(level>maxLevel)
      return;
    DirectLockAction<P> action(state, level+1);
    GenerateAllMoves<BitSimpleState,DirectLockAction<P> >::template generateMoves<P>(state,action);
#endif
  }
};

template<Player P>
void nextMovesDirectLock(BitSimpleState& state,int level){
  if(level>maxLevel)
    return;
  DirectLockAction<P> action(state, level+1);
  GenerateAllMoves<BitSimpleState,DirectLockAction<P> >::template generateMoves<P>(state,action);
}

int main(int argc,char **argv){
  bool directMode=false;
  bool effectMode=false;
  bool hashMode=false;
  bool evalMode=false;
  bool evalMoveMode=false;
  bool lockMode = false;
  int level=3;
  extern char *optarg;

  char c;
  while ((c = getopt(argc, argv, "l:LdehEm")) != EOF)
  {
    switch(c)
    {
    case 'l':	level=atoi(optarg);
      break;
    case 'L':	lockMode = true;
      break;
    case 'd':	directMode=true;
      break;
    case 'e':	effectMode=true;
      break;
    case 'h':	hashMode=true;
      break;
    case 'E':	evalMode=true;
      break;
    case 'm':	evalMoveMode=true;
      break;
    }
  }
  BitSimpleState state=CsaString(
"P1+RY *  *  *  *  *  * -KE-KY\n"
"P2 *  *  * +GI * -KI-KI-OU *\n"
"P3 *  * +TO *  *  * -GI-FU-FU\n"
"P4-FU * -UM * -FU * -FU *  *\n"
"P5 *  * +GI *  * -FU * +FU+FU\n"
"P6+FU+OU+GI+FU+FU * +FU *  *\n"
"P7 * +FU * +KE *  *  *  *  *\n"
"P8 *  *  *  *  *  *  *  *  * \n"
"P9-RY *  *  *  *  *  *  * +KY\n"
"P+00KA00KY00FU00FU00FU00FU\n"
"P-00KI00KI00KE00KE00KY\n"
"+\n").getInitialState();
  maxLevel=level;
  moveCount=0;
  putCount=0;
  if(evalMoveMode){
    std::cerr << evalMode << std::endl;
    NumEffectState neState(state);
    HashEffectState hState(neState);
    EvalHashEffectState eState(hState);
    
    if(directMode){
      std::cerr << "directMode" << std::endl;
      std::cerr << "is not implemented yet" << std::endl;
      //      nextMovesDirect<BLACK,EvalHashEffectState,true>(eState,0);
    }
    else{
      nextMoves<BLACK,EvalHashEffectState,true>(eState,0);
    }
  }
  else if(evalMode){
    std::cerr << "evalMode" << std::endl;
    NumEffectState neState(state);
    HashEffectState hState(neState);
    EvalHashEffectState eState(hState);
    
    if(directMode){
      std::cerr << "directMode" << std::endl;
      nextMovesDirect<BLACK,EvalHashEffectState,false>(eState,0);
    }
    else{
      nextMoves<BLACK,EvalHashEffectState,false>(eState,0);
    }
  }
  else if(hashMode){
    std::cerr << "hashMode" << std::endl;
    NumEffectState neState(state);
    HashEffectState hState(neState);
    
    if(directMode){
      std::cerr << "directMode" << std::endl;
      nextMovesDirect<BLACK,HashEffectState,false>(hState,0);
    }
    else{
      nextMoves<BLACK,HashEffectState,false>(hState,0);
    }
  }
  else if(effectMode){
    std::cerr << "effectMode" << std::endl;
    NumEffectState neState(state);
    
    if(directMode){
      std::cerr << "directMode" << std::endl;
      nextMovesDirect<BLACK,NumEffectState,false>(neState,0);
    }
    else{
      nextMoves<BLACK,NumEffectState,false>(neState,0);
    }
  }
  else if(directMode){
    std::cerr << "directMode" << std::endl;
    if (lockMode)
    {
      std::cerr << "lockMode" << std::endl;
      nextMovesDirectLock<BLACK>(state,0);
    }
    else
    {
      nextMovesDirect<BLACK,BitSimpleState,false>(state,0);
    }
  }
  else{
    nextMoves<BLACK,BitSimpleState,false>(state,0);
  }
  std::cerr << "maxLevel=" << maxLevel << ",moveCount=" << moveCount <<
    ",putCount=" << putCount << std::endl;
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
