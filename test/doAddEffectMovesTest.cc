#include <osl/record.h>
#include <osl/csa.h>
#include <osl/perfmon.h>
#include <osl/effect.h>
#include <osl/numBitmapEffect.h>
#include <osl/doAllMoves.h>
#include <algorithm>
#include <fstream>
#include "doAddEffectMovesTest.h"
using namespace osl;

void doAddEffectMovesTest::setUp(){
#if __GNUC__==2
  std::istrstream 
#else
  std::istringstream 
#endif
  iss(
"P1+NY+TO *  *  *  * -OU-KE-KY\n"
"P2 *  *  *  *  * -GI-KI *  *\n"
"P3 * +RY *  * +UM * -KI-FU-FU\n"
"P4 *  * +FU-FU *  *  *  *  *\n"
"P5 *  * -KE * +FU *  * +FU *\n"
"P6+KE *  * +FU+GI-FU *  * +FU\n"
"P7 *  * -UM *  *  *  *  *  *\n"
"P8 *  *  *  *  *  *  *  *  * \n"
"P9 * +OU * -GI *  *  *  * -NG\n"
"P+00HI00KI00KE00KY00FU00FU00FU00FU00FU00FU\n"
"P-00KI00KY00FU00FU\n"
"P-00AL\n"
"+\n"
);
  ICsaRecordStream irs(iss);
  Record rec;
  irs.load(&rec);
  state=irs.getState();
}



template<class State>
class MyAction {
  static const size_t MoveMax=600;
  Move moves[MoveMax];
  int index;
public:
  MyAction() { init(); }
  // setter, getter
  size_t size() const { return index; }
  void init() { index=0; }
  Move& operator[](size_t i){
    return moves[i];
  }
  Move* begin() { return &moves[0]; }
  Move* end() { return &moves[index]; }
  // 
  void doSimpleMove(State& state,Position from,Position to,Ptype ptype, bool isPromote,Player p){
    moves[index++]=newMove(from,to,ptype,PTYPE_EMPTY,isPromote,p);
    assert(size()<MoveMax);
  }
  void doUnknownMove(State& state,Position from,Position to,Piece p1,Ptype ptype,bool isPromote,Player p){
    moves[index++]=newMove(from,to,ptype,getPtype(p1),isPromote,p);
    assert(size()<MoveMax);
  }
  void doPutMove(State& state,Position to,Ptype ptype,Player p){
    moves[index++]=newPut(to,ptype,p);
    assert(size()<MoveMax);
  }
};

template<class State>
std::ostream& operator<<(std::ostream& os,MyAction<State> action){
  os << "Action:" << std::endl;
  for(size_t i=0;i<action.size();i++)
    os << i << ":" << action[i] << std::endl;
  return os << std::endl;
}


typedef EffectState<BitSimpleState,NumBitmapEffectTable<BitSimpleState> > NumEffectState;
class SimpleState1{};

void doAddEffectMovesTest::testPut(){
  NumEffectState eState(state);

#if 0
  SimpleState1 state1;
  EffectState<SimpleState1,NumBitmapEffectTable<SimpleState1> > eState1(state1);
  eState1.t3(Int2Type<BLACK>());
#endif

  MyAction<NumEffectState> moves;
  DoAddEffectMoves<NumEffectState,MyAction>::
    doMoves(eState,BLACK,newPosition(3,1),moves);
  CPPUNIT_ASSERT(std::find(moves.begin(),moves.end(),
			   newPut(newPosition(4,3),KNIGHT,BLACK))!=moves.end());
  CPPUNIT_ASSERT(std::find(moves.begin(),moves.end(),
			   newPut(newPosition(4,1),GOLD,BLACK))!=moves.end());
  CPPUNIT_ASSERT(std::find(moves.begin(),moves.end(),
			   newPut(newPosition(2,2),GOLD,BLACK))!=moves.end());
  CPPUNIT_ASSERT(std::find(moves.begin(),moves.end(),
			   newPut(newPosition(4,1),ROOK,BLACK))!=moves.end());
  CPPUNIT_ASSERT(std::find(moves.begin(),moves.end(),
			   newPut(newPosition(7,1),ROOK,BLACK))!=moves.end());
  CPPUNIT_ASSERT(std::find(moves.begin(),moves.end(),
			   newPut(newPosition(4,4),ROOK,BLACK))==moves.end());
  for(size_t i=0;i<moves.size();i++)
    CPPUNIT_ASSERT(eState.isAlmostValidMove(moves[i]) ||
		   (std::cout << eState << moves[i] << std::endl,0));
  moves.init();
  DoAddEffectMoves<NumEffectState,MyAction>::
    doMoves(eState,BLACK,newPosition(5,3),moves);
  // 2歩は生成しない
  CPPUNIT_ASSERT(std::find(moves.begin(),moves.end(),
			   newPut(newPosition(5,4),PAWN,BLACK))==moves.end());
}

void doAddEffectMovesTest::testMove(){
  NumEffectState eState(state);
  MyAction<NumEffectState> moves;
  // ケイマ
  DoAddEffectMoves<NumEffectState,MyAction>::
    doMoves(eState,BLACK,newPosition(9,2),moves);
  CPPUNIT_ASSERT(std::find(moves.begin(),moves.end(),
			   newMove(newPosition(9,6),newPosition(8,4),KNIGHT,PTYPE_EMPTY,false,BLACK))!=moves.end());

  // promoteして利きをつける
  moves.init();
  DoAddEffectMoves<NumEffectState,MyAction>::
    doMoves(eState,BLACK,newPosition(6,2),moves);
  CPPUNIT_ASSERT(std::find(moves.begin(),moves.end(),
			   newMove(newPosition(7,4),newPosition(7,3),PPAWN,PTYPE_EMPTY,true,BLACK))!=moves.end());

  // 銀を取って王手
  moves.init();
  DoAddEffectMoves<NumEffectState,MyAction>::
    doMoves(eState,BLACK,newPosition(3,1),moves);
  CPPUNIT_ASSERT(std::find(moves.begin(),moves.end(),
			   newMove(newPosition(5,3),newPosition(4,2),PBISHOP,SILVER,false,BLACK))!=moves.end());
}

// 開き王手
void doAddEffectMovesTest::testOpen(){
  NumEffectState eState(state);
  MyAction<NumEffectState> moves;
  DoAddEffectMoves<NumEffectState,MyAction>::
    doMoves(eState,BLACK,newPosition(3,3),moves);
  CPPUNIT_ASSERT(std::find(moves.begin(),moves.end(),
			   newMove(newPosition(5,3),newPosition(5,2),PBISHOP,PTYPE_EMPTY,false,BLACK))!=moves.end());
}

template<typename State> 
static bool isAddEffectMove(State& state,Position pos,Move move){
  state.doMove(move);
  bool flag=state.hasEffectByBoard(alt(state.getTurn()),pos);
  state.undoMove(move);
  return flag;
}

static void testMoveFile(const std::string& fileName){
  std::ifstream ifs(fileName.c_str());
  ICsaRecordStream irs(ifs);
  Record rec;
  irs.load(&rec);
  BitSimpleState state=rec.getInitialState();
  NumEffectState eState(state);
  std::vector<osl::Move> moves=rec.getMoves();
  for(unsigned int i=0;i<moves.size();i++){
    MyAction<NumEffectState> allMoves;
    DoAllMoves<NumEffectState,MyAction>::doMoves(eState,eState.getTurn(),allMoves);
    for(int y=1;y<=9;y++)
      for(int x=9;x>0;x--){
	Position pos=newPosition(x,y);
	MyAction<NumEffectState> effectMoves;
	DoAddEffectMoves<NumEffectState,MyAction>::
	  doMoves(eState,eState.getTurn(),pos,effectMoves);
	for(size_t j=0;j<effectMoves.size();j++)
	  CPPUNIT_ASSERT( eState.isAlmostValidMove(effectMoves[j],true) ||
			  (std::cout << eState << effectMoves[j] << std::endl,0)
			  );
	// 
	size_t count=0;
	for(size_t j=0;j<allMoves.size();j++){
	  if(isAddEffectMove(eState,pos,allMoves[j])){
	    count++;
	    CPPUNIT_ASSERT(std::find(effectMoves.begin(),effectMoves.end(),allMoves[j])!=effectMoves.end() ||
			   (std::cout << eState << pos << std::endl << allMoves[j] << std::endl,0));
	  }
	}
	CPPUNIT_ASSERT(count == effectMoves.size());
      }
    Move move=moves[i];
    eState.doMove(move);
  }
}

void doAddEffectMovesTest::testMoveMember(){
  std::ifstream ifs("./kifdat/FILES");
  int i=0;
  while(!ifs.eof() && ++i<100){
    std::string fileName;
    ifs >> fileName;
    if(fileName == "") break;
    testMoveFile("./kifdat/" + fileName);
  }
}

