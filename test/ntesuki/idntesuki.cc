/* idntesuki.cc
 */
#include "osl/ntesuki/idntesuki.h"
#include "osl/hashEffectState.h"
#include "osl/record/csaString.h"
#include "osl/utility/legalMoves.h"
#include "osl/utility/noMoves.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

#include <iostream>

class idNtesukiTest : public CppUnit::TestFixture {
  CPPUNIT_TEST_SUITE(idNtesukiTest);

  CPPUNIT_TEST(test3tesuki);

  CPPUNIT_TEST_SUITE_END();
public:
  void test3tesuki();
};
CPPUNIT_TEST_SUITE_REGISTRATION(idNtesukiTest);

using namespace osl;
using namespace osl::ntesuki;
extern bool isShortTest;
const size_t limit = 400000;

void idNtesukiTest::test3tesuki()
{
  SimpleState state=CsaString(
    "P1-KY-KE-GI-KI-OU-KI-GI-KE-KY\n"
    "P2 * -HI *  *  *  *  * -KA * \n"
    "P3-FU-FU-FU-FU-FU-FU * -FU-FU\n"
    "P4 *  *  *  *  *  * -FU *  * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  * +FU *  *  *  *  *  * \n"
    "P7+FU+FU * +FU+FU+FU+FU+FU+FU\n"
    "P8 * +KA *  *  *  *  * +HI * \n"
    "P9+KY+KE+GI+KI+OU+KI+GI+KE+KY\n"
    "+\n").getInitialState();
  HashEffectState hState(state);
  NtesukiSearcher<HashEffectState, utility::LegalMoves, utility::NoMoves> searcher (limit, !isShortTest);

  Move checkMove = MOVE_INVALID;
  const int ntesuki_num = searcher.search<BLACK> (hState);
  CPPUNIT_ASSERT_EQUAL(ntesuki_num, 3);
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
