#include "osl/checkmate/h_estimator/nearKing24.h"
#include "osl/checkmate/h_estimator/slowEval.h"
#include "osl/record/csaString.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>
#include <sstream>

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
			      "P+00KA00KY00FU00FU00FU00FU\n"
			      "P-00KI00KI00KE00KE00KY\n"
			      "+\n").getInitialState());
  const NearKing24 n(state, BLACK);
  SlowEval::eval.reset(new NearKing24Squares());
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
