#include "osl/move_generator/escape.h"
#include "osl/move_generator/allMoves.h"
#include "osl/move_action/store.h"
#include "osl/move_classifier/safeMove.h"
#include "osl/record/csa.h"
#include "osl/record/csaString.h"
#include "osl/moveVector.h"
#include "osl/numEffectState.h"
#include "osl/doUndoMoveLock.h"

// typedef osl::SimpleState test_state_t;
typedef osl::NumEffectState test_state_t;

#include <algorithm>
#include <iostream>
#include <fstream>
#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

class EscapeMovesTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE( EscapeMovesTest );
  CPPUNIT_TEST(testBug);
  CPPUNIT_TEST(testValid);
  CPPUNIT_TEST(testCapture);
  CPPUNIT_TEST(testEscape);
  CPPUNIT_TEST(testBlocking);
  CPPUNIT_TEST(testMoveMember);
  CPPUNIT_TEST_SUITE_END();
private:
  osl::SimpleState state;
public:
  void setUp();
  void testBug();
  void testValid();
  void testCapture();
  void testEscape();
  void testBlocking();
  void testMoveMember();
};

CPPUNIT_TEST_SUITE_REGISTRATION(EscapeMovesTest);

using namespace osl;
using namespace osl::move_action;
using namespace osl::move_generator;
extern bool isShortTest;

void assertSafe(const SimpleState& state, const MoveVector& moves)
{
  if (! isShortTest)
    std::cerr << moves;
  for (size_t i=0; i<moves.size(); ++i)
  {
    CPPUNIT_ASSERT((move_classifier::SafeMove<BLACK>::isSafeMove
		    (state, getPtype(moves[i]), getFrom(moves[i]),
		     getTo(moves[i]))));
  }
}

void EscapeMovesTest::testBug()
{
  SimpleState state = CsaString(
    "P1-KY *  *  *  *  *  *  * +UM\n"
    "P2 * +KI *  * +HI *  *  * -KY\n"
    "P3 *  * -KE *  *  *  *  *  * \n"
    "P4-FU-OU *  * -KI *  * -FU-FU\n"
    "P5 * +KE-GI-FU *  *  * +KE * \n"
    "P6+FU+OU *  * +FU+FU *  * +FU\n"
    "P7 *  *  *  * +GI *  *  *  * \n"
    "P8 *  *  *  *  *  *  * +HI * \n"
    "P9+KY *  * -UM *  *  *  * +KY\n"
    "P+00FU00FU00FU00FU00FU00FU00FU00FU00KI\n"
    "P-00FU00FU00KE00GI00GI00KI\n"
    "+\n").getInitialState();
  test_state_t eState(state);
  const Position kingPosition = newPosition(8,6);
  Liberty8<BLACK> liberty(state, kingPosition);
  CPPUNIT_ASSERT_EQUAL(2, liberty.count());
  {
    NearMask nearMask=liberty.getMask();
    /*
     * 以下のルーチンは8個の条件文の方が速いかもしれない
     */
    while (nearMask!=0)
    {
      int i=bsf(nearMask);
      nearMask&=~(1<<i);
      Direction dir=static_cast<Direction>(i);
      Offset offset=directionTable.getOffset<BLACK>(dir);
      if (!isShortTest)
	std::cerr << kingPosition - offset << "\n";
    }
  }
  
  MoveVector moves;
  Store store(moves);

  typedef move_action::NotKingOpenFilter<BLACK,test_state_t,Store>
    safe_action_t;
  safe_action_t safe(eState,store);
  Escape<BLACK,test_state_t,Store>::
    generateCaptureKing(eState,state.getPieceAt(kingPosition),
			newPosition(7,5), safe);
  assertSafe(eState, moves);
  moves.clear();

  Escape<BLACK,test_state_t,Store>::
    generateEscape<KING>(eState,state.getPieceAt(kingPosition),store);
  assertSafe(eState, moves);
  CPPUNIT_ASSERT_EQUAL((size_t)2, moves.size());

  moves.clear();
  Escape<BLACK,test_state_t,Store>::
    generateKingEscape(eState,MOVE_INVALID,store);
  assertSafe(eState, moves);
  CPPUNIT_ASSERT_EQUAL((size_t)2, moves.size());
}


void EscapeMovesTest::setUp(){
  state=CsaString(
"P1+NY *  *  *  *  * -OU * -KY\n"
"P2 * +TO *  *  * -GI-KI *  *\n"
"P3 * -RY *  * +UM * -KI-FU-FU\n"
"P4 *  * +FU-FU *  *  *  *  *\n"
"P5+KE * -KE * +FU *  * +FU *\n"
"P6 *  *  * +FU+GI-FU *  * +FU\n"
"P7+KE * -UM *  *  *  *  *  *  *\n"
"P8 *  *  *  *  *  *  *  *  * \n"
"P9 * +OU * -GI *  *  *  * -NG\n"
"P+00HI00KI00KE00KY00FU00FU00FU00FU00FU00FU\n"
"P-00KI00KY00FU00FU\n"
"P-00AL\n"
"+\n"
).getInitialState();
}


template<typename State>
static void testValid(SimpleState& state){
  {
    SimpleState state1=CsaString(
"P1-KY-KE-GI-KI-OU * -GI-KE-KY\n"
"P2 *  *  *  *  *  * -KI *  * \n"
"P3-FU * -FU-FU-FU-FU *  * -FU\n"
"P4 *  * +HI *  *  *  *  *  * \n"
"P5 *  *  *  *  *  *  *  *  * \n"
"P6 *  *  *  *  *  *  *  *  * \n"
"P7+FU * +FU+FU+FU+FU+FU * +FU\n"
"P8 * +GI+KI *  *  *  *  *  * \n"
"P9+KY+KE *  * +OU+KI+GI+KE+KY\n"
"P+00FU\n"
"P+00FU\n"
"P-00FU\n"
"P-00FU\n"
"P-00FU\n"
"P+00KA\n"
"P-00KA\n"
"P+00HI\n"
"-\n"
).getInitialState();
    test_state_t eState(state1);
    MoveVector moves;
    Store store(moves);
    Escape<WHITE,test_state_t::effect_state_t,Store >::
      generateMoves(eState,eState.getPieceAt(newPosition(7,3)),eState.getPieceAt(newPosition(7,4)),store);
    {
      size_t origSize=moves.size();
      moves.unique();
      CPPUNIT_ASSERT_EQUAL(origSize,moves.size());
    }
    
    CPPUNIT_ASSERT(moves.isMember(newMove(newPosition(7,3),newPosition(7,4),PAWN,ROOK,false,WHITE)));
  }
  {
    SimpleState state1=CsaString(
"P1-KY+RY *  * -FU-OU * -KE-KY\n"
"P2 *  *  *  * +GI-GI-KI *  * \n"
"P3-FU * -FU-FU *  *  *  *  * \n"
"P4 * -FU *  *  * -FU+FU * -FU\n"
"P5 *  *  *  *  *  *  *  *  * \n"
"P6 *  * +FU+FU *  *  *  *  * \n"
"P7+FU+FU+GI *  * +FU+GI * +FU\n"
"P8 *  * +KI * +KI *  *  *  * \n"
"P9+KY+KE * +OU+KE * -HI+KE+KY\n"
"P-00FU\n"
"P-00FU\n"
"P-00FU\n"
"P-00FU\n"
"P-00KI\n"
"P-00KA\n"
"P-00KA\n"
"+\n"
).getInitialState();
    test_state_t eState(state1);
    MoveVector moves;
    Store store(moves);
    Escape<WHITE,test_state_t::effect_state_t,Store >::
      generateMoves(eState,eState.getPieceAt(newPosition(4,1)),eState.getPieceAt(newPosition(5,2)),store);
    CPPUNIT_ASSERT(moves.isMember(newMove(newPosition(4,1),newPosition(5,2),KING,SILVER,false,WHITE)));
    CPPUNIT_ASSERT(moves.isMember(newMove(newPosition(4,1),newPosition(3,1),KING,PTYPE_EMPTY,false,WHITE)));
    // 開き王手になっている
    CPPUNIT_ASSERT(!moves.isMember(newMove(newPosition(5,1),newPosition(5,2),PAWN,SILVER,false,WHITE)));
  }

  test_state_t eState(state);
  MoveVector moves;
  Store store(moves);

  Escape<BLACK,test_state_t::effect_state_t,Store >::
    generateMoves(eState,eState.getPieceAt(newPosition(8,9)),eState.getPieceAt(newPosition(8,3)),store);
    {
      size_t origSize=moves.size();
      moves.unique();
      CPPUNIT_ASSERT_EQUAL(origSize,moves.size());
    }
  //  std::cerr << moves << std::endl;
  for (size_t i=0;i<moves.size();i++)
    CPPUNIT_ASSERT(eState.isValidMove(moves[i]) ||
		   (std::cerr << eState << moves[i] << std::endl,0));
  // 本当に escape になっているかはチェックしない
}

void EscapeMovesTest::testValid(){
  ::testValid<test_state_t>(state);
}

template<typename State>
static void testCapture(SimpleState& state){

  test_state_t eState(state);
  MoveVector moves;
  Store store(moves);
  Escape<BLACK,test_state_t::effect_state_t,Store >::
    generateMoves(eState,eState.getPieceAt(newPosition(8,9)),
		  eState.getPieceAt(newPosition(8,3)),store);
    {
      size_t origSize=moves.size();
      moves.unique();
      CPPUNIT_ASSERT_EQUAL(origSize,moves.size());
    }
  
  CPPUNIT_ASSERT(moves.isMember(newMove(newPosition(9,5),newPosition(8,3),PKNIGHT,PROOK,true,BLACK)));
  CPPUNIT_ASSERT(moves.isMember(newMove(newPosition(9,5),newPosition(8,3),KNIGHT,PROOK,false,BLACK)));
  CPPUNIT_ASSERT(moves.isMember(newMove(newPosition(8,2),newPosition(8,3),PPAWN,PROOK,false,BLACK)));
}

void EscapeMovesTest::testCapture(){
  ::testCapture<test_state_t>(state);
}

/**
 * 当たりをつけられている駒を逃げる手を生成する
 */
template<typename State>
static void testEscape(SimpleState& state){
  test_state_t eState(state);
  MoveVector moves;
  Store store(moves);
  Escape<BLACK,test_state_t::effect_state_t,Store >::
    generateMoves(eState,eState.getPieceAt(newPosition(8,9)),
		  eState.getPieceAt(newPosition(8,3)),store);
    {
      size_t origSize=moves.size();
      moves.unique();
      CPPUNIT_ASSERT_EQUAL(origSize,moves.size());
    }
  // std::cerr << moves << std::endl;
  // valid escape
  CPPUNIT_ASSERT(moves.isMember(newMove(newPosition(8,9),newPosition(9,8),KING,PTYPE_EMPTY,false,BLACK)));
  CPPUNIT_ASSERT(moves.isMember(newMove(newPosition(8,9),newPosition(7,9),KING,PTYPE_EMPTY,false,BLACK)));
  // 
  CPPUNIT_ASSERT(!moves.isMember(newMove(newPosition(8,9),newPosition(9,9),KING,PTYPE_EMPTY,false,BLACK)));
  //
  CPPUNIT_ASSERT(eState.hasEffectBy(WHITE,newPosition(8,8)));
  CPPUNIT_ASSERT(!moves.isMember(newMove(newPosition(8,9),newPosition(8,8),KING,PTYPE_EMPTY,false,BLACK)));
  CPPUNIT_ASSERT(!moves.isMember(newMove(newPosition(8,9),newPosition(7,8),KING,PTYPE_EMPTY,false,BLACK)));
}

void EscapeMovesTest::testEscape(){
  ::testEscape<test_state_t>(state);
}


template<typename State>
static void testBlocking(SimpleState& state){
  test_state_t eState(state);
  MoveVector moves;
  Store store(moves);
  Escape<BLACK,test_state_t::effect_state_t,Store >::
    generateMoves(eState,eState.getPieceAt(newPosition(8,9)),
		  eState.getPieceAt(newPosition(8,3)),store);
    {
      size_t origSize=moves.size();
      moves.unique();
      CPPUNIT_ASSERT_EQUAL(origSize,moves.size());
    }
  
  CPPUNIT_ASSERT(moves.isMember(newMove(newPosition(9,7),newPosition(8,5),KNIGHT,PTYPE_EMPTY,false,BLACK)));
  //
  CPPUNIT_ASSERT(!moves.isMember(newMove(newPosition(9,8),newPosition(8,8),KING,PTYPE_EMPTY,false,BLACK)));
  CPPUNIT_ASSERT(moves.isMember(newDrop(newPosition(8,4),PAWN,BLACK)));
  CPPUNIT_ASSERT(moves.isMember(newDrop(newPosition(8,5),PAWN,BLACK)));
  CPPUNIT_ASSERT(moves.isMember(newDrop(newPosition(8,6),PAWN,BLACK)));
  CPPUNIT_ASSERT(moves.isMember(newDrop(newPosition(8,7),PAWN,BLACK)));
  CPPUNIT_ASSERT(moves.isMember(newDrop(newPosition(8,8),PAWN,BLACK)));
  CPPUNIT_ASSERT(moves.isMember(newDrop(newPosition(8,4),LANCE,BLACK)));
  CPPUNIT_ASSERT(moves.isMember(newDrop(newPosition(8,5),LANCE,BLACK)));
  CPPUNIT_ASSERT(moves.isMember(newDrop(newPosition(8,6),LANCE,BLACK)));
  CPPUNIT_ASSERT(moves.isMember(newDrop(newPosition(8,7),LANCE,BLACK)));
  CPPUNIT_ASSERT(moves.isMember(newDrop(newPosition(8,8),LANCE,BLACK)));
  CPPUNIT_ASSERT(moves.isMember(newDrop(newPosition(8,4),KNIGHT,BLACK)));
  CPPUNIT_ASSERT(moves.isMember(newDrop(newPosition(8,5),KNIGHT,BLACK)));
  CPPUNIT_ASSERT(moves.isMember(newDrop(newPosition(8,6),KNIGHT,BLACK)));
  CPPUNIT_ASSERT(moves.isMember(newDrop(newPosition(8,7),KNIGHT,BLACK)));
  CPPUNIT_ASSERT(moves.isMember(newDrop(newPosition(8,8),KNIGHT,BLACK)));
  CPPUNIT_ASSERT(moves.isMember(newDrop(newPosition(8,4),GOLD,BLACK)));
  CPPUNIT_ASSERT(moves.isMember(newDrop(newPosition(8,5),GOLD,BLACK)));
  CPPUNIT_ASSERT(moves.isMember(newDrop(newPosition(8,6),GOLD,BLACK)));
  CPPUNIT_ASSERT(moves.isMember(newDrop(newPosition(8,7),GOLD,BLACK)));
  CPPUNIT_ASSERT(moves.isMember(newDrop(newPosition(8,8),GOLD,BLACK)));
  {
  SimpleState state1=CsaString(
"P1-KY-KE-GI-KI-OU * -GI-KE-KY\n"
"P2 *  *  *  *  *  * -KI-KA * \n"
"P3-FU * -FU-FU-FU-FU *  * -FU\n"
"P4 *  *  *  *  *  * +HI *  * \n"
"P5 *  *  *  *  *  *  *  *  * \n"
"P6 * -HI+FU *  *  *  *  *  * \n"
"P7+FU *  * +FU+FU+FU+FU * +FU\n"
"P8 * +KA+KI *  *  *  *  *  * \n"
"P9+KY+KE+GI * +OU+KI+GI+KE+KY\n"
"P+00FU\n"
"P+00FU\n"
"P+00FU\n"
"P-00FU\n"
"P-00FU\n"
"-\n"
).getInitialState();
  moves.clear();
  test_state_t eState1(state1);
  Escape<WHITE,test_state_t::effect_state_t,Store >::
    generateMoves(eState1,eState1.getPieceAt(newPosition(3,2)),
		  eState1.getPieceAt(newPosition(3,4)),store);
    {
      size_t origSize=moves.size();
      moves.unique();
      CPPUNIT_ASSERT_EQUAL(origSize,moves.size());
    }
  CPPUNIT_ASSERT(moves.isMember(newDrop(newPosition(3,3),PAWN,WHITE)) ||
		 (std::cerr << eState1 << moves << std::endl,0));
  }
}
// 
void EscapeMovesTest::testBlocking(){
  ::testBlocking<test_state_t>(state);
}

template<typename State>
static void testMoveFile(const std::string& fileName){
  Record rec=CsaFile(fileName).getRecord();
  SimpleState state=rec.getInitialState();
  test_state_t neState(state);
  std::vector<osl::Move> moves=rec.getMoves();
  for (unsigned int i=0;i<moves.size();i++){
    MoveVector allMoves;
    Store store(allMoves);
    //    std::cerr << "Before AllGene: " << neState.pawnMask[0] << "," << neState.pawnMask[1] << std::endl;
    AllMoves<PawnMaskState,Store>::
      generateMoves(neState.getTurn(),neState,store);
    //    std::cerr << "After AllGene: " << neState.pawnMask[0] << "," << neState.pawnMask[1] << std::endl;
    {
      size_t origSize=allMoves.size();
      allMoves.unique();
      CPPUNIT_ASSERT_EQUAL(origSize,allMoves.size());
    }
    for (int num=0;num<40;num++){
      Piece p=neState.getPieceOf(num);
      if (isOnBoard(p) && getOwner(p)==neState.getTurn()){
	Position pos=getPosition(p);
	if (neState.hasEffectBy(alt(neState.getTurn()),pos)){
	  //
	  Piece p1=neState.hasEffectPiece(alt(neState.getTurn()),pos);
	  bool canSelfCapture=neState.hasEffectBy(alt(neState.getTurn()),getPosition(p1));
	  //
	  MoveVector escapeMoves;
	  Store storeEscape(escapeMoves);
	  //	  std::cerr << "Before GenEscape: " << pos << neState.pawnMask[0] << "," << neState.pawnMask[1] << std::endl;
	  if(neState.getTurn()==BLACK)
	    Escape<BLACK,test_state_t::effect_state_t,Store >::
	      generateMoves(neState,p,p1,storeEscape);
	  else
	    Escape<WHITE,test_state_t::effect_state_t,Store >::
	      generateMoves(neState,p,p1,storeEscape);
	  //	  std::cerr << "After GenEscape: " << pos << neState.pawnMask[0] << "," << neState.pawnMask[1] << std::endl;
	  // 逃げる手は全部生成する
	  for (size_t i=0;i<allMoves.size();i++)
	  {
	    DoUndoMoveLock lock(neState, allMoves[i]);
	    //	    std::cerr << "InMoveLock: " << allMoves[i] << neState.pawnMask[0] << "," << neState.pawnMask[1] << std::endl;
	    if (!neState.hasEffectBy(neState.getTurn(),
				    getPosition(neState.getPieceOf(num))))
	    {
	      CPPUNIT_ASSERT(escapeMoves.isMember(allMoves[i]) ||
			     (std::cerr << std::endl << neState << allMoves[i] << std::endl << escapeMoves << p << std::endl << p1 << std::endl << canSelfCapture << std::endl,0));
	    }
	  }
	  // 王手の場合は生成した手は全部逃げる手
#if 1
	  // このテストはまだ通らないので後回しにしておく
	  if(getPtype(p)==KING){
	    for (size_t i=0;i<escapeMoves.size();i++){
	      DoUndoMoveLock lock(neState, escapeMoves[i]);
	      CPPUNIT_ASSERT(!neState.
			     hasEffectBy(neState.getTurn(),
					 getPosition(neState.getPieceOf(num)))
			     			     || (std::cout << std::endl << neState << escapeMoves[i] << std::endl << escapeMoves << std::endl,0));
	    }
	  }
#endif
	}
      }
    }
    Move move=moves[i];
    //    std::cerr << "Before : " << neState.pawnMask[0] << "," << neState.pawnMask[1] << std::endl;
    neState.doMove(move);
    //    std::cerr << "After : " << neState.pawnMask[0] << "," << neState.pawnMask[1] << std::endl;
    assert(neState.isConsistent(true) ||
	   (std::cerr << move << std::endl << neState << std::endl,0)
	   );
  }
}

void EscapeMovesTest::testMoveMember(){
  extern bool isShortTest;
  std::ifstream ifs("../data/kifdat/FILES");
  CPPUNIT_ASSERT(ifs);
  int i=0;
  int count=100;
  if (isShortTest) 
      count=10;
  std::string fileName;
  while((ifs >> fileName) && ++i<count){
    if (fileName == "") 
	break;
    testMoveFile<test_state_t>("../data/kifdat/" + fileName);
  }
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
