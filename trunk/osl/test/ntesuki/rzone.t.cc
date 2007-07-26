#include "osl/ntesuki/rzone.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

using namespace osl::ntesuki;

namespace osl
{
  class RzoneTest : public CppUnit::TestFixture 
  {
    CPPUNIT_TEST_SUITE(RzoneTest);
    CPPUNIT_TEST(testConstructTest);
    CPPUNIT_TEST(testAdd);
    CPPUNIT_TEST(testSub);
    CPPUNIT_TEST(testUpdate);
    CPPUNIT_TEST_SUITE_END();
  public:
    void testConstructTest()
    {
      SimpleState sstate(HIRATE);
      NumEffectState state(sstate);

      Rzone rzone(state, BLACK);

      for (int x = 1; x <= 9; ++x)
      {
	for (int y = 1; y <= 9; ++y)
	{
	  Position pos(x, y);
	  if (x ==5 && y == 9)
	  {
	    CPPUNIT_ASSERT(rzone.test(pos));
	  }
	  else
	  {
	    CPPUNIT_ASSERT(!rzone.test(pos));
	  }
	}
      }
    }

    void testAdd()
    {
      Rzone rzone1(Position(5,9));
      Rzone rzone2(Position(5,8));
      Rzone rzone = rzone1 + rzone2;

      CPPUNIT_ASSERT(rzone.test(Position(5,8)));
      CPPUNIT_ASSERT(rzone.test(Position(5,9)));
      CPPUNIT_ASSERT(!rzone.test(Position(4,8)));
      CPPUNIT_ASSERT(!rzone.test(Position(4,9)));
      CPPUNIT_ASSERT(!rzone.test(Position(6,8)));
      CPPUNIT_ASSERT(!rzone.test(Position(6,9)));
      CPPUNIT_ASSERT(!rzone.test(Position(5,7)));
    }

    void testSub()
    {
      Rzone rzone1(Position(5,9));
      Rzone rzone2(Position(5,8));
      Rzone rzone = rzone1 + rzone2;

      bool exception_handled = false;
      try
      {
	Rzone rzone0 = rzone2 - rzone1;
      }
      catch (DfpnError& e)
      {
	exception_handled = true;
      }
      CPPUNIT_ASSERT(exception_handled);

      Rzone rzone0 = rzone - rzone1;
      CPPUNIT_ASSERT(rzone0 == rzone2);
    }

    void testUpdate()
    {
      Rzone rzone1(Position(5,9));
      Rzone rzone2(Position(5,8));
      Rzone rzone3(Position(5,7));

      rzone1 = rzone1 + rzone3;
      rzone2 = rzone2 + rzone3;
      Rzone rzone = rzone1.update(rzone2);

      CPPUNIT_ASSERT(!rzone.test(Position(5,7)));
      CPPUNIT_ASSERT(rzone.test(Position(5,8)));
      CPPUNIT_ASSERT(!rzone.test(Position(5,9)));
      CPPUNIT_ASSERT(rzone1.test(Position(5,7)));
      CPPUNIT_ASSERT(rzone1.test(Position(5,8)));
      CPPUNIT_ASSERT(rzone1.test(Position(5,9)));
    }
  };
} // namespace osl

CPPUNIT_TEST_SUITE_REGISTRATION(osl::RzoneTest);

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
