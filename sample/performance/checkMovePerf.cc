/**
 * 詰将棋の指手生成の速さを見る
 */
#include "osl/csaString.h"
#include "osl/numEffectState.h"
#include "osl/evalHashEffectState.h"

#include "osl/generateAddEffectMoves.h"
#include "osl/generateEscapeMoves.h"
#include "osl/applyMove.h"
#include "osl/storeMoveAction.h"
#include "osl/perfmon.h"
#include <time.h>
#include <sys/time.h>

using namespace osl;

int moveCount;
int maxLevel;

template<Player P,typename State, bool isAttack>
void nextMoves(State& state,int level);

template<class State, Player P, bool isAttack>
struct DoUndoHelper
{
  State& state;
  int level;
    
  DoUndoHelper(State& s, int level) : state(s), level(level){}
  void operator()(Position p)
  {
    nextMoves<P,State,isAttack>(state,level);
  }
};

typedef NumEffectState effect_state_t;

template <Player P, typename State, bool isAttack>
void nextMoves(State& state,int level)
{
  if (level>maxLevel) 
    return;
  MoveVector moves;
  DoUndoHelper<State,PlayerTraits<P>::opponent,!isAttack> helper(state, level+1);
  StoreMoveAction store(moves);
  if (isAttack)
  {
    const Position opKingPosition
      =state.template getKingPosition<PlayerTraits<P>::opponent>();
    if (state.hasEffectBy(P,opKingPosition)) // 逃げる手になっていない
      return; // 詰
    GenerateAddEffectMoves<effect_state_t,StoreMoveAction>::
      generateMoves(P,state,opKingPosition,store);
  }
  else
  {
    const Position opKingPosition
      =state.template getKingPosition<PlayerTraits<P>::opponent>();
    if (state.hasEffectBy(P,opKingPosition)) // 王手をかけたら自玉が取られ
      return; // 不詰み

    Piece myKing=state.template getKingPiece<P>();
    Piece attackPiece=state.hasEffectPiece(alt(P),getPosition(myKing));
    GenerateEscapeMoves<effect_state_t,StoreMoveAction>::
      template generateMovesBy<P,KING>
      (state,myKing, getPosition(attackPiece),store);
  }
  
  size_t size=moves.size();
  for(size_t i=0;i<size;i++){
    // std::cerr << i << " " << moves[i] << "\n";
    moveCount++;
    ApplyMove::doUndoMove(state,moves[i],helper);
  }
}

int main(int argc,char **argv){
  bool effectMode=true;
  bool hashMode=false;
  bool evalMode=false;
  int level=3;
  extern char *optarg;

  char c;
  while ((c = getopt(argc, argv, "l:dehE")) != EOF)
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
    default:
      std::cerr << "unknown option\n";
      return 1;
    }
  }
  BitSimpleState state=CsaString(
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

  if(evalMode)
  {
    std::cerr << "evalMode" << std::endl;
    NumEffectState neState(state);
    HashEffectState hState(neState);
    EvalHashEffectState eState(hState);
    
    nextMoves<WHITE,EvalHashEffectState,false>(eState,0);
  }
  else if(hashMode)
  {
    std::cerr << "hashMode" << std::endl;
    NumEffectState neState(state);
    HashEffectState hState(neState);
    
    nextMoves<WHITE,HashEffectState,false>(hState,0);
  }
  else 
  {
    assert(effectMode);
    
    std::cerr << "effectMode" << std::endl;
    NumEffectState neState(state);
    
    nextMoves<WHITE,NumEffectState,false>(neState,0);
  }
  clock_stop("total", moveCount+1);
  std::cerr << "maxLevel=" << maxLevel << ",moveCount=" << moveCount 
	    << std::endl;

}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
