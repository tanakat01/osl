#include "osl/applyMove.h"
#include "osl/record.h"
#include "osl/csa.h"
#include "osl/csaString.h"
#if 1
#include "osl/numEffectState.h"
typedef osl::NumEffectState state_t;
#else

#endif
#include <iomanip>
#include <fstream>
#include <vector>
#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>
#include "recursiveDoUndoMove.h"

class effectTest : public CppUnit::TestFixture {
  CPPUNIT_TEST_SUITE( effectTest );
  CPPUNIT_TEST( testMove );
  CPPUNIT_TEST( testCsaFiles );
  CPPUNIT_TEST( testPieceHasEffectTo );
  CPPUNIT_TEST( testSortedEffect );
  CPPUNIT_TEST( testHasEffectDir );
  CPPUNIT_TEST( testKingCanBeCaptured );
  CPPUNIT_TEST_SUITE_END();
 private:
  osl::BitSimpleState state;
 public:
  effectTest();
  void testMove();
  void testPieceHasEffectTo();
  void testCsaFiles();
  void testSortedEffect();
  void testHasEffectDir();
  void testKingCanBeCaptured();
};


CPPUNIT_TEST_SUITE_REGISTRATION(effectTest);

using namespace osl;

effectTest::effectTest(){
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



void effectTest::testMove(){
#if 0
  NumEffectState eState(state);
  std::cout << eState;
  // まずは，simple moveを
  // 先手玉を動かす
  eState.doSimpleMove(newPosition(8,9),newPosition(9,8),0);
  eState.setTurn(alt(eState.getTurn()));
  CPPUNIT_ASSERT(eState.isConsistent(true));

  // knightをpromote
  eState.doSimpleMove(newPosition(9,6),newPosition(8,8),0x80000);
  eState.setTurn(alt(eState.getTurn()));
  CPPUNIT_ASSERT(eState.isConsistent(true));

  // goldをput
  eState.doDropMove(newPosition(8,9),GOLD);
  eState.setTurn(alt(eState.getTurn()));
  CPPUNIT_ASSERT(eState.isConsistent(true));

  // knightでGOLDを取る
  eState.doCaptureMove(newPosition(8,8),newPosition(8,9),eState.getPieceAt(newPosition(8,9)),0);
  eState.setTurn(alt(eState.getTurn()));
  CPPUNIT_ASSERT(eState.isConsistent(true));

  eState.setTurn(alt(eState.getTurn()));
  eState.undoCaptureMove(newPosition(8,8),newPosition(8,9),GOLD,0);
  CPPUNIT_ASSERT(eState.isConsistent(true));

  eState.setTurn(alt(eState.getTurn()));
  eState.undoDropMove(newPosition(8,9),GOLD);
  CPPUNIT_ASSERT(eState.isConsistent(true));
  eState.setTurn(alt(eState.getTurn()));

  eState.undoSimpleMove(newPosition(9,6),newPosition(8,8),0x80000);
  CPPUNIT_ASSERT(eState.isConsistent(true));
  eState.setTurn(alt(eState.getTurn()));
  eState.undoSimpleMove(newPosition(8,9),newPosition(8,8),0);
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

void effectTest::testPieceHasEffectTo(){
  state_t eState(state);
  {
    // (7,9)の馬
    Piece p=eState.getPieceAt(newPosition(7,9));
    CPPUNIT_ASSERT(eState.pieceHasEffectTo(p,newPosition(3,5)));
    CPPUNIT_ASSERT(eState.pieceHasEffectTo(p,newPosition(8,9)));
    CPPUNIT_ASSERT(eState.pieceHasEffectTo(p,newPosition(9,7)));
    CPPUNIT_ASSERT(!eState.pieceHasEffectTo(p,newPosition(7,9)));
    CPPUNIT_ASSERT(!eState.pieceHasEffectTo(p,newPosition(2,4)));
    CPPUNIT_ASSERT(!eState.pieceHasEffectTo(p,newPosition(9,9)));
  }
  {
    Piece p=eState.getPieceAt(newPosition(2,2));
    CPPUNIT_ASSERT(eState.pieceHasEffectTo(p,newPosition(1,3)));
    CPPUNIT_ASSERT(eState.pieceHasEffectTo(p,newPosition(1,1)));
    CPPUNIT_ASSERT(!eState.pieceHasEffectTo(p,newPosition(2,2)));
    CPPUNIT_ASSERT(!eState.pieceHasEffectTo(p,newPosition(4,4)));
  }
}

static void testFile(const std::string& fileName){
  Record rec=CsaFile(fileName).getRecord();
  BitSimpleState state=rec.getInitialState();
  NumEffectState neState(state);

  std::vector<osl::Move> moves=rec.getMoves();
  
  size_t depth=0;
  RecursiveDoUndoMove<NumEffectState>
    func(neState, &*moves.begin(), &*moves.end(), &depth);
  ApplyMove::doUndoMove(neState, *moves.begin(), func);
  CPPUNIT_ASSERT_EQUAL(moves.size(), depth);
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
    if (! isShortTest)
      std::cerr << fileName << " ";
    testFile("./kifdat/" + fileName);
  }
}

template<class State>
static void timeMoves(char *msg, State& state,const std::vector<osl::Move>& moves){
  for(unsigned int i=0;i<moves.size();i++){
    Move move=moves[i];
    state.doMove(move);
  }
  for(int i=static_cast<int>(moves.size()-1);i>=0;i--){
    Move move=moves[i];
    state.undoMove(move);
  }
}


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
  コンパイル不能
  NumEffectState nState(state);
  MyAction action;
  nState.forSortedEffect<BLACK,MyAction>( newPosition(3,7) , action);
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

void effectTest::testHasEffectDir(){
  NumEffectState neState(state);
  CPPUNIT_ASSERT( (neState.template hasEffectDir<LONG_DR,WHITE>(newPosition(9,7))));
  CPPUNIT_ASSERT( (neState.template hasEffectDir<LONG_UL,BLACK>(newPosition(7,7))));
  CPPUNIT_ASSERT( (!neState.template hasEffectDir<LONG_UL,BLACK>(newPosition(4,8))));
}

template <Player P>
bool kingCanBeCaptured(NumEffectState& s)
{
  const int kingIndex=ptypeTable.getKingIndex(P);
  const Position kingPosition=getPosition(s.getPieceOf(kingIndex));
  return s.hasEffectBy(PlayerTraits<P>::opponent, kingPosition);
}
bool kingCanBeCaptured(Player P, NumEffectState& s)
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
  NumEffectState neState(state);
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
