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
  Move* ptr;
public:
  MyAction(Move *m) : ptr(m){}
  // setter, getter
  Move* getPtr() const { return ptr; }
  void setPtr(Move *m) { ptr=m; }
  // 
  void doSimpleMove(State& state,Position from,Position to,Ptype ptype, bool isPromote,Player p){
    *ptr++=newMove(from,to,ptype,PTYPE_EMPTY,isPromote,p);
  }
  void doUnknownMove(State& state,Position from,Position to,Piece p1,Ptype ptype,bool isPromote,Player p){
    *ptr++=newMove(from,to,ptype,getPtype(p1),isPromote,p);
  }
  void doPutMove(State& state,Position to,Ptype ptype,Player p){
    *ptr++=newPut(to,ptype,p);
  }
};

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
  Move moves3[600];
  int size;

  MyAction<State> action(moves3);
  action.setPtr(moves3);
  DoAllMoves<State,MyAction>::doMoves(state0,BLACK,action);
  size=action.getPtr()-moves3;
  std::cout << state0 << std::endl;
  for(int i=0;i<size;i++)
    std::cout << moves3[i] << std::endl;
  clock_start();
  for(int i=0;i<10000;i++){
    action.setPtr(moves3);
    DoAllMoves<State,MyAction>::doMoves(state0,BLACK,action);
    size=action.getPtr()-moves3;
  }
  clock_stop("makeMoves 0", 10000*size);
  Move tmpMove=moves3[0];
  state0.doMove(tmpMove);
  clock_start();
  for(int i=0;i<10000;i++){
    action.setPtr(moves3);
    DoAllMoves<State,MyAction>::doMoves(state0,WHITE,action);
    size=action.getPtr()-moves3;
  }
  clock_stop("makeMoves 1", 10000*size);
  state0.undoMove(tmpMove);
  std::cout << state0 << std::endl;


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
  state0.doMove(moves3[0]);
  clock_start();
  for(int i=0;i<10000;i++){
    DoAllMoves<State,NullAction>::doMoves(state0,WHITE,nullAction);
  }
  clock_stop("makeMoves 1", 10000*size);
  state0.undoMove(moves3[0]);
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
    Move moves3[600];
    MyAction<BitSimpleState> action(moves3);
    action.setPtr(moves3);
    DoAllMoves<BitSimpleState,MyAction>::doMoves(state,state.getTurn(),action);
    int size=action.getPtr()-moves3;
    Move move=moves[i];
    CPPUNIT_ASSERT( std::find(&moves3[0],&moves3[size],move)!=&moves3[size] ||
		    (std::cout << state << move,abort(),0)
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
