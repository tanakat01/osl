#include "osl/game_playing/gameState.h"
#include "osl/sennichite.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

using namespace osl;
using namespace game_playing;

class GameStateTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(GameStateTest);
  CPPUNIT_TEST(testRepetition);
  CPPUNIT_TEST(testCanPopMove);
  CPPUNIT_TEST_SUITE_END();
public:
  void testRepetition();
  void testCanPopMove();
};

CPPUNIT_TEST_SUITE_REGISTRATION(GameStateTest);

void GameStateTest::testCanPopMove()
{
  SimpleState initialState(HIRATE);
  GameState state(initialState);
  CPPUNIT_ASSERT(! state.canPopMove());
  const Move m76(Position(7,7),Position(7,6),PAWN,PTYPE_EMPTY,false,BLACK);
  state.pushMove(m76);
  CPPUNIT_ASSERT(state.canPopMove());
  CPPUNIT_ASSERT_EQUAL(initialState, state.getInitialState());
  
  boost::shared_ptr<GameState> state_clone = state.clone();
  CPPUNIT_ASSERT(! state_clone->canPopMove());
  const Move m84(Position(8,3),Position(8,4),PAWN,PTYPE_EMPTY,false,WHITE);
  state_clone->pushMove(m84);
  CPPUNIT_ASSERT(state_clone->canPopMove());

  CPPUNIT_ASSERT_EQUAL(m84, state_clone->popMove());
  CPPUNIT_ASSERT_EQUAL(m76, state.popMove());
  CPPUNIT_ASSERT_EQUAL(initialState, state_clone->getInitialState());
}

void GameStateTest::testRepetition()
{
  GameState state((SimpleState(HIRATE)));
  const Move m48(Position(3,9),Position(4,8),SILVER,PTYPE_EMPTY,false,BLACK);
  const Move m39(Position(4,8),Position(3,9),SILVER,PTYPE_EMPTY,false,BLACK);
  const Move m42(Position(3,1),Position(4,2),SILVER,PTYPE_EMPTY,false,WHITE);
  const Move m31(Position(4,2),Position(3,1),SILVER,PTYPE_EMPTY,false,WHITE);

  CPPUNIT_ASSERT_EQUAL(Sennichite::NORMAL(), state.pushMove(m48));
  CPPUNIT_ASSERT_EQUAL(Sennichite::NORMAL(), state.pushMove(m42));
  CPPUNIT_ASSERT_EQUAL(Sennichite::NORMAL(), state.pushMove(m39));
  CPPUNIT_ASSERT_EQUAL(Sennichite::NORMAL(), state.pushMove(m31));
  
  CPPUNIT_ASSERT_EQUAL(Sennichite::NORMAL(), state.pushMove(m48));
  CPPUNIT_ASSERT_EQUAL(Sennichite::NORMAL(), state.pushMove(m42));
  CPPUNIT_ASSERT_EQUAL(Sennichite::NORMAL(), state.pushMove(m39));
  CPPUNIT_ASSERT_EQUAL(Sennichite::NORMAL(), state.pushMove(m31));

  CPPUNIT_ASSERT_EQUAL(Sennichite::NORMAL(), state.pushMove(m48));
  CPPUNIT_ASSERT_EQUAL(Sennichite::NORMAL(), state.pushMove(m42));
  CPPUNIT_ASSERT_EQUAL(Sennichite::NORMAL(), state.pushMove(m39));
  CPPUNIT_ASSERT_EQUAL(Sennichite::DRAW(), state.pushMove(m31));
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
