#include "osl/game_playing/gnuShogiClient.h"
#include "osl/game_playing/recordTracer.h"
#include "osl/game_playing/bookPlayer.h"
#include "osl/game_playing/gameState.h"
#include "osl/game_playing/csaLogger.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>
#include <sstream>

using namespace osl;
using namespace osl::game_playing;

class GnuShogiClientTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(GnuShogiClientTest);
  CPPUNIT_TEST(testUndo);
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
    std::ostringstream log;
    CsaLogger *logger = new CsaLogger(log);
    std::istringstream is("7g7f\n");
    std::ostringstream os;

    GnuShogiClient client(0, &white, logger, is, os);
    client.setComputerPlayer(WHITE, true);
    client.run();
    CPPUNIT_ASSERT_EQUAL(std::string("1. 7g7f 149800\n" "1. ... 3c3d 149900\n"), os.str());
  }
};

CPPUNIT_TEST_SUITE_REGISTRATION(GnuShogiClientTest);

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
