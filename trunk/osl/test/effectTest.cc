#include "recursiveDoUndoMove.h"
#include "osl/applyMove.h"
#include "osl/record/csaRecord.h"
#include "osl/record/csaString.h"
#include "osl/numEffectState.h"

#include "osl/pieceVector.h"
#include "osl/effect_action/storePiece.h"
#include "osl/doUndoMoveLock.h"
#include "doUndoMoveLockTest.h"

#include <iomanip>
#include <fstream>
#include <vector>
#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

typedef osl::NumEffectState state_t;

class EffectTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE( EffectTest );
  CPPUNIT_TEST(testMove);
  CPPUNIT_TEST(testPieceHasEffectTo);
  /*
   * foreachEffect系 
   */
  CPPUNIT_TEST(testForeachEffect);
  CPPUNIT_TEST(testForeachEffectPtype);
  CPPUNIT_TEST(testForeachEffectNotBy);
  CPPUNIT_TEST(testForeachEffectOfPiece);
  CPPUNIT_TEST(testForSortedEffect);
  /*
   * hasEffect系
   */
  CPPUNIT_TEST(testHasEffectBy);
  CPPUNIT_TEST(testHasEffectByWithRemove);
  CPPUNIT_TEST(testHasEffectNotBy);
  CPPUNIT_TEST(testHasMultipleEffectBy);
  CPPUNIT_TEST(testHasEffectPiece);
  CPPUNIT_TEST(testHasEffectDir);

  CPPUNIT_TEST(testCountEffect2);
  CPPUNIT_TEST(testCountEffect);
  CPPUNIT_TEST(testCountKingEffect);
  CPPUNIT_TEST(testKingCanBeCaptured);

  CPPUNIT_TEST(testCsaFiles);
  CPPUNIT_TEST_SUITE_END();
private:
  osl::SimpleState state;
  state_t eState;
public:
  EffectTest();
  void testMove();
  void testPieceHasEffectTo();

  void testForeachEffect();
  void testForeachEffectPtype();
  void testForeachEffectNotBy();
  void testForeachEffectOfPiece();
  void testForSortedEffect();

  void testHasEffectBy();
  void testHasEffectByWithRemove();
  void testHasEffectNotBy();
  void testHasMultipleEffectBy();
  void testHasEffectPiece();
  void testHasEffectDir();

  void testCountEffect2();
  void testCountEffect();
  void testCountKingEffect();
  void testKingCanBeCaptured();
  void testCsaFiles();
};


CPPUNIT_TEST_SUITE_REGISTRATION(EffectTest);

using namespace osl;
using namespace osl::effect_action;

EffectTest::EffectTest() :
  state(CsaString(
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
	  ).getInitialState()),eState(state)
{
#if 0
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
  eState=state_t(state);
#endif
}



void EffectTest::testMove()
{
}


void EffectTest::testPieceHasEffectTo()
{
  {
    // (7,9)の馬
    Piece p=eState.getPieceAt(newPosition(7,9));
    CPPUNIT_ASSERT(eState.hasEffectTo(p,newPosition(3,5)));
    CPPUNIT_ASSERT(eState.hasEffectTo(p,newPosition(8,9)));
    CPPUNIT_ASSERT(eState.hasEffectTo(p,newPosition(9,7)));
    CPPUNIT_ASSERT(!eState.hasEffectTo(p,newPosition(7,9)));
    CPPUNIT_ASSERT(!eState.hasEffectTo(p,newPosition(2,4)));
    CPPUNIT_ASSERT(!eState.hasEffectTo(p,newPosition(9,9)));
  }
  {
    Piece p=eState.getPieceAt(newPosition(2,2));
    CPPUNIT_ASSERT(eState.hasEffectTo(p,newPosition(1,3)));
    CPPUNIT_ASSERT(eState.hasEffectTo(p,newPosition(1,1)));
    CPPUNIT_ASSERT(!eState.hasEffectTo(p,newPosition(2,2)));
    CPPUNIT_ASSERT(!eState.hasEffectTo(p,newPosition(4,4)));
  }
}

void EffectTest::testForeachEffect()
{
  PieceVector myPieces;
  StorePiece myPiecesStore(&myPieces);
  {
    Position to=newPosition(2,8);
    eState.forEachEffect<BLACK,StorePiece>
      (to, myPiecesStore);
    CPPUNIT_ASSERT(myPieces.isMember(eState.getPieceAt(newPosition(1,9))));
    CPPUNIT_ASSERT(myPieces.isMember(eState.getPieceAt(newPosition(3,8))));
    CPPUNIT_ASSERT(!myPieces.isMember(eState.getPieceAt(newPosition(2,8))));
  }
}

void EffectTest::testForeachEffectPtype()
{
  PieceVector myPieces;
  StorePiece myPiecesStore(&myPieces);
  {
    Position to=newPosition(2,8);
    eState.forEachEffectPtype<BLACK,GOLD,StorePiece>
      (to, myPiecesStore);
    CPPUNIT_ASSERT(!myPieces.isMember(eState.getPieceAt(newPosition(1,9))));
    CPPUNIT_ASSERT(myPieces.isMember(eState.getPieceAt(newPosition(3,8))));
    CPPUNIT_ASSERT(!myPieces.isMember(eState.getPieceAt(newPosition(2,8))));
  }
}

void EffectTest::testForeachEffectNotBy()
{
  PieceVector myPieces;
  StorePiece myPiecesStore(&myPieces);
  {
    Position to=newPosition(2,8);
    Piece p=eState.getPieceAt(newPosition(1,9));
    eState.forEachEffectNotBy<BLACK,StorePiece>
      (to, p, myPiecesStore);
    CPPUNIT_ASSERT(!myPieces.isMember(eState.getPieceAt(newPosition(1,9))));
    CPPUNIT_ASSERT(myPieces.isMember(eState.getPieceAt(newPosition(3,8))));
    CPPUNIT_ASSERT(!myPieces.isMember(eState.getPieceAt(newPosition(2,8))));
  }
}

void EffectTest::testForeachEffectOfPiece()
{
  SimpleState state1(CsaString(
		       "P1+NY * +TO *  *  * -OU-KE-KY\n"
		       "P2 *  *  *  *  * -GI-KI *  * \n"
		       "P3 * +RY *  * +UM * -KI-FU-FU\n"
		       "P4 *  * +FU-FU *  * -FU *  * \n"
		       "P5 *  * -KE * +FU * +KY+FU * \n"
		       "P6-KE *  * +FU+GI-FU *  * +FU\n"
		       "P7 *  * -UM *  *  *  *  *  * \n"
		       "P8 *  *  *  *  *  *  *  *  * \n"
		       "P9 * +OU * -GI *  *  *  * -NG\n"
		       "P+00FU\n"
		       "P+00FU\n"
		       "P+00FU\n"
		       "P+00FU\n"
		       "P+00FU\n"
		       "P+00FU\n"
		       "P+00FU\n"
		       "P+00KE\n"
		       "P+00KI\n"
		       "P-00KI\n"
		       "P-00KY\n"
		       "P+00HI\n"
		       "+\n"
		       ).getInitialState());
  state_t ne_state(state);
  PieceVector myPieces;
  StorePiece myPiecesStore(&myPieces);
  ne_state.forEachEffectOfPiece<StorePiece>(ne_state.getPieceAt(newPosition(3,5)),myPiecesStore);
  CPPUNIT_ASSERT(!myPieces.isMember(eState.getPieceAt(newPosition(1,3))));
}

void EffectTest::testForSortedEffect()
{
}

void EffectTest::testHasEffectBy()
{
  // 7-3 には後手の利きがある．
  CPPUNIT_ASSERT((eState.hasEffectBy(WHITE,newPosition(7,3))));
  // 7-1 には後手の利きがない
  CPPUNIT_ASSERT(!(eState.hasEffectBy(WHITE,newPosition(7,1))));
  // 9-5 には先手の利きがある．
  CPPUNIT_ASSERT((eState.hasEffectBy(BLACK,newPosition(9,5))));
  // 9-8 には後手の利きがない
  CPPUNIT_ASSERT(!(eState.hasEffectBy(BLACK,newPosition(9,8))));
}

void EffectTest::testHasEffectByWithRemove()
{
  {
    SimpleState state1(CsaString(
			 "P1-KY+RY *  *  *  *  *  * -KY\n"
			 "P2 *  *  *  * +UM * +NK *  * \n"
			 "P3-FU-OU-GI-FU-FU-FU *  * -FU\n"
			 "P4 *  * -FU *  *  *  *  *  * \n"
			 "P5 *  *  *  * +KA *  *  *  * \n"
			 "P6 *  *  *  *  *  *  *  *  * \n"
			 "P7+FU * +FU+FU+FU+FU+FU * +FU\n"
			 "P8 *  * -NK * +OU *  *  *  * \n"
			 "P9+KY+KE * -HI * +KI+GI * +KY\n"
			 "P-00FU\n"
			 "P+00FU\n"
			 "P+00FU\n"
			 "P-00FU\n"
			 "P-00FU\n"
			 "P+00KE\n"
			 "P-00GI\n"
			 "P-00GI\n"
			 "P+00KI\n"
			 "P-00KI\n"
			 "P-00KI\n"
			 "-\n"
			 ).getInitialState());
    state_t::simple_state_t sState(state1);
    // 8-4 には8-3を取り除くと先手の利きがある．
    CPPUNIT_ASSERT((sState.
		    hasEffectByWithRemove<BLACK>(newPosition(8,4),newPosition(8,3))));
    // 8-9 には8-3を取り除くと先手の利きがある．
    CPPUNIT_ASSERT((sState.
		    hasEffectByWithRemove<BLACK>(newPosition(8,9),newPosition(8,3))));
  }
  {
    SimpleState state1(CsaString(
			 "P1-KY-KE+GI+KA *  * +RY * -KY\n"
			 "P2 *  * -OU * -KI * +NK *  * \n"
			 "P3-FU * -GI-FU-FU-FU *  * -FU\n"
			 "P4 *  * -FU *  *  *  *  *  * \n"
			 "P5 *  *  *  * +KA *  *  *  * \n"
			 "P6 *  *  *  *  *  *  *  *  * \n"
			 "P7+FU * +FU+FU+FU+FU+FU * +FU\n"
			 "P8 *  * -NK * +OU *  *  *  * \n"
			 "P9+KY+KE * -HI * +KI+GI * +KY\n"
			 "P+00FU\n"
			 "P+00FU\n"
			 "P+00FU\n"
			 "P-00FU\n"
			 "P-00FU\n"
			 "P-00GI\n"
			 "P-00KI\n"
			 "P-00KI\n"
			 "-\n"
			 ).getInitialState());
    state_t::simple_state_t sState(state1);
    // 8-3 には7-2を取り除くと先手の利きがある．
    CPPUNIT_ASSERT((sState.
		    hasEffectByWithRemove<BLACK>(newPosition(8,3),newPosition(7,2))));
  }
}

void EffectTest::testHasEffectNotBy()
{
  // 9-3 は後手の香車(9-1),桂馬(8-1)の利きがある．
  CPPUNIT_ASSERT((eState.hasEffectNotBy(WHITE,eState.getPieceAt(newPosition(9,1)),newPosition(9,3))));
  // 9-2 は後手の香車(9-1)利きのみ
  CPPUNIT_ASSERT(!(eState.hasEffectNotBy(WHITE,eState.getPieceAt(newPosition(9,1)),newPosition(9,2))));
}

void EffectTest::testHasMultipleEffectBy()
{
  // 9-3 には後手の利きが複数ある．
  CPPUNIT_ASSERT((eState.hasMultipleEffectBy(WHITE,newPosition(9,3))));
  // 5-7 には後手の利きが複数ない
  CPPUNIT_ASSERT(!(eState.hasMultipleEffectBy(WHITE,newPosition(5,7))));
  // 2-8 には先手の利きが複数ある．
  CPPUNIT_ASSERT((eState.hasMultipleEffectBy(BLACK,newPosition(2,8))));
  // 2-3 には先手の利きが複数ない
  CPPUNIT_ASSERT(!(eState.hasMultipleEffectBy(BLACK,newPosition(2,3))));
}

void EffectTest::testHasEffectPiece()
{
  {
    Piece p=eState.hasEffectPiece(WHITE,newPosition(5,7));
    CPPUNIT_ASSERT(p==eState.getPieceAt(newPosition(7,9)));
  }
  {
    // 2,3への利きはどちらでも良し
    Piece p=eState.hasEffectPiece(WHITE,newPosition(2,3));
    CPPUNIT_ASSERT(p==eState.getPieceAt(newPosition(2,2)) ||
		   p==eState.getPieceAt(newPosition(3,2)));
  }
  {
    //利きがない場合は呼んじゃダメ？
    //    Piece p=eState.hasEffectPiece(WHITE,newPosition(5,9));
    //    CPPUNIT_ASSERT(p==PIECE_EMPTY);
  }
}

void EffectTest::testHasEffectDir()
{
  CPPUNIT_ASSERT((eState.hasEffectDir<LONG_DR,WHITE>(newPosition(9,7))));
  CPPUNIT_ASSERT((eState.hasEffectDir<LONG_UL,BLACK>(newPosition(7,7))));
  CPPUNIT_ASSERT((! eState.hasEffectDir<LONG_UL,BLACK>(newPosition(4,8))));
}




static void testFile(const std::string& fileName)
{
  Record rec=CsaFile(fileName).getRecord();
  SimpleState state=rec.getInitialState();
  state_t ne_state(state);
  const vector<osl::Move> moves=rec.getMoves();

  DoUndoMoveLockTest<state_t> lockTest(ne_state, moves);
  lockTest.run();

  size_t depth=0;
  if (getPlayer(*moves.begin())==BLACK)
  {
    RecursiveDoUndoMove<BLACK,state_t>
      func(ne_state, &*moves.begin(), &*moves.end(), &depth);
    ApplyMove<BLACK>::doUndoMove(ne_state, *moves.begin(), func);
  }
  else{
    RecursiveDoUndoMove<WHITE,state_t>
      func(ne_state, &*moves.begin(), &*moves.end(), &depth);
    ApplyMove<WHITE>::doUndoMove(ne_state, *moves.begin(), func);
  }
  CPPUNIT_ASSERT_EQUAL(moves.size(), depth);
}

void EffectTest::testCsaFiles()
{
  extern bool isShortTest;
  std::ifstream ifs("../data/kifdat/FILES");
  CPPUNIT_ASSERT(ifs);
  int i=0;
  int count=100;
  if (isShortTest)
    count=10;
  std::string fileName;
  while ((ifs >> fileName) && (++i<count)) {
    if (fileName == "") 
      break;
    if (! isShortTest)
      std::cerr << fileName << " ";
    testFile("../data/kifdat/" + fileName);
  }
}

class MyAction
{
  vector<Piece> pieces;
public:
  void doAction(state_t& state,Piece p,Position pos)
  {
    pieces.push_back(p);
  }
  vector<Piece> getPieces() const{
    return pieces;
  }
};
std::ostream& operator<<(std::ostream& os,MyAction const& a)
{
  vector<Piece> pieces=a.getPieces();
  os << "MyAction: " << std::endl;
  for (size_t i=0;i<pieces.size();i++)
    os << i << " : " << pieces[i] << std::endl;
  return os << std::endl;
}
  
template <Player P>
bool kingCanBeCaptured(state_t& s)
{
  const int kingIndex=ptypeTable.getKingIndex(P);
  const Position kingPosition=getPosition(s.getPieceOf(kingIndex));
  return s.hasEffectBy(PlayerTraits<P>::opponent, kingPosition);
}
bool kingCanBeCaptured(Player P, state_t& s)
{
  if (P==BLACK)
    return kingCanBeCaptured<BLACK>(s);
  else
    return kingCanBeCaptured<WHITE>(s);
}

void EffectTest::testCountEffect2()
{
  SimpleState state=CsaString(
    "P1-KY-KE * -KI-OU-KI-GI-KE-KY\n"
    "P2 * -HI *  *  *  *  * -KA * \n"
    "P3-FU-FU * -FU-FU-FU-FU-FU-FU\n"
    "P4 *  * -FU-GI *  *  *  *  * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  * +FU *  *  *  *  *  * \n"
    "P7+FU+FU * +FU+FU+FU+FU+FU+FU\n"
    "P8 * +KA+KI *  *  *  * +HI * \n"
    "P9+KY+KE+GI * +OU+KI+GI+KE+KY\n"
    "+\n").getInitialState();
  state_t ne_state(state);
  CPPUNIT_ASSERT_EQUAL(2, ne_state.countEffect2(BLACK, newPosition(7,7)));
  CPPUNIT_ASSERT_EQUAL(2, ne_state.countEffect2(BLACK, newPosition(6,6)));
  CPPUNIT_ASSERT_EQUAL(1, ne_state.countEffect2(BLACK, newPosition(5,6)));
  CPPUNIT_ASSERT_EQUAL(0, ne_state.countEffect2(BLACK, newPosition(6,5)));
  
  CPPUNIT_ASSERT_EQUAL(2, ne_state.countEffect2(WHITE, newPosition(7,3)));
  CPPUNIT_ASSERT_EQUAL(2, ne_state.countEffect2(WHITE, newPosition(7,5)));
  CPPUNIT_ASSERT_EQUAL(1, ne_state.countEffect2(WHITE, newPosition(6,5)));
  CPPUNIT_ASSERT_EQUAL(1, ne_state.countEffect2(WHITE, newPosition(5,5)));
  CPPUNIT_ASSERT_EQUAL(0, ne_state.countEffect2(WHITE, newPosition(4,5)));
}

void EffectTest::testCountEffect()
{
  SimpleState state=CsaString(
    "P1-KY-KE * -KI-OU-KI-GI-KE-KY\n"
    "P2 * -HI *  *  *  *  * -KA * \n"
    "P3-FU-FU * -FU-FU-FU-FU-FU-FU\n"
    "P4 *  * -FU-GI *  *  *  *  * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  * +FU *  *  *  *  *  * \n"
    "P7+FU+FU * +FU+FU+FU+FU+FU+FU\n"
    "P8 * +KA+KI *  *  *  * +HI * \n"
    "P9+KY+KE+GI * +OU+KI+GI+KE+KY\n"
    "+\n").getInitialState();
  state_t ne_state(state);
  CPPUNIT_ASSERT_EQUAL(3, ne_state.countEffect(BLACK, newPosition(7,7)));
  CPPUNIT_ASSERT_EQUAL(2, ne_state.countEffect(BLACK, newPosition(6,6)));
  CPPUNIT_ASSERT_EQUAL(1, ne_state.countEffect(BLACK, newPosition(5,6)));
  CPPUNIT_ASSERT_EQUAL(0, ne_state.countEffect(BLACK, newPosition(6,5)));
  
  CPPUNIT_ASSERT_EQUAL(2, ne_state.countEffect(WHITE, newPosition(7,3)));
  CPPUNIT_ASSERT_EQUAL(2, ne_state.countEffect(WHITE, newPosition(7,5)));
  CPPUNIT_ASSERT_EQUAL(1, ne_state.countEffect(WHITE, newPosition(6,5)));
  CPPUNIT_ASSERT_EQUAL(1, ne_state.countEffect(WHITE, newPosition(5,5)));
  CPPUNIT_ASSERT_EQUAL(0, ne_state.countEffect(WHITE, newPosition(4,5)));
  CPPUNIT_ASSERT_EQUAL(4, ne_state.countEffect(WHITE, newPosition(5,2)));
}

void EffectTest::testCountKingEffect()
{
  SimpleState state=CsaString(
    "P1-KY-KE * -KI * -KI-GI-KE-KY\n"
    "P2 * -HI *  *  *  *  * -KA * \n"
    "P3-FU-FU * -FU-FU-FU-FU-FU-FU\n"
    "P4 *  * -FU-GI *  *  * -OU * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  * +FU *  *  *  *  *  * \n"
    "P7+FU+FU * +FU+FU+FU+FU+FU+FU\n"
    "P8 * +KA+KI *  *  *  * +HI * \n"
    "P9+KY+KE+GI * +OU+KI+GI+KE+KY\n"
    "+\n").getInitialState();
  state_t ne_state(state);
  CPPUNIT_ASSERT_EQUAL(0, ne_state.countKingEffect(BLACK, newPosition(6,5)));
  CPPUNIT_ASSERT_EQUAL(1, ne_state.countKingEffect(BLACK, newPosition(6,9)));
  CPPUNIT_ASSERT_EQUAL(2, ne_state.countKingEffect(BLACK, newPosition(4,8)));
  CPPUNIT_ASSERT_EQUAL(2, ne_state.countKingEffect(BLACK, newPosition(3,8)));
  
  CPPUNIT_ASSERT_EQUAL(0, ne_state.countKingEffect(WHITE, newPosition(2,6)));
  CPPUNIT_ASSERT_EQUAL(1, ne_state.countKingEffect(WHITE, newPosition(2,5)));
  CPPUNIT_ASSERT_EQUAL(2, ne_state.countKingEffect(WHITE, newPosition(3,4)));
  CPPUNIT_ASSERT_EQUAL(2, ne_state.countKingEffect(WHITE, newPosition(4,4)));
}

void EffectTest::testKingCanBeCaptured()
{
  SimpleState state=CsaString(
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
  state_t ne_state(state);
  CPPUNIT_ASSERT(! kingCanBeCaptured(BLACK,ne_state));
  CPPUNIT_ASSERT(! kingCanBeCaptured(WHITE,ne_state));
  ApplyMoveOfTurn::doMove(ne_state, newMove(newPosition(8,1),newPosition(7,1),PPAWN,PTYPE_EMPTY,false,BLACK));
  CPPUNIT_ASSERT(! kingCanBeCaptured(BLACK,ne_state));
  CPPUNIT_ASSERT(! kingCanBeCaptured(WHITE,ne_state));
  ApplyMoveOfTurn::doMove(ne_state, newMove(OFFBOARD,newPosition(8,8),PAWN,PTYPE_EMPTY,false,WHITE));
  CPPUNIT_ASSERT(kingCanBeCaptured(BLACK,ne_state));
  CPPUNIT_ASSERT(! kingCanBeCaptured(WHITE,ne_state));
  ApplyMoveOfTurn::doMove(ne_state, newMove(newPosition(7,1),newPosition(8,1),PPAWN,PTYPE_EMPTY,false,BLACK));
  CPPUNIT_ASSERT(kingCanBeCaptured(BLACK,ne_state));
  CPPUNIT_ASSERT(! kingCanBeCaptured(WHITE,ne_state));
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
