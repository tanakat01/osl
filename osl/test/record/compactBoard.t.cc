#include "osl/record/compactBoard.h"
#include <string>

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

class CompactBoardTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE( CompactBoardTest );
  CPPUNIT_TEST( testBase64Encode );
  CPPUNIT_TEST( testBase64Decode );
  CPPUNIT_TEST_SUITE_END();
 public:
  void testBase64Encode();
  void testBase64Decode();
};

CPPUNIT_TEST_SUITE_REGISTRATION( CompactBoardTest );

using namespace osl;
extern bool isShortTest;

void CompactBoardTest::testBase64Encode(){
  const SimpleState state(HIRATE);
  const record::CompactBoard cb(state);
  const std::string ret = record::toBase64(cb);
  const std::string answer = "__sAEf_6ABMACgAXAAsAGf_8ACH__gAi__oAIwAKACcADwAoAAwAKf_9ADH_-gAzAAoANwANADn_-QBB__oAQwAKAEcACQBJ__gAUf_6AFMACgBXAAgAWf_5AGH_-gBjAAoAZwAJAGn__QBx__oAcwAKAHcADQB5__wAgf__AIL_-gCDAAoAhwAOAIgADACJ__sAkf_6AJMACgCXAAsAmQAAAAA=";
  CPPUNIT_ASSERT_EQUAL(answer, ret);
}

void CompactBoardTest::testBase64Decode(){
  const std::string str = "__sAEf_6ABMACgAXAAsAGf_8ACH__gAi__oAIwAKACcADwAoAAwAKf_9ADH_-gAzAAoANwANADn_-QBB__oAQwAKAEcACQBJ__gAUf_6AFMACgBXAAgAWf_5AGH_-gBjAAoAZwAJAGn__QBx__oAcwAKAHcADQB5__wAgf__AIL_-gCDAAoAhwAOAIgADACJ__sAkf_6AJMACgCXAAsAmQAAAAA=";
  const record::CompactBoard cb = record::fromBase64(str);

  const SimpleState answer(HIRATE);
  const SimpleState state = cb.getState();
  CPPUNIT_ASSERT_EQUAL(answer, state);
}
/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:

