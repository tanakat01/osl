#include "effectTest.h"
#include "osl/effect.h"
#if 0
#include "osl/nullPieceEffect.h"
#include "osl/nullBoardEffect.h"
#include "osl/numComplexEffect.h"
#include "osl/rotBitmapEffect.h"
#include "osl/rotEagerEffect.h"
#endif
#include "osl/numSimpleEffect.h"
#include "osl/numSimpleEffect.tcc"

#include "osl/hashEffectState.h"
#include "osl/record.h"
#include "osl/csa.h"
#include "osl/csaString.h"
#include "osl/perfmon.h"
#include <iomanip>
#include <fstream>
#include <vector>

CPPUNIT_TEST_SUITE_REGISTRATION(effectTest);

using namespace osl;

void effectTest::setUp(){
  state=CsaString(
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
"+\n"
).getInitialState();
  //  std::cout << "MyState" << std::endl;
  //  std::cout << state;
  //RotEager<BitSimpleState> r(state);
  //std::cout << r;
}

void effectTest::testShow(){
#if 0
  std::cout << "ptypeOToDirMask= " << std::endl;
  std::cout << ptypeOToDirMask;
  for(int i=PTYPEO_MIN;i<=PTYPEO_MAX;i++){
    PtypeO ptypeO=static_cast<PtypeO>(i);
    std::cout << ptypeO << ",0x" << std::setbase(16) <<
      ptypeOToEffectPass.getEffectPass(ptypeO) << std::setbase(10) << std::endl;
  }
#endif
}

typedef EffectState<BitSimpleState,NumSimpleEffectTable<BitSimpleState> > NumSimpleState;

#if 0
typedef SimpleState<BitXmask,ArrayTrail> BitTrailState;
typedef EffectState<BitTrailState,NullBoardEffect> BoardTrailState;

typedef EffectState<BitSimpleState,NullPieceEffect> PieceEffectState;
typedef EffectState<BitSimpleState,NullBoardEffect> BoardEffectState;

typedef EffectState<BitSimpleState,RotBitmap<BitSimpleState> > RotEffectState;
typedef EffectState<BitSimpleState,RotEager<BitSimpleState> > EagerEffectState;

#endif

void effectTest::testMove(){
#if 0
  NumEffectState eState(state);
  std::cout << eState;
  RotEager<BitSimpleState> r(state);
  std::cout << state;
  std::cout << r;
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


static void testStateRec(NumEffectState& state, std::vector<Move> const& moves,size_t index);

class RecCallTest{
  std::vector<Move> const& moves;
  int newIndex;
public:
  RecCallTest(std::vector<Move> const& m,int i):moves(m),newIndex(i){}
  void operator()(NumEffectState& state,Position lastTo){
    testStateRec(state,moves,newIndex);
  }
};

static void testStateRec(NumEffectState& state, std::vector<Move> const& moves,size_t index){
  if(index==moves.size()) return;
  CPPUNIT_ASSERT(state.isConsistent(true) ||
		 (std::cout << state << "index=" << index << ",move=" << moves[index] << std::endl ,0));
  NumEffectState backupState(state);
  RecCallTest recCallTest(moves,index+1);
  state.doUndoMove<RecCallTest&>(moves[index],recCallTest);
  CPPUNIT_ASSERT(state.isConsistent(true));
  CPPUNIT_ASSERT(state == backupState);
}


static void testFile(const std::string& fileName){
  Record rec=CsaFile(fileName).getRecord();
  BitSimpleState state=rec.getInitialState();
  NumEffectState neState(state);

  std::vector<osl::Move> moves=rec.getMoves();
  testStateRec(neState,moves,0);
}

void effectTest::testCsaFiles(){
  extern bool isShortTest;
  std::ifstream ifs("./kifdat/FILES");
  int i=0;
  int count=100;
  if (isShortTest)
      count=10;
  std::string fileName;
  while((ifs >> fileName) && (++i<count)) {
    if(fileName == "") 
	break;
    testFile("./kifdat/" + fileName);
  }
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
  Record rec=CsaFile(fileName).getRecord();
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
std::ostream& operator<<(std::ostream& os,MyAction const& a){
  std::vector<Piece> pieces=a.getPieces();
  os << "MyAction: " << std::endl;
  for(size_t i=0;i<pieces.size();i++)
    os << i << " : " << pieces[i] << std::endl;
  return os << std::endl;
}
  
void effectTest::testSortedEffect()
{
#if 0
  NumEffectState nState(state);
  MyAction action;
  nState.forSortedEffect<NumEffectState,BLACK,MyAction>( newPosition(3,7) , action);
  std::vector<Piece> pieces=action.getPieces();
  CPPUNIT_ASSERT( pieces.size() == 4 ||
		  (std::cout << action << std::endl,0)
		  );
  CPPUNIT_ASSERT( pieces[0] == nState.getPieceAt(newPosition(2,9)));
  CPPUNIT_ASSERT( (pieces[1] == nState.getPieceAt(newPosition(3,8))&&
		   pieces[2] == nState.getPieceAt(newPosition(4,8))) ||
		  (pieces[1] == nState.getPieceAt(newPosition(4,8))&&
		   pieces[2] == nState.getPieceAt(newPosition(3,8))));
  CPPUNIT_ASSERT( pieces[3] == nState.getPieceAt(newPosition(5,9)));
#endif
}

void effectTest::testSpeed(){
#if 0
  std::ifstream ifs("./kifdat/FILES");
  std::string fileName;
  while(ifs >> fileName){
    if(fileName == "") break;
    testFileSpeed("./kifdat/" + fileName);
  }
#endif
}

void effectTest::testHasEffectDir(){
  NumSimpleState neState(state);
  CPPUNIT_ASSERT( (neState.template hasEffectDir<LONG_DR,WHITE>(newPosition(9,7))));
  CPPUNIT_ASSERT( (neState.template hasEffectDir<LONG_UL,BLACK>(newPosition(7,7))));
  CPPUNIT_ASSERT( (!neState.template hasEffectDir<LONG_UL,BLACK>(newPosition(4,8))));
}

template <Player P>
bool kingCanBeCaptured(NumSimpleState& s)
{
  const int kingIndex=ptypeTable.getKingIndex(P);
  const Position kingPosition=getPosition(s.getPieceOf(kingIndex));
  return s.hasEffectBy(PlayerTraits<P>::opponent, kingPosition);
}
bool kingCanBeCaptured(Player P, NumSimpleState& s)
{
  if (P==BLACK)
    return kingCanBeCaptured<BLACK>(s);
  else
    return kingCanBeCaptured<WHITE>(s);
}

void effectTest::testKingCanBeCaptured()
{
  BitSimpleState state=CsaString(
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
    "+\n").getInitialState();
  NumSimpleState neState(state);
  CPPUNIT_ASSERT(! kingCanBeCaptured(BLACK,neState));
  CPPUNIT_ASSERT(! kingCanBeCaptured(WHITE,neState));
  neState.doMove(newMove(newPosition(8,1),newPosition(7,1),PPAWN,PTYPE_EMPTY,false,BLACK));
  CPPUNIT_ASSERT(! kingCanBeCaptured(BLACK,neState));
  CPPUNIT_ASSERT(! kingCanBeCaptured(WHITE,neState));
  neState.doMove(newMove(OFFBOARD,newPosition(8,8),PAWN,PTYPE_EMPTY,false,WHITE));
  CPPUNIT_ASSERT(kingCanBeCaptured(BLACK,neState));
  CPPUNIT_ASSERT(! kingCanBeCaptured(WHITE,neState));
  neState.doMove(newMove(newPosition(7,1),newPosition(8,1),PPAWN,PTYPE_EMPTY,false,BLACK));
  CPPUNIT_ASSERT(kingCanBeCaptured(BLACK,neState));
  CPPUNIT_ASSERT(! kingCanBeCaptured(WHITE,neState));
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
