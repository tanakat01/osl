#include "osl/checkmate/h_estimator/nearKing24.h"
#include "osl/checkmate/h_estimator/slowEval.h"
#include "osl/record/csaString.h"
#include "osl/random.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

using namespace osl;
using namespace osl::checkmate;
using namespace osl::checkmate::h_seed;
using namespace osl::checkmate::h_estimator;

class EstimatorNearKing24Test : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(EstimatorNearKing24Test);
  CPPUNIT_TEST(testAttackH);
  CPPUNIT_TEST_SUITE_END();
public:
  void testAttackH();
};

CPPUNIT_TEST_SUITE_REGISTRATION(EstimatorNearKing24Test);

void EstimatorNearKing24Test::testAttackH()
{
  for (int i=0; i<NearKing24Estimator2::wlength; ++i)
  {
    NearKing24Estimator2::proof_weights[i] = abs(osl::random() % 4) / 1024.0;
    NearKing24Estimator2::disproof_weights[i] = abs(osl::random() % 4) / 1024.0;
  }
  NearKing24Estimator2::proof_intercept = abs(osl::random() % 4) / 1024.0;
  NearKing24Estimator2::disproof_intercept = abs(osl::random() % 4) / 1024.0;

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
  SlowEval::eval.reset(new NearKing24Squares());
  SlowEval::attack_proof 
    = LinearWeights(&NearKing24Estimator2::proof_weights[0],
		    NearKing24Estimator2::proof_intercept,
		    NearKing24Estimator2::max);
  SlowEval::attack_disproof
    = LinearWeights(&NearKing24Estimator2::disproof_weights[0],
		    NearKing24Estimator2::disproof_intercept,
		    NearKing24Estimator2::max);
  
  const Move move = newDrop(newPosition(3,1), BISHOP, BLACK);
  unsigned int slow_proof, slow_disproof;
  SlowEval::attackH(BLACK, state, move, slow_proof, slow_disproof);
  
  unsigned int proof, disproof;
  NearKing24Estimator2::attackH(BLACK, state, move, proof, disproof);

  CPPUNIT_ASSERT_EQUAL(slow_proof, proof);
  CPPUNIT_ASSERT_EQUAL(slow_disproof, disproof);
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
