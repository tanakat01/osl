#include "effectTest.h"
#include "osl/effect.h"
#include "osl/nullPieceEffect.h"
#include "osl/nullBoardEffect.h"
#include "osl/numBitmapEffect.h"
#include "osl/rotBitmapEffect.h"
#include "osl/rotEagerEffect.h"
#include "osl/record.h"
#include "osl/csa.h"
#include "osl/perfmon.h"
#include <iomanip>
#include <fstream>
#include <vector>

using namespace osl;

void effectTest::setUp(){
#if __GNUC__==2
  std::istrstream 
#else
  std::istringstream 
#endif
  iss(
#if 1
"P1-KY-KE *  *  *  *  *  *  * \n"
"P2 *  *  *  *  *  * -KI-OU * \n"
"P3 *  * -FU *  * -KI *  *  * \n"
"P4-FU-HI *  *  *  *  * +GI-KY\n"
"P5 * -FU+FU * -FU-FU-FU-FU+FU\n"
"P6+FU *  *  *  *  * +KE *  * \n"
"P7 * +FU * +FU * +FU+FU+FU-KY\n"
"P8+KY *  *  *  * +KI+KI *  * \n"
"P9 * +KE-UM * +KA *  * +KE+OU\n"
"P-00FU\n"
"P+00FU\n"
"P-00FU\n"
"P-00GI\n"
"P-00GI\n"
"P-00GI\n"
"P-00HI\n"
#else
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
"+\n"
#endif
);
  ICsaRecordStream irs(iss);
  Record rec;
  irs.load(&rec);
  state=irs.getState();
  RotEager<BitSimpleState> r(state);
  std::cout << state;
  std::cout << r;
}

void effectTest::testShow(){
  std::cout << "ptypeOToDirMask= " << std::endl;
  std::cout << ptypeOToDirMask;
  // std::cout << "maskTable= " << std::endl;
  //  std::cout << maskTable;
  std::cout << "Ruke Mask=0x" << std::setbase(16) << PtypeTraits<ROOK>::moveMask << std::endl;
  std::cout << "Ruke Mask=0x" << std::setbase(16) << ptypeTable.getMoveMask(ROOK)<< std::setbase(10) << std::endl;
  for(int i=PTYPEO_MIN;i<=PTYPEO_MAX;i++){
    PtypeO ptypeO=static_cast<PtypeO>(i);
    std::cout << ptypeO << ",0x" << std::setbase(16) <<
      ptypeOToEffectPass.getEffectPass(ptypeO) << std::setbase(10) << std::endl;
  }
}

typedef SimpleState<BitXmask,ArrayTrail> BitTrailState;
typedef EffectState<BitTrailState,NullBoardEffect> BoardTrailState;

typedef EffectState<BitSimpleState,NullPieceEffect> PieceEffectState;
typedef EffectState<BitSimpleState,NullBoardEffect> BoardEffectState;

typedef EffectState<BitSimpleState,NumBitmapEffectTable<BitSimpleState> > NumEffectState;
typedef EffectState<BitSimpleState,NumSimpleEffectTable<BitSimpleState> > NumSimpleState;
typedef EffectState<BitSimpleState,RotBitmap<BitSimpleState> > RotEffectState;
typedef EffectState<BitSimpleState,RotEager<BitSimpleState> > EagerEffectState;

void effectTest::testMove(){
  NumEffectState eState(state);
  std::cout << eState;
  RotEager<BitSimpleState> r(state);
  std::cout << state;
  std::cout << r;
#if 0
  // まずは，simple moveを
  // 先手玉を動かす
  eState.doSimpleMove(newPosition(8,9),newPosition(9,8),0);
  eState.setTurn(alt(eState.getTurn()));
  std::cout << eState;
  CPPUNIT_ASSERT(eState.isConsistent(true));

  // knightをpromote
  eState.doSimpleMove(newPosition(9,6),newPosition(8,8),0x80000);
  eState.setTurn(alt(eState.getTurn()));
  std::cout << eState;
  CPPUNIT_ASSERT(eState.isConsistent(true));

  // goldをput
  eState.doPutMove(newPosition(8,9),GOLD);
  eState.setTurn(alt(eState.getTurn()));
  std::cout << eState;
  CPPUNIT_ASSERT(eState.isConsistent(true));

  // knightでGOLDを取る
  eState.doCaptureMove(newPosition(8,8),newPosition(8,9),eState.getPieceAt(newPosition(8,9)),0);
  eState.setTurn(alt(eState.getTurn()));
  std::cout << eState;
  CPPUNIT_ASSERT(eState.isConsistent(true));

  eState.setTurn(alt(eState.getTurn()));
  eState.undoCaptureMove(newPosition(8,8),newPosition(8,9),GOLD,0);
  std::cout << eState;
  CPPUNIT_ASSERT(eState.isConsistent(true));



  eState.setTurn(alt(eState.getTurn()));
  eState.undoPutMove(newPosition(8,9),GOLD);
  std::cout << eState;
  CPPUNIT_ASSERT(eState.isConsistent(true));
  eState.setTurn(alt(eState.getTurn()));

  eState.undoSimpleMove(newPosition(9,6),newPosition(8,8),0x80000);
  std::cout << eState;
  CPPUNIT_ASSERT(eState.isConsistent(true));
  eState.setTurn(alt(eState.getTurn()));
  eState.undoSimpleMove(newPosition(8,9),newPosition(8,8),0);
  std::cout << eState;
  CPPUNIT_ASSERT(eState.isConsistent(true));
#endif
}

#if 0
static int dummy(const BitSimpleState& state){
  // only for break point
  RotEager<BitSimpleState> r(state);
  std::cout << r << std::endl;
  return 0;
}
#endif

#if 0
static void testFile(const std::string& fileName){
  //  std::cout << "testFile(" << fileName << ")" << std::endl;
  std::ifstream ifs(fileName.c_str());
  ICsaRecordStream irs(ifs);
  Record rec;
  irs.load(&rec);
  BitSimpleState state=rec.getInitialState();
  std::vector<osl::Move> moves=rec.getMoves();
  PieceEffectState pState(state);
  BoardEffectState bState(state);
  NumEffectState eState(state);
  NumSimpleState nState(state);
  RotEffectState rState(state);
  EagerEffectState reState(state);
  //  RotEffectState1 rState1(state);
  for(unsigned int i=0;i<moves.size();i++){
    Move move=moves[i];
    pState.doMove(move);
    bState.doMove(move);
    eState.doMove(move);
    nState.doMove(move);
    //state.doMove(move);
    rState.doMove(move);
    reState.doMove(move);
    //    rState1.doMove(move);
    CPPUNIT_ASSERT(eState.isConsistent(true) || (std::cout << eState << std::endl, 0));
    CPPUNIT_ASSERT(nState.isConsistent(true) || (std::cout << nState << std::endl, 0));
    CPPUNIT_ASSERT(bState.isConsistent(true) || (std::cout << bState << std::endl, 0));
    CPPUNIT_ASSERT(rState.isConsistent(true) || (std::cout << rState << std::endl, 0));
    CPPUNIT_ASSERT(reState.isConsistent(true) || (std::cout << reState << std::endl, 0));
    CPPUNIT_ASSERT(!pState.hasEffectBy(pState.getTurn(),getPosition(pState.getPieceOf(KingTraits<BLACK>::index+playerToIndex(alt(pState.getTurn()))))) || 
	   (std::cout << state,0));
    //    RotEager<BitSimpleState> r(state);
    //    std::cout << state;
    for(int y=1;y<=9;y++)
      for(int x=9;x>0;x--){
	Position pos=newPosition(x,y);
	CPPUNIT_ASSERT(bState.hasEffectBy(BLACK,pos) == pState.hasEffectBy(BLACK,pos) || (std::cout << state << bState << pos << "," << move << "," << BLACK <<std::endl,0));
	CPPUNIT_ASSERT(bState.hasEffectBy(WHITE,pos) == pState.hasEffectBy(WHITE,pos) || (std::cout << state << bState << pos << "," << move << "," << WHITE <<std::endl,0));
	CPPUNIT_ASSERT(reState.hasEffectBy(BLACK,pos) == pState.hasEffectBy(BLACK,pos) || (std::cout << state << dummy(state) << reState << pos << "," << move << "," << BLACK << std::endl,0));
	CPPUNIT_ASSERT(reState.hasEffectBy(WHITE,pos) == pState.hasEffectBy(WHITE,pos) || (std::cout << state << dummy(state) << reState << pos << "," << move << "," << WHITE <<std::endl,0));
	CPPUNIT_ASSERT(eState.hasEffectBy(BLACK,pos) == pState.hasEffectBy(BLACK,pos) || (std::cout << state << eState << pos << "," << move << "," << BLACK << std::endl,0));
	CPPUNIT_ASSERT(eState.hasEffectBy(WHITE,pos) == pState.hasEffectBy(WHITE,pos) || (std::cout << state << eState << pos << "," << move << "," << WHITE <<std::endl,0));
	CPPUNIT_ASSERT(nState.hasEffectBy(BLACK,pos) == pState.hasEffectBy(BLACK,pos) || (std::cout << state << nState << pos << "," << move << "," << BLACK << std::endl,0));
	CPPUNIT_ASSERT(nState.hasEffectBy(WHITE,pos) == pState.hasEffectBy(WHITE,pos) || (std::cout << state << nState << pos << "," << move << "," << WHITE <<std::endl,0));
	CPPUNIT_ASSERT(rState.hasEffectBy(BLACK,pos) == pState.hasEffectBy(BLACK,pos) || (std::cout << state << rState << pos << "," << move << "," << BLACK <<std::endl,0));
	CPPUNIT_ASSERT(rState.hasEffectBy(WHITE,pos) == pState.hasEffectBy(WHITE,pos) || (std::cout << state << rState << pos << "," << move << "," << WHITE <<std::endl,0));
	//	CPPUNIT_ASSERT(rState1.hasEffectBy(BLACK,pos) == pState.hasEffectBy(BLACK,pos) || (std::cout << state << rState1 << pos << "," << move << "," << BLACK <<std::endl,0));
	//	CPPUNIT_ASSERT(rState1.hasEffectBy(WHITE,pos) == pState.hasEffectBy(WHITE,pos) || (std::cout << state << rState1 << pos << "," << move << "," << WHITE <<std::endl,0));
      }
  }
  //  std::cout << eState << std::endl;
  for(int i=static_cast<int>(moves.size()-1);i>=0;i--){
    Move move=moves[i];
    pState.undoMove(move);
    CPPUNIT_ASSERT(pState.isConsistent(true));
    bState.undoMove(move);
    CPPUNIT_ASSERT(bState.isConsistent(true));
    eState.undoMove(move);
    CPPUNIT_ASSERT(eState.isConsistent(true));
    nState.undoMove(move);
    CPPUNIT_ASSERT(nState.isConsistent(true)||(std::cout << fileName << "," << i << "," << move << std::endl,0));
    rState.undoMove(move);
    //    rState1.undoMove(move);
    CPPUNIT_ASSERT(rState.isConsistent(true) || (std::cout << rState << std::endl, 0));
    reState.undoMove(move);
    CPPUNIT_ASSERT(reState.isConsistent(true) || (std::cout << reState << std::endl, 0));
    CPPUNIT_ASSERT(!pState.hasEffectBy(pState.getTurn(),getPosition(pState.getPieceOf(KingTraits<BLACK>::index+playerToIndex(alt(pState.getTurn()))))) || 
	   (std::cout << state,0));
    for(int y=1;y<=9;y++)
      for(int x=9;x>0;x--){
	Position pos=newPosition(x,y);
	CPPUNIT_ASSERT(bState.hasEffectBy(BLACK,pos) == pState.hasEffectBy(BLACK,pos) || (std::cout << state << bState << pos << "," << move <<std::endl,0));
	CPPUNIT_ASSERT(bState.hasEffectBy(WHITE,pos) == pState.hasEffectBy(WHITE,pos) || (std::cout << state << bState << pos << "," << move <<std::endl,0));
	CPPUNIT_ASSERT(eState.hasEffectBy(BLACK,pos) == pState.hasEffectBy(BLACK,pos) || (std::cout << state << eState << pos << "," << move <<std::endl,0));
	CPPUNIT_ASSERT(eState.hasEffectBy(WHITE,pos) == pState.hasEffectBy(WHITE,pos) || (std::cout << state << eState << pos << "," << move <<std::endl,0));
	CPPUNIT_ASSERT(nState.hasEffectBy(BLACK,pos) == pState.hasEffectBy(BLACK,pos) || (std::cout << state << nState << pos << "," << move <<std::endl,0));
	CPPUNIT_ASSERT(nState.hasEffectBy(WHITE,pos) == pState.hasEffectBy(WHITE,pos) || (std::cout << state << nState << pos << "," << move <<std::endl,0));
	CPPUNIT_ASSERT(rState.hasEffectBy(BLACK,pos) == pState.hasEffectBy(BLACK,pos) || (std::cout << state << rState << pos << "," << move <<std::endl,0));
	CPPUNIT_ASSERT(rState.hasEffectBy(WHITE,pos) == pState.hasEffectBy(WHITE,pos) || (std::cout << state << rState << pos << "," << move <<std::endl,0));
	CPPUNIT_ASSERT(reState.hasEffectBy(BLACK,pos) == pState.hasEffectBy(BLACK,pos) || (std::cout << state << reState << pos << "," << move <<std::endl,0));
	CPPUNIT_ASSERT(reState.hasEffectBy(WHITE,pos) == pState.hasEffectBy(WHITE,pos) || (std::cout << state << reState << pos << "," << move <<std::endl,0));
	//	CPPUNIT_ASSERT(rState1.hasEffectBy(BLACK,pos) == pState.hasEffectBy(BLACK,pos) || (std::cout << state << rState1 << pos << "," << move <<std::endl,0));
	//	CPPUNIT_ASSERT(rState1.hasEffectBy(WHITE,pos) == pState.hasEffectBy(WHITE,pos) || (std::cout << state << rState1 << pos << "," << move <<std::endl,0));

      }

#if 0
    EffectState<BitSimpleState,NumBitmapEffectTable> eState1(state);
    for(int j=0;j<i;j++){
      Move move1=moves[j];
      eState1.doMove(move1);
    }
    assert(eState1 == eState || (std::cout << eState1 << eState << move << std::endl,0));
#endif
  }
}
#endif

void effectTest::testCsaFiles(){
#if 0
  std::ifstream ifs("./kifdat/FILES");
  while(!ifs.eof()){
    std::string fileName;
    ifs >> fileName;
    if(fileName == "") break;
    testFile("./kifdat/" + fileName);
  }
#endif
}

template<class State>
static void timeMoves(char *msg, State& state,const std::vector<osl::Move>& moves){
  clock_start();
  for(unsigned int i=0;i<moves.size();i++){
    Move move=moves[i];
    state.doMove(move);
  }
  for(int i=static_cast<int>(moves.size()-1);i>=0;i--){
    Move move=moves[i];
    state.undoMove(move);
  }
  clock_stop(msg,moves.size());
}

#if 0
template<class State>
static void timeMovesRecSub(State& state,const std::vector<osl::Move>& moves,int index,int limit){
  //  if(index>=limit) return;
  if(index>=20) return;
  Move move=moves[index];
  state.doMove(move);
  timeMovesRecSub(state,moves,index+1,limit);
  state.undoMove(move);
}

template<class State>
static void timeMovesRec(char *msg, State& state,const std::vector<osl::Move>& moves){
  clock_start();
  timeMovesRecSub(state,moves,0,moves.size());
  //  clock_stop(msg,moves.size());
  clock_stop(msg,20);
}
#endif
template<class State>
static void timeMovesRecSub(State& state,const std::vector<osl::Move>& moves,int index,int limit){
  //  if(index>=limit) return;
  if(index>=20) return;
  Move move=moves[index];
  state.doMove(move);
  timeMovesRecSub(state,moves,index+1,limit);
  state.undoMove(move);
}

template<class State>
static void timeMovesRec(char *msg, State& state,const std::vector<osl::Move>& moves){
  clock_start();
  timeMovesRecSub(state,moves,0,moves.size());
  //  clock_stop(msg,moves.size());
  clock_stop(msg,20);
}


template<class State>
static void timeMovesTrailRecSub(State& state,const std::vector<osl::Move>& moves,int index,int limit){
  //  if(index>=limit) return;
  if(index>=10) return;
  Move move=moves[index];
  //  BitSimpleState::TrailType tr0;
  //  EffectState<BitSimpleState,NullBoardEffect>::TrailType tr1; 
  //  BoardTrailState::TrailType tr2; 
  //  typename State::TrailType tr3;
  typename State::TrailPtr p=state.getPtr(); 
  state.doMove(move);
  timeMovesTrailRecSub(state,moves,index+1,limit);
  state.unwind(p);
}

template<class State>
static void timeMovesTrailRec(char *msg, State& state,const std::vector<osl::Move>& moves){
  clock_start();
  timeMovesTrailRecSub(state,moves,0,moves.size());
  //  clock_stop(msg,moves.size());
  clock_stop(msg,10);
}

template<class State>
static void timeMovesEffect(char *msg, State& state,const std::vector<osl::Move>& moves){
  int count=0;
  clock_start();
  for(unsigned int i=0;i<moves.size();i++){
    Move move=moves[i];
    state.doMove(move);
    if(state.hasEffectBy(alt(state.getTurn()),getPosition(state.getPieceOf(KingTraits<BLACK>::index+playerToIndex(state.getTurn()))))) count++;
    // 次に王が取られる -> 違法手
  }
  for(int i=static_cast<int>(moves.size()-1);i>=0;i--){
    Move move=moves[i];
    state.undoMove(move);
    //    if(state.hasEffectBy(alt(state.getTurn()),getPosition(state.getPieceOf(KingTraits<BLACK>::index+playerToIndex(state.getTurn()))))) count++;
  }
  clock_stop(msg,moves.size());
  std::cout << count << std::endl;
}


#if 0
static void testFileSpeed(const std::string& fileName){
  std::cout << "testSpeed(" << fileName << ")" << std::endl;
  std::ifstream ifs(fileName.c_str());
  ICsaRecordStream irs(ifs);
  Record rec;
  irs.load(&rec);
  BitSimpleState state=rec.getInitialState();
  std::vector<osl::Move> moves=rec.getMoves();

  PieceEffectState pState(state);
  //  PieceEffectState pState(state);
  timeMoves<PieceEffectState>("PieceEffectState",pState,moves);

  BoardEffectState bState(state);
  timeMoves<BoardEffectState>("BoardEffectState",bState,moves);

  timeMovesRec<BoardEffectState>("BoardEffectStateRec",bState,moves);

  BitTrailState bts(state);
  BitTrailState bts1(state);
  BoardTrailState btState(bts1);
  timeMovesTrailRec<BoardTrailState>("BoardTrailStateRec",btState,moves);
  timeMovesTrailRec<BitTrailState>("BitTrailStateRec",bts,moves);



  NumEffectState eState(state);
  timeMoves<NumEffectState>("NumEffectState",eState,moves);

  NumSimpleState nState(state);
  timeMoves<NumSimpleState>("NumSimpleState",nState,moves);

  RotEffectState rState(state);
  timeMoves<RotEffectState>("RotEffectState",rState,moves);

  EagerEffectState reState(state);
  timeMoves<EagerEffectState>("EagerEffectState",reState,moves);

  //  RotEffectState1 rState1(state);
  //  timeMoves<RotEffectState1>("RotEffectState1",rState1,moves);

#if 0
  long long dummy[81];
  long long dummy1[81];
  clock_start();
  for(unsigned int i=0;i<moves.size();i++){
    Move move=moves[i];
    eState.doMove(move);
    for(int j=0;j<81;j++){
      dummy[j]=dummy1[j];
    }
  }
  for(int i=static_cast<int>(moves.size()-1);i>=0;i--){
    Move move=moves[i];
    eState.undoMove(move);
  }
  clock_stop("dummy",moves.size()*2);
#endif

  //  timeMoves<BitSimpleState>("BitSimpleState",state,moves);

  timeMovesEffect<PieceEffectState>("PieceEffectState(effect)",pState,moves);
  timeMovesEffect<BoardEffectState>("BoardEffectState(effect)",bState,moves);
  timeMovesEffect<NumEffectState>("NumEffectState(effect)",eState,moves);
  timeMovesEffect<NumSimpleState>("NumSimpleState(effect)",nState,moves);
  //  timeMovesEffect<BitSimpleState>("BitSimpleState(effect)",state,moves);
  timeMovesEffect<RotEffectState>("RotEffectState(effect)",rState,moves);
  timeMovesEffect<EagerEffectState>("EagerEffectState(effect)",reState,moves);
  //  timeMovesEffect<RotEffectState1>("RotEffectState1(effect)",rState1,moves);

}
#endif
  class MyAction{
    std::vector<Piece> pieces;
  public:
    void doAction(NumEffectState& state,Piece p,Position pos){
      pieces.push_back(p);
    }
    std::vector<Piece> getPieces() const{
      return pieces;
    }
  };
  
void effectTest::testSortedEffect()
{
  NumEffectState nState(state);
  MyAction action;
  nState.forSortedEffect<NumEffectState,BLACK,MyAction>( newPosition(3,7) , action);
  std::vector<Piece> pieces=action.getPieces();
  CPPUNIT_ASSERT( pieces.size() == 4 );
  CPPUNIT_ASSERT( pieces[0] == nState.getPieceAt(newPosition(2,9)));
  CPPUNIT_ASSERT( (pieces[1] == nState.getPieceAt(newPosition(3,8))&&
		   pieces[2] == nState.getPieceAt(newPosition(4,8))) ||
		  (pieces[1] == nState.getPieceAt(newPosition(4,8))&&
		   pieces[2] == nState.getPieceAt(newPosition(3,8))));
  CPPUNIT_ASSERT( pieces[3] == nState.getPieceAt(newPosition(5,9)));
}

void effectTest::testSpeed(){
#if 0
  std::ifstream ifs("./kifdat/FILES");
  while(!ifs.eof()){
    std::string fileName;
    ifs >> fileName;
    if(fileName == "") break;
    testFileSpeed("./kifdat/" + fileName);
  }
#endif
}
