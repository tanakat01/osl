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

#include "osl/player.h"
#include "osl/generateAllMoves.h"
#include "osl/generateAllMoves.tcc"
#include "osl/applyMove.h"
#include "osl/storeMoveAction.h"
#include <time.h>
#include <sys/time.h>

using namespace osl;

int moveCount;
int putCount;
int maxLevel;

template<Player P,typename State>
void nextMoves(State& state,int level);

template<Player P>
struct DoUndoHelper{
  int level;
  DoUndoHelper(int level):level(level){}
  template<class State>
  void operator()(State& s,Position p){
    nextMoves<P,State>(s,level);
  }
};

template<Player P,typename State>
void nextMoves(State& state,int level){
  if(level>maxLevel) return;
  MoveVector moves;
  DoUndoHelper<PlayerTraits<P>::opponent> helper(level+1);
  StoreMoveAction action(moves);
  GenerateAllMoves<BitSimpleState,StoreMoveAction>::generateMoves(P,state,action);
  size_t size=moves.size();
  for(size_t i=0;i<size;i++){
    moveCount++;
    ApplyMove::doUndoMove(state,moves[i],helper);
  }
}

template<Player P,typename State>
void nextMovesDirect(State& state,int level);

template<Player P>
struct CallNextMoves{
  int level;
  CallNextMoves(int level):level(level){}

  template<class State>
  void operator()(State& s,Position p){
    nextMovesDirect<P,State>(s,level);
  }
};

template<typename State,Player P>
struct DirectCallAction{
  int level;
  DirectCallAction(int level):level(level){}
  void doSimpleMove(State& state,Position from,Position to,Ptype ptype, bool isPromote,Player p){

    moveCount++;
    CallNextMoves<PlayerTraits<P>::opponent> caller(level);
    ApplyDoUndoSimpleMove<State>::template doUndoSimpleMove<State,CallNextMoves<PlayerTraits<P>::opponent>  >
      (state,from,to,promoteMask(isPromote),caller);
  }
  void doUnknownMove(State& state,Position from,Position to,Piece p1,Ptype ptype,bool isPromote,Player p){
    CallNextMoves<PlayerTraits<P>::opponent>  caller(level);
    moveCount++;
    if(p1==PIECE_EMPTY)
      ApplyDoUndoSimpleMove<State>::template doUndoSimpleMove<State,CallNextMoves<PlayerTraits<P>::opponent>  >
	(state,from,to,promoteMask(isPromote),caller);
    else
      ApplyDoUndoCaptureMove<State>::template doUndoCaptureMove<State,CallNextMoves<PlayerTraits<P>::opponent>  >
	(state,from,to,p1,promoteMask(isPromote),caller);
  }
  void doPutMove(State& state,Position to,Ptype ptype,Player p){
    moveCount++;
    CallNextMoves<PlayerTraits<P>::opponent>  caller(level);
    ApplyDoUndoPutMove<State>::template doUndoPutMove<State,CallNextMoves<PlayerTraits<P>::opponent>  >(state,to,ptype,caller);
  }
};

template<Player P,typename State>
void nextMovesDirect(State& state,int level){
  if(level>maxLevel) return;
  DirectCallAction<State,P> action(level+1);
  GenerateAllMoves<State,DirectCallAction<State,P> >::template generateMoves<P>(state,action);
}

int main(int argc,char **argv){
  bool directMode=false;
  bool effectMode=false;
  int level=3;
  extern char *optarg;

  char c;
  while ((c = getopt(argc, argv, "l:de")) != EOF)
  {
    switch(c)
    {
    case 'l':	level=atoi(optarg);
      break;
    case 'd':	directMode=true;
      break;
    case 'e':	effectMode=true;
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
  if(effectMode){
    std::cerr << effectMode << std::endl;
    NumEffectState neState(state);
    
    if(directMode){
      std::cerr << directMode << std::endl;
      nextMovesDirect<BLACK,NumEffectState>(neState,0);
    }
    else{
      nextMoves<BLACK,NumEffectState>(neState,0);
    }
  }
  else if(directMode){
    std::cerr << directMode << std::endl;
    nextMovesDirect<BLACK,BitSimpleState>(state,0);
  }
  else{
    nextMoves<BLACK,BitSimpleState>(state,0);
  }
  std::cerr << "maxLevel=" << maxLevel << ",moveCount=" << moveCount <<
    ",putCount=" << putCount << std::endl;
}
