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
  CPPUNIT_TEST_SUITE_END();
public:
  void testRepetition();
};

CPPUNIT_TEST_SUITE_REGISTRATION(GameStateTest);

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
