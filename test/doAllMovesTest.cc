#include <osl/record.h>
#include <osl/csa.h>
#include <osl/perfmon.h>
#include <osl/move.h>
#include <algorithm>
#include <fstream>
#include "doAllMovesTest.h"
using namespace osl;

void doAllMovesTest::setUp(){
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
"P6-KE *  * +FU+GI-FU *  * +FU\n"
"P7 *  * -UM *  *  *  *  *  *\n"
"P8 *  *  *  *  *  *  *  *  * \n"
"P9 * +OU * -GI *  *  *  * -NG\n"
"P+00HI00KI00KE00KY00FU00FU00FU00FU00FU00FU\n"
"P-00KI00KY00FU00FU\n"
"P-00AL\n"
"+\n");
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

template<class State>
class NullAction {
public:
  void doSimpleMove(State& state,Position from,Position to,Ptype ptype, bool isPromote,Player p){
    state.incCounter();
  }
  void doUnknownMove(State& state,Position from,Position to,Piece p1,Ptype ptype,bool isPromote,Player p){
    state.incCounter();
  }
  void doPutMove(State& state,Position to,Ptype ptype,Player p){
    state.incCounter();
  }
};


template<class State>
static void myStateTest(State& state0){
  typedef DoAllMoves<State,MyAction> DoAll;
  int size;

  MyAction<State> action;
  DoAllMoves<State,MyAction>::doMoves(state0,BLACK,action);
  size=action.size();
  std::cout << state0 << std::endl;
  for(int i=0;i<size;i++)
    std::cout << action[i] << std::endl;
  clock_start();
  for(int i=0;i<10000;i++){
    action.init();
    DoAllMoves<State,MyAction>::doMoves(state0,BLACK,action);
    size=action.size();
  }
  clock_stop("makeMoves 0", 10000*size);
  Move tmpMove=action[0];
  state0.doMove(tmpMove);
  clock_start();
  for(int i=0;i<10000;i++){
    action.init();
    DoAllMoves<State,MyAction>::doMoves(state0,WHITE,action);
    size=action.size();
  }
  clock_stop("makeMoves 1", 10000*size);
  state0.undoMove(tmpMove);
  std::cout << state0 << std::endl;
#if 0

  class MyAllMoves : public DoAllMoves1<State>{
    Move* ptr;
  public:
    MyAllMoves(Move *m) : ptr(m){}
    // setter, getter
    Move* getPtr() const { return ptr; }
    void setPtr(Move *m) { ptr=m; }
    // 
    void doSimpleMove(State& state,Position from,Position to,Ptype ptype, bool isPromote,Player p){
      //      std::cout << "doSimpleMoves(from=" << from << ",to=" << to << std::endl;
      *ptr++=newMove(from,to,ptype,PTYPE_EMPTY,isPromote,p);
    }
    void doUnknownMove(State& state,Position from,Position to,Piece p1,Ptype ptype,bool isPromote,Player p){
      //      std::cout << "doUnknownMoves(from=" << from << ",to=" << to << std::endl;
      *ptr++=newMove(from,to,ptype,getPtype(p1),isPromote,p);
    }
    void doPutMove(State& state,Position to,Ptype ptype,Player p){
      //      std::cout << "doPut(to=" << to << std::endl;
      *ptr++=newPut(to,ptype,p);
    }
  };
  MyAllMoves myAllMoves(moves3);
  myAllMoves.setPtr(moves3);
  myAllMoves.doMoves(state0,BLACK);
  size=myAllMoves.getPtr()-moves3;
  for(int i=0;i<size;i++)
    std::cout << moves3[i] << std::endl;
  clock_start();
  for(int i=0;i<10000;i++){
    myAllMoves.setPtr(moves3);
    myAllMoves.doMoves(state0,BLACK);
    size=myAllMoves.getPtr()-moves3;
  }
  clock_stop("makeMoves 0", 10000*size);
  state0.doMove(moves3[0]);
  clock_start();
  for(int i=0;i<10000;i++){
    myAllMoves.setPtr(moves3);
    myAllMoves.doMoves(state0,WHITE);
    size=myAllMoves.getPtr()-moves3;
  }
  clock_stop("makeMoves 1", 10000*size);
  state0.undoMove(moves3[0]);


  clock_start();
  NullAction<State> nullAction;
  for(int i=0;i<10000;i++){
    DoAllMoves<State,NullAction>::doMoves(state0,BLACK,nullAction);
  }
  clock_stop("makeMoves 0", 10000*size);
  state0.doMove(action[0]);
  clock_start();
  for(int i=0;i<10000;i++){
    DoAllMoves<State,NullAction>::doMoves(state0,WHITE,nullAction);
  }
  clock_stop("makeMoves 1", 10000*size);
  state0.undoMove(moves3[0]);
#endif
}

void doAllMovesTest::testMoveGen(){
  std::cout << "BitXmask" << std::endl;
  SimpleState<BitXmask,NullTrail> state1(state);
  myStateTest<SimpleState<BitXmask,NullTrail> >(state1);
}

static void testMoveFile(const std::string& fileName){
  std::ifstream ifs(fileName.c_str());
  ICsaRecordStream irs(ifs);
  Record rec;
  irs.load(&rec);
  BitSimpleState state=rec.getInitialState();
  std::vector<osl::Move> moves=rec.getMoves();
  for(unsigned int i=0;i<moves.size();i++){
    MyAction<BitSimpleState> action;
    action.init();
    DoAllMoves<BitSimpleState,MyAction>::doMoves(state,state.getTurn(),action);
    int size=action.size();
#if 0
    // 動いた結果王が取られる手も生成してしまう．
    for(size_t j=0;j<action.size();j++)
      CPPUNIT_ASSERT(state.isValidMove(action[j]));
#endif
    Move move=moves[i];
    CPPUNIT_ASSERT( std::find(&action[0],&action[size],move)!=&action[size] ||
		    (std::cout << state << move << action,abort(),0)
		    );
    state.doMove(move);
  }
}

void doAllMovesTest::testMoveMember(){
  std::ifstream ifs("./kifdat/FILES");
  int i=0;
  while(!ifs.eof() && ++i<100){
    std::string fileName;
    ifs >> fileName;
    if(fileName == "") break;
    testMoveFile("./kifdat/" + fileName);
  }
}
#ifdef MAIN
int main(int ac,char **ag){
  CppUnit::TextTestRunner runner;
  runner.addTest( doAllMovesTest::suite());
  runner.run();
  return 0;
}
#endif

