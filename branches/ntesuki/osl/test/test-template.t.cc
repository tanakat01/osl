// #include "osl/XXX.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

namespace osl
{

class TemplateTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(TemplateTest);
  // ここに(テストのための)メソッドを列挙する．
  // CPPUNIT_TEST(testXXX);
  CPPUNIT_TEST_SUITE_END();
public:
  // void testXXX() { CPPUNIT_ASSERT(1+1 == 2); }
};

} // namespace osl

CPPUNIT_TEST_SUITE_REGISTRATION(osl::TemplateTest);

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
