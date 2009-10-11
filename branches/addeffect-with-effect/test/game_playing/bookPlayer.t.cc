#include "osl/game_playing/bookPlayer.h"
#include "osl/game_playing/gameState.h"
#include "osl/game_playing/recordTracer.h"
#include "osl/sennichite.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>
#include <sstream>

using namespace osl;
using namespace osl::game_playing;

class BookPlayerTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(BookPlayerTest);
  CPPUNIT_TEST(testUndo);
  CPPUNIT_TEST(testLimit);
  CPPUNIT_TEST_SUITE_END();
public:
  void testUndo() 
  {
    vector<Move> moves;
    const Move m76fu(Position(7,7),Position(7,6),PAWN,PTYPE_EMPTY,false,BLACK);
    const Move m34fu(Position(3,3),Position(3,4),PAWN,PTYPE_EMPTY,false,WHITE);

    moves.push_back(m76fu);
    moves.push_back(m34fu);
    
    BookPlayer white(new RecordTracer(moves), new ResignPlayer());
    GameState state((SimpleState(HIRATE)));

    white.pushMove(m76fu);
    state.pushMove(m76fu);
    CPPUNIT_ASSERT_EQUAL(m34fu, white.selectBestMove(state, 20, 10, 0).move);
    
    white.popMove();

    white.pushMove(m76fu);
    CPPUNIT_ASSERT_EQUAL(m34fu, white.selectBestMove(state, 20, 10, 0).move);

    white.pushMove(m34fu);
    state.pushMove(m34fu);

    const Move m26fu(Position(2,7),Position(2,6),PAWN,PTYPE_EMPTY,false,BLACK);
    white.pushMove(m26fu);
    state.pushMove(m26fu);
    CPPUNIT_ASSERT_EQUAL(Move::INVALID(), 
			 white.selectBestMove(state, 20, 10, 0).move);
  }
  void testLimit()
  {
    vector<Move> moves;
    const Move m76fu(Position(7,7),Position(7,6),PAWN,PTYPE_EMPTY,false,BLACK);
    const Move m34fu(Position(3,3),Position(3,4),PAWN,PTYPE_EMPTY,false,WHITE);

    moves.push_back(m76fu);
    moves.push_back(m34fu);

    BookPlayer player(new RecordTracer(moves), new ResignPlayer());
    CPPUNIT_ASSERT(player.bookAvailable());

    player.pushMove(m76fu);

    CPPUNIT_ASSERT(player.bookAvailable());
    
    player.setBookLimit(0);

    CPPUNIT_ASSERT(! player.bookAvailable());
  }
};

CPPUNIT_TEST_SUITE_REGISTRATION(BookPlayerTest);

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
