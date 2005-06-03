#include "osl/checkmate/h_estimator/nearKing24.h"
#include "osl/checkmate/h_estimator/slowEval.h"
#include "osl/record/csaString.h"
#include "osl/record/csaRecord.h"
#include "osl/misc/random.h"
#include "osl/apply_move/applyMove.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>
#include <fstream>
#include <iostream>

using namespace osl;
using namespace osl::checkmate;
using namespace osl::checkmate::h_estimator;

class EstimatorNearKing24Test : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(EstimatorNearKing24Test);
  CPPUNIT_TEST(testAttackH);
  CPPUNIT_TEST(testAttackHFiles);
  CPPUNIT_TEST_SUITE_END();
public:
  void setUp()
  {
    for (int i=0; i<NearKing24::wlength; ++i)
    {
      NearKing24::proof_weights[i] = abs(osl::random() % 4) / 256.0;
      NearKing24::disproof_weights[i] = abs(osl::random() % 4) / 378.0;
    }
    NearKing24::proof_intercept = -1.9;
    NearKing24::disproof_intercept = -2.4;

    SlowEval::eval.reset(new h_seed::NearKing24Linear());
    SlowEval::attack_proof 
      = LinearWeights(&NearKing24::proof_weights[0],
		      NearKing24::proof_intercept,
		      NearKing24::max);
    SlowEval::attack_disproof
      = LinearWeights(&NearKing24::disproof_weights[0],
		      NearKing24::disproof_intercept,
		      NearKing24::max);
  }
  /** @return out-of-range */
  bool compareAttackH(NumEffectState& state, Move move)
  {
    unsigned int slow_proof, slow_disproof;
    SlowEval::attackH(BLACK, state, move, slow_proof, slow_disproof);
  
    unsigned int proof, disproof;
    NearKing24::attackH(BLACK, state, move, proof, disproof);

    CPPUNIT_ASSERT_EQUAL(slow_proof, proof);
    CPPUNIT_ASSERT_EQUAL(slow_disproof, disproof);
#if 0
    std::cerr << "p " << slow_proof << " " << proof << "\n";
    std::cerr << "d " << slow_disproof << " " << disproof << "\n";
#endif
    return ! (((slow_proof > 1)	// 1 だとテストにならないので．
	       && (slow_proof    < (unsigned int)NearKing24::max))
	      || ((slow_disproof > 1)
		  && (slow_disproof < (unsigned int)NearKing24::max)));
  }
  //
  void testAttackH();
  void testAttackHFiles();
};

CPPUNIT_TEST_SUITE_REGISTRATION(EstimatorNearKing24Test);

void EstimatorNearKing24Test::testAttackH()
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
  
  const Move move = Move(Position(3,1), BISHOP, BLACK);
  compareAttackH(state, move);
}

void EstimatorNearKing24Test::testAttackHFiles()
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
    if ((! isShortTest) || (! (out_of_range < total)))
    {
      std::cerr << total << " " << out_of_range << "\n";
    }
    CPPUNIT_ASSERT(out_of_range < total);
  }
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
