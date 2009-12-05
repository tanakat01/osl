#include "osl/rating/feature/checkmate.h"
#include "osl/record/csaRecord.h"
#include "osl/record/csaString.h"
#include "osl/state/numEffectState.h"
#include "osl/move_generator/legalMoves.h"
#include "osl/container/moveVector.h"
#include "osl/apply_move/applyMove.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>
using namespace osl;
using namespace osl::rating;

class ThreatmateTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(ThreatmateTest);
  CPPUNIT_TEST(testFile);
  CPPUNIT_TEST_SUITE_END();
public:
  void testFile();
  static void testPosition(const NumEffectState& state);
};


CPPUNIT_TEST_SUITE_REGISTRATION(ThreatmateTest);

void ThreatmateTest::testPosition(const NumEffectState& state)
{
  if (state.inCheck())
    return;
  if (ImmediateCheckmate::hasCheckmateMove(state.getTurn(), state))
    return;
  MoveVector moves;
  LegalMoves::generate(state, moves);
  for (size_t i=0; i<moves.size(); ++i) {
    NumEffectState next(state);
    ApplyMoveOfTurn::doMove(next, moves[i]);
    if (next.inCheck())
      continue;
    if (! ImmediateCheckmate::hasCheckmateMove(state.getTurn(), next))
      continue;
    if (! Threatmate::isCandidate(state, moves[i]))
      std::cerr << state << moves[i] << "\n";
    CPPUNIT_ASSERT(Threatmate::isCandidate(state, moves[i]));
  }
}

void ThreatmateTest::testFile() 
{
  std::ifstream ifs(OslConfig::testCsaFile("FILES"));
  CPPUNIT_ASSERT(ifs);
  std::string filename;
  for(int i=0;i<100 && (ifs >> filename) ; i++){
    const Record record=CsaFile(OslConfig::testCsaFile(filename)).getRecord();
    NumEffectState state(record.getInitialState());
    const vector<Move> moves=record.getMoves();
    for (size_t i=0; i<moves.size(); ++i) {
      testPosition(state);
      ApplyMoveOfTurn::doMove(state, moves[i]);
    }
  }
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
