#include "osl/checkmate/h_estimator/effectKing24.h"
#include "osl/checkmate/h_estimator/slowEval.h"
#include "osl/record/csaString.h"
#include "osl/random.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

using namespace osl;
using namespace osl::checkmate;
using namespace osl::checkmate::h_estimator;

class EstimatorEffectKing24Test : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(EstimatorEffectKing24Test);
  CPPUNIT_TEST(testAttackH);
  CPPUNIT_TEST_SUITE_END();
public:
  void testAttackH();
};

CPPUNIT_TEST_SUITE_REGISTRATION(EstimatorEffectKing24Test);

void EstimatorEffectKing24Test::testAttackH()
{
  for (int i=0; i<EffectKing24::wlength; ++i)
  {
    EffectKing24::proof_weights[i] = abs(osl::random() % 4) / 16.0;
    EffectKing24::disproof_weights[i] = abs(osl::random() % 4) / 16.0;
  }
  EffectKing24::proof_intercept = abs(osl::random() % 4) / 16.0;
  EffectKing24::disproof_intercept = abs(osl::random() % 4) / 16.0;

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
  SlowEval::eval.reset(new h_seed::EffectKing24());
  SlowEval::attack_proof 
    = LinearWeights(&EffectKing24::proof_weights[0],
		    EffectKing24::proof_intercept,
		    EffectKing24::max);
  SlowEval::attack_disproof
    = LinearWeights(&EffectKing24::disproof_weights[0],
		     EffectKing24::disproof_intercept,
		     EffectKing24::max);
  
  const Move move = newDrop(newPosition(3,1), BISHOP, BLACK);
  unsigned int slow_proof, slow_disproof;
  SlowEval::attackH(BLACK, state, move, slow_proof, slow_disproof);
  
  unsigned int proof, disproof;
  EffectKing24::attackH(BLACK, state, move, proof, disproof);

  CPPUNIT_ASSERT_EQUAL(slow_proof, proof);
  CPPUNIT_ASSERT_EQUAL(slow_disproof, disproof);

  CPPUNIT_ASSERT(slow_proof > 1);	// 1 だとテストにならないので．
  CPPUNIT_ASSERT(slow_disproof > 1);
  CPPUNIT_ASSERT(slow_proof    < (unsigned int)EffectKing24::max);
  CPPUNIT_ASSERT(slow_disproof < (unsigned int)EffectKing24::max);
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
