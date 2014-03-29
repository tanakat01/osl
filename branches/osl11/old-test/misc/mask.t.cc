#include "osl/misc/mask.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

using namespace osl;

class maskTest : public CppUnit::TestFixture {
  CPPUNIT_TEST_SUITE( maskTest );
  CPPUNIT_TEST( testBsf );
  CPPUNIT_TEST( testGetOne );
  CPPUNIT_TEST( testHasMultipleBit );
  CPPUNIT_TEST_SUITE_END();
 public:
  void testBsf();
  void testGetOne();
  void testHasMultipleBit();
};


CPPUNIT_TEST_SUITE_REGISTRATION(maskTest);

void maskTest::testBsf(){
  BOOST_CHECK_EQUAL(2,mask_t::makeDirect(0x4).bsf());
  BOOST_CHECK_EQUAL(2,mask_t::makeDirect(0xc).bsf());
#if OSL_WORDSIZE == 64
  BOOST_CHECK_EQUAL(33,mask_t::makeDirect(0x200000000uLL).bsf());
#endif
}

void maskTest::testGetOne(){
  {
    mask_t mask=mask_t::makeDirect(0x44442222);
    int num=mask.takeOneBit();
    BOOST_CHECK_EQUAL(num,1);
    BOOST_CHECK_EQUAL(mask_t::makeDirect(0x44442220),mask);
  }
}

void maskTest::testHasMultipleBit(){
  BOOST_CHECK(mask_t::makeDirect(0x40000040).hasMultipleBit());
  //  BOOST_CHECK(!hasMultipleBit((mask_t)((mask_int_t)0)));
  BOOST_CHECK(! mask_t::makeDirect(0x8000000).hasMultipleBit());
}
