/**
 * 詰将棋の指手生成の速さを見る
 */
#include "osl/record/csaString.h"
#include "osl/boardBitEffect.h"

#define NO_SAFE_MOVE_ACTION_IN_LIBOSL

#ifdef NO_SAFE_MOVE_ACTION_IN_LIBOSL
#  include "osl/move_generator/open.tcc"
#  include "osl/move_generator/allMoves.tcc"
#endif

// #define SIMPLE_STATE_ONLY
#ifndef SIMPLE_STATE_ONLY
#include "osl/evalHashEffectState.h"
#include "osl/numEffectState.h"
#endif

#if 1
#include "osl/move_generator/addEffect.h"
#include "osl/move_generator/addEffect.tcc"
#endif

#include "osl/move_generator/addEffectWithoutEffect.h"
#include "osl/move_generator/escape.h"
#if 1
#include "osl/move_generator/escape.tcc"
#include "osl/move_generator/capture.tcc"
#include "osl/move_generator/open.tcc"
#include "osl/move_generator/allMoves.tcc"
#endif
#include "osl/applyMove.h"
#include "osl/move_action/store.h"
#include "osl/move_action/safeFilter.h"
#include "osl/perfmon.h"
#include <time.h>
#include <sys/time.h>

using namespace osl;
using namespace osl::move_generator;
using namespace osl::move_action;

int moveCount;
int maxLevel;

template<Player P,typename State, bool isAttack,bool withoutEffect>
void nextMoves(State& state,int level,Move lastMove);

template<class State, Player P, bool isAttack,bool withoutEffect>
struct DoUndoHelper
{
  State& state;
  int level;
  Move move;
    
  DoUndoHelper(State& s, int level) : state(s), level(level), move(MOVE_INVALID){}
  void operator()(Position p)
  {
    assert(move!=MOVE_INVALID);
    nextMoves<P,State,isAttack,withoutEffect>(state,level,move);
  }
};

template <Player P, typename State, bool isAttack,bool withoutEffect>
void nextMoves(State& state,int level,Move lastMove)
{
  typedef typename State::effect_state_t effect_t;
  if (level>maxLevel) 
    return;
  MoveVector moves;
  typedef DoUndoHelper<State,PlayerTraits<P>::opponent,!isAttack,withoutEffect> helper_t;
  helper_t helper(state, level+1);
  Store store(moves);
  if (isAttack)
  {
    typedef SafeFilter<P,typename State::effect_state_t,Store> action_t;
    action_t safeAction(state,store);
    const Position opKingPosition
      =state.template getKingPosition<PlayerTraits<P>::opponent>();
#if 1
    if (state.hasEffectBy(P,opKingPosition)) // 逃げる手になっていない
      return; // 詰
#else
    assert(!state.hasEffectBy(P,opKingPosition));
#endif
    if(withoutEffect)
      AddEffectWithoutEffect<typename State::effect_state_t,action_t>::
	generateMoves(P,(effect_t)state,opKingPosition,safeAction);
#if 1
    else
      AddEffect<typename State::effect_state_t,action_t>::
	generateMoves(P,state,opKingPosition,safeAction);
#endif
  }
  else
  {
#if 0
    const Position opKingPosition
      =state.template getKingPosition<PlayerTraits<P>::opponent>();
    if (state.hasEffectBy(P,opKingPosition)) // 王手をかけたら自玉が取られ
      return; // 不詰み
#else
    assert(!state.hasEffectBy(P,state.template getKingPosition<PlayerTraits<P>::opponent>()));
#endif

#if 0
    Piece myKing=state.template getKingPiece<P>();
    Piece attackPiece=state.hasEffectPiece(alt(P),getPosition(myKing));
#endif
    Escape<P,typename State::effect_state_t,Store>::
      generateKingEscape((effect_t)state, lastMove,store);
  }
  
  size_t size=moves.size();
  for(size_t i=0;i<size;i++){
    // std::cerr << i << " " << moves[i] << "\n";
    moveCount++;
    helper.move=moves[i];
    ApplyMove<P>::doUndoMove(state,moves[i],helper);
  }
}

int main(int argc,char **argv){
  bool effectMode=false;
  bool hashMode=false;
  bool evalMode=false;
  bool nullMode=false;
  bool withoutEffectMode=false;
  bool simpleMode=false;
  bool boardBitMode=false;
  int level=3;
  extern char *optarg;

  char c;
  while ((c = getopt(argc, argv, "l:dehEnwsb")) != EOF)
  {
    switch(c)
    {
    case 'l':	level=atoi(optarg);
      break;
    case 'e':	effectMode=true;
      break;
    case 'h':	hashMode=true;
      break;
    case 'E':	evalMode=true;
      break;
    case 'n':	nullMode=true;
      break;
    case 'w':	withoutEffectMode=true;
      break;
    case 's':	simpleMode=true;
      break;
    case 'b':	boardBitMode=true;
      break;
    default:
      std::cerr << "unknown option\n";
      return 1;
    }
  }
  SimpleState state=CsaString(
"P1-KY *  *  * -KY * -FU-KE * \n"
"P2 *  *  *  * -OU *  *  *  * \n"
"P3 *  *  * -FU-FU+RY *  * -KY\n"
"P4-FU *  * -GI *  *  *  *  * \n"
"P5 *  *  *  *  *  *  *  *  * \n"
"P6+FU *  * +RY *  * +FU *  * \n"
"P7 * +FU * +FU+FU+FU *  *  * \n"
"P8 *  * +OU * -TO *  *  *  * \n"
"P9+KY *  *  *  *  *  * +KE * \n"
"P+00KI00GI00GI00GI00KE00KE00FU00FU00FU00KI\n"
"P-00KA00KA00KI00FU00FU00FU00FU00KI\n"
"-\n").getInitialState();
  maxLevel=level;
  moveCount=0;
  clock_start();

#if 1
  if(evalMode)
  {
    std::cerr << "evalMode" << std::endl;
    NumEffectState neState(state);
    HashEffectState hState(neState);
    EvalHashEffectState eState(hState);
    
    Move lastMove=newMove(newPosition(4,4),newPosition(4,3),PROOK,
			  PTYPE_EMPTY,false,BLACK);

    if(withoutEffectMode)
      nextMoves<WHITE,EvalHashEffectState,false,true>(eState,0,lastMove);
    else
      nextMoves<WHITE,EvalHashEffectState,false,false>(eState,0,lastMove);
  }
  else if(hashMode)
  {
    std::cerr << "hashMode" << std::endl;
    NumEffectState neState(state);
    HashEffectState hState(neState);
    
    Move lastMove=newMove(newPosition(4,4),newPosition(4,3),PROOK,
			  PTYPE_EMPTY,false,BLACK);
    if(withoutEffectMode)
      nextMoves<WHITE,HashEffectState,false,true>(hState,0,lastMove);
    else
      nextMoves<WHITE,HashEffectState,false,false>(hState,0,lastMove);
  }
  else if(effectMode);
  {
    assert(effectMode);
    
    std::cerr << "effectMode" << std::endl;
    NumEffectState neState(state);
    Move lastMove=newMove(newPosition(4,4),newPosition(4,3),PROOK,
			  PTYPE_EMPTY,false,BLACK);
    if(withoutEffectMode)
      nextMoves<WHITE,NumEffectState,false,true>(neState,0,lastMove);
    else
      nextMoves<WHITE,NumEffectState,false,false>(neState,0,lastMove);
  }
#endif
#if 0
  else 
    if(boardBitMode){
    std::cerr << "boardBitEffectMode" << std::endl;
    typedef BoardBitEffect<SimpleState> effect_state_t;
    effect_state_t neState(state);
    Move lastMove=newMove(newPosition(4,4),newPosition(4,3),PROOK,
			  PTYPE_EMPTY,false,BLACK);
    nextMoves<WHITE,effect_state_t,false,true>(neState,0,lastMove);
  }
#endif
#if 0
  else if(nullMode){
    std::cerr << "nullBoardEffectMode" << std::endl;
    typedef NullBoardEffect<SimpleState> effect_state_t;
    effect_state_t neState(state);
    Move lastMove=newMove(newPosition(4,4),newPosition(4,3),PROOK,
			  PTYPE_EMPTY,false,BLACK);
    nextMoves<WHITE,effect_state_t,false,true>(neState,0,lastMove);
  }
    else if(simpleMode){
      std::cerr << "nullBoardEffectMode" << std::endl;
      typedef SimpleState effect_state_t;
      effect_state_t neState(state);
    Move lastMove=newMove(newPosition(4,4),newPosition(4,3),PROOK,
			  PTYPE_EMPTY,false,BLACK);
      nextMoves<WHITE,effect_state_t,false,true>(neState,0,lastMove);
    }
#endif
  clock_stop("total", moveCount+1);
  std::cerr << "maxLevel=" << maxLevel << ",moveCount=" << moveCount 
	    << std::endl;

}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
