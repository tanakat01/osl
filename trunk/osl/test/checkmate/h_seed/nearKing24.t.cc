#include "osl/checkmate/h_seed/nearKing24.h"
#include "osl/record/csaString.h"
#include "osl/stat/sparseInstance.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>
#include <sstream>

using namespace osl;
using namespace osl::checkmate;
using namespace osl::checkmate::h_seed;

class NearKing24Test : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(NearKing24Test);
  CPPUNIT_TEST(testIO);
  CPPUNIT_TEST_SUITE_END();
public:
  void testIO();
};

CPPUNIT_TEST_SUITE_REGISTRATION(NearKing24Test);

void NearKing24Test::testIO()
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
  std::ostringstream os;
  os << n;
  const std::string expected =
    "0 1 2 0 2 0 0 	4 1 0 0 0 1 0 	86  0 0  0 0  0 1  0 1  -15 0  12 0  0 0  10 0  0 1  -15 0  10 0  13 0  10 2  -15 0  0 1  13 1  0 1  0 1  -15 0  0 1  -10 0  0 1  -6 0  -15 0  1350 ";
  CPPUNIT_ASSERT_EQUAL(expected, os.str());

  const stat::SparseInstance a = n.make_instance();
  CPPUNIT_ASSERT_EQUAL((size_t)42, a.size());

  const stat::SparseInstance a2 = n.make_instance2(a);
  CPPUNIT_ASSERT_EQUAL(a.size()*(a.size()+1)/2, a2.size());
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
