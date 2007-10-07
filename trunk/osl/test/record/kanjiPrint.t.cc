#include "osl/record/kanjiPrint.h"
#include "osl/record/csaString.h"
#include "osl/state/simpleState.h"
#include "boost/shared_ptr.hpp"
#include <iostream>

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

class KanjiPrintTest : public CppUnit::TestFixture {
  CPPUNIT_TEST_SUITE(KanjiPrintTest);
  CPPUNIT_TEST(testShow);
  CPPUNIT_TEST(testShowVKanji);
  CPPUNIT_TEST(testShowVKanjiColor);
  CPPUNIT_TEST_SUITE_END();
 public:
  void testShow();
  void testShowVKanji();
  void testShowVKanjiColor();
};

CPPUNIT_TEST_SUITE_REGISTRATION(KanjiPrintTest);

using namespace osl;
using namespace osl::record;
extern bool isShortTest;

void KanjiPrintTest::testShow(){
  SimpleState state=CsaString(
"P1+NY+TO *  *  *  * -OU-KE-KY\n"
"P2 *  *  *  *  * -GI-KI *  *\n"
"P3 * +RY *  * +UM * -KI-FU-FU\n"
"P4 *  * +FU-FU *  *  *  *  *\n"
"P5 *  * -KE * +FU *  * +FU *\n"
"P6-KE *  * +FU+GI-FU *  * +FU\n"
"P7 *  * -UM *  *  *  *  *  *\n"
"P8 *  *  *  *  *  *  *  *  * \n"
"P9 * +OU * -GI *  *  *  * -NG\n"
"P+00HI00KI00KE00KY00FU00FU00FU00FU00FU00FU\n"
"P-00KI00KY00FU00FU\n"
"P-00AL\n"
"+\n").getInitialState();

  KanjiPrint printer(std::cerr);
  if (! isShortTest)
    printer.print(state);
  SimpleState state1(HIRATE);
  if (! isShortTest)
    printer.print(state1);
}

void KanjiPrintTest::testShowVKanji(){
  SimpleState state=CsaString(
"P1+NY+TO *  *  *  * -OU-KE-KY\n"
"P2 *  *  *  *  * -GI-KI *  *\n"
"P3 * +RY *  * +UM * -KI-FU-FU\n"
"P4 *  * +FU-FU *  *  *  *  *\n"
"P5 *  * -KE * +FU *  * +FU *\n"
"P6-KE *  * +FU+GI-FU *  * +FU\n"
"P7 *  * -UM *  *  *  *  *  *\n"
"P8 *  *  *  *  *  *  *  *  * \n"
"P9 * +OU * -GI *  *  *  * -NG\n"
"P+00HI00KI00KE00KY00FU00FU00FU00FU00FU00FU\n"
"P-00KI00KY00FU00FU\n"
"P-00AL\n"
"+\n").getInitialState();

  KanjiPrint printer(std::cerr, 
                     boost::shared_ptr<KIFCharacters>(new KIFCharacters()));
  if (! isShortTest)
    printer.print(state);
  SimpleState state1(HIRATE);
  if (! isShortTest)
    printer.print(state1);
}

void KanjiPrintTest::testShowVKanjiColor(){
  SimpleState state=CsaString(
"P1+NY+TO *  *  *  * -OU-KE-KY\n"
"P2 *  *  *  *  * -GI-KI *  *\n"
"P3 * +RY *  * +UM * -KI-FU-FU\n"
"P4 *  * +FU-FU *  *  *  *  *\n"
"P5 *  * -KE * +FU *  * +FU *\n"
"P6-KE *  * +FU+GI-FU *  * +FU\n"
"P7 *  * -UM *  *  *  *  *  *\n"
"P8 *  *  *  *  *  *  *  *  * \n"
"P9 * +OU * -GI *  *  *  * -NG\n"
"P+00HI00KI00KE00KY00FU00FU00FU00FU00FU00FU\n"
"P-00KI00KY00FU00FU\n"
"P-00AL\n"
"+\n").getInitialState();

  KanjiPrint printer(std::cerr, 
                     boost::shared_ptr<KIFCharacters>(new KIFCharacters()));
  printer.setBlackColor(Color::Yellow);
  printer.setWhiteColor(Color::Blue);
  printer.setLastMoveColor(Color::Red);
  if (! isShortTest)
    printer.print(state);
  SimpleState state1(HIRATE);
  if (! isShortTest)
    printer.print(state1);
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
