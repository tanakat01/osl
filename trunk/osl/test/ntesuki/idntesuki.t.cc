/* idntesuki.cc
 */
#include "osl/ntesuki/idntesuki.h"
#include "osl/hashEffectState.h"
#include "osl/record/csaString.h"
#include "osl/utility/legalMoves.h"
#include "osl/utility/noMoves.h"
#include "osl/move_generator/escape.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

#include <iostream>

class idNtesukiTest : public CppUnit::TestFixture {
  CPPUNIT_TEST_SUITE(idNtesukiTest);

  CPPUNIT_TEST(test0tesuki);
  CPPUNIT_TEST(test1tesuki);
  CPPUNIT_TEST(test3tesuki);
  //CPPUNIT_TEST(test2tesukiWithEscape);

  CPPUNIT_TEST_SUITE_END();
public:
  void test0tesuki();
  void test1tesuki();
  void test3tesuki();
  //void test2tesukiWithEscape();
};
CPPUNIT_TEST_SUITE_REGISTRATION(idNtesukiTest);

using namespace osl;
using namespace osl::ntesuki;
extern bool isShortTest;
const size_t limit = 400000;

void idNtesukiTest::test0tesuki()
{
  SimpleState state=CsaString(
    "P1 *  *  *  *  *  *  * -OU * \n"
    "P2 *  *  *  *  *  *  *  *  * \n"
    "P3 *  *  *  *  *  *  * +FU * \n"
    "P4 *  *  *  *  *  *  *  *  * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  *  *  * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 *  * +OU *  *  *  *  *  * \n"
    "P+00KI\n"
    "P-00AL\n"
    "+\n").getInitialState();
  HashEffectState hState(state);
  NtesukiSearcher<HashEffectState, utility::LegalMoves, utility::NoMoves> searcher (hState, limit, !isShortTest);

  const int ntesuki_num = searcher.searchSlow (hState.getTurn());
  CPPUNIT_ASSERT_EQUAL(ntesuki_num, 0);
}

void idNtesukiTest::test1tesuki()
{
  SimpleState state=CsaString(
    "P1 *  *  *  *  *  *  * -OU * \n"
    "P2 *  *  *  *  *  *  *  *  * \n"
    "P3 *  *  *  *  *  *  *  *  * \n"
    "P4 *  *  *  *  *  *  * +FU * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  *  *  * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 *  * +OU *  *  *  *  *  * \n"
    "P+00KI\n"
    "P-00AL\n"
    "+\n").getInitialState();
  HashEffectState hState(state);
  NtesukiSearcher<HashEffectState, utility::LegalMoves, utility::NoMoves> searcher (hState, limit, !isShortTest);

  const int ntesuki_num = searcher.searchSlow (hState.getTurn());
  CPPUNIT_ASSERT_EQUAL(ntesuki_num, 1);
}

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
  NtesukiSearcher<HashEffectState, utility::LegalMoves, utility::NoMoves> searcher (hState, limit, !isShortTest);

  const int ntesuki_num = searcher.searchSlow (hState.getTurn());
  CPPUNIT_ASSERT_EQUAL(ntesuki_num, 3);
}

#if 0
void idNtesukiTest::test2tesukiWithEscape()
{
  SimpleState state=CsaString(
"P1-KY-KE-GI-KI-OU * -GI-KE-KY\n"
"P2 *  *  *  *  *  * -KI-KA * \n"
"P3-FU * -FU-FU-FU-FU *  * -FU\n"
"P4 *  *  *  *  *  * -FU+HI * \n"
"P5 *  *  *  *  *  *  *  *  * \n"
"P6 * -HI+FU *  *  *  *  *  * \n"
"P7+FU *  * +FU+FU+FU+FU * +FU\n"
"P8 * +KA+KI *  *  *  *  *  * \n"
"P9+KY+KE+GI * +OU+KI+GI+KE+KY\n"
"P-00FU00FU\n"
"P+00FU00FU\n"
"+\n").getInitialState();
  HashEffectState hState(state);
  NtesukiSearcher<HashEffectState,
    utility::LegalMoves,
    GenerateEscapeKing> searcher (hState, limit, !isShortTest);

  const int ntesuki_num = searcher.searchSlow (hState.getTurn());
  CPPUNIT_ASSERT_EQUAL(ntesuki_num, 3);
}
#endif

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
