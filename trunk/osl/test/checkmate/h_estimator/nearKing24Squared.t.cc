#include "osl/checkmate/h_estimator/nearKing24Squared.h"
#include "osl/checkmate/h_estimator/slowEval.h"
#include "osl/record/csaString.h"
#include "osl/record/csaRecord.h"
#include "osl/random.h"
#include "osl/applyMove.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>
#include <fstream>
#include <iostream>

using namespace osl;
using namespace osl::checkmate;
using namespace osl::checkmate::h_seed;
using namespace osl::checkmate::h_estimator;

class EstimatorNearKing24SquaredTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(EstimatorNearKing24SquaredTest);
  CPPUNIT_TEST(testAttackH);
  CPPUNIT_TEST(testAttackHFiles);
  CPPUNIT_TEST_SUITE_END();
public:
  EstimatorNearKing24SquaredTest()
  {
    for (int i=0; i<NearKing24Squared::wlength; ++i)
    {
      NearKing24Squared::proof_weights[i] = abs(osl::random() % 4) / 8192.0;
      NearKing24Squared::disproof_weights[i] = abs(osl::random() % 4) / 8192.0;
    }
    NearKing24Squared::proof_intercept = abs(osl::random() % 4) / 8192.0;
    NearKing24Squared::disproof_intercept = abs(osl::random() % 4) / 8192.0;

    SlowEval::eval.reset(new NearKing24Squares());
    SlowEval::attack_proof 
      = LinearWeights(&NearKing24Squared::proof_weights[0],
		      NearKing24Squared::proof_intercept,
		      NearKing24Squared::max);
    SlowEval::attack_disproof
      = LinearWeights(&NearKing24Squared::disproof_weights[0],
		      NearKing24Squared::disproof_intercept,
		      NearKing24Squared::max);
  }
  /** @return out-of-range */
  bool compareAttackH(NumEffectState& state, Move move)
  {
    unsigned int slow_proof, slow_disproof;
    SlowEval::attackH(BLACK, state, move, slow_proof, slow_disproof);
  
    unsigned int proof, disproof;
    NearKing24Squared::attackH(BLACK, state, move, proof, disproof);

    CPPUNIT_ASSERT_EQUAL(slow_proof, proof);
    CPPUNIT_ASSERT_EQUAL(slow_disproof, disproof);

    return ! ((slow_proof > 1)	// 1 だとテストにならないので．
	      && (slow_disproof > 1)
	      && (slow_proof    < (unsigned int)NearKing24Squared::max)
	      && (slow_disproof < (unsigned int)NearKing24Squared::max));
  }
  //
  void testAttackH();
  void testAttackHFiles();
};

CPPUNIT_TEST_SUITE_REGISTRATION(EstimatorNearKing24SquaredTest);

void EstimatorNearKing24SquaredTest::testAttackH()
{
  NumEffectState state(CsaString(
			      "P1+RY *  *  *  *  *  * -KE-KY\n"
			      "P2 *  *  * +GI * -KI-KI-OU *\n"
			      "P3 *  * +TO *  *  * -GI-FU-FU\n"
			      "P4-FU * -UM * -FU * -FU *  *\n"
			      "P5 *  * +GI *  * -FU * +FU+FU\n"
			      "P6+FU+OU+GI+FU+FU * +FU *  *\n"
			      "P7 * +FU * +KE *  *  *  *  *\n"
			      "P8 *  *  *  *  *  *  *  *  * \n"
			      "P9-RY *  *  *  *  *  *  * +KY\n"
			      "P+00KA00KE00KI00KY00FU00FU\n"
			      "P-00KI00KE00KY00FU00FU\n"
			      "+\n").getInitialState());
  const NearKing24 n(state, BLACK);
  
  const Move move = newDrop(newPosition(3,1), BISHOP, BLACK);
  compareAttackH(state, move);
}

void EstimatorNearKing24SquaredTest::testAttackHFiles()
{
  extern bool isShortTest;
  std::ifstream ifs(CSAFILES "/FILES");
  CPPUNIT_ASSERT(ifs);
  int i=0;
  int count=100;
  if (isShortTest)
    count=10;
  std::string filename;
  int total = 0, out_of_range = 0;
  while ((ifs >> filename) && (++i<count)) 
  {
    if (filename == "") 
      break;
    if (! isShortTest)
      std::cerr << filename << " ";

    const std::string full_filename = CSAFILES "/" + filename;
    Record rec=CsaFile(full_filename).getRecord();
    NumEffectState state(rec.getInitialState());
    const vector<osl::Move> moves=rec.getMoves();
    for (size_t i=0; i<moves.size()-1; ++i)
    {
      if (i > 30)
      {
	++total;
	out_of_range += compareAttackH(state, moves[i]);
      }
      ApplyMoveOfTurn::doMove(state, moves[i]);
    }
    if (! isShortTest)
      std::cerr << total << " " << out_of_range << "\n";
    CPPUNIT_ASSERT(out_of_range < total);
  }
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
