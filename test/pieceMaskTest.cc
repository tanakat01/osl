#include "osl/pieceMask.h"
#include <iostream>
#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

using namespace osl;

class pieceMaskTest : public CppUnit::TestFixture {
  CPPUNIT_TEST_SUITE( pieceMaskTest );
  CPPUNIT_TEST( testIsEmpty);
  CPPUNIT_TEST( testSetGet);
  CPPUNIT_TEST( testMultiple);
  CPPUNIT_TEST_SUITE_END();
 public:
  void testIsEmpty();
  void testSetGet();
  void testMultiple();
};

CPPUNIT_TEST_SUITE_REGISTRATION(pieceMaskTest);

void pieceMaskTest::testIsEmpty(){
  {
    PieceMask pieceMask;
    CPPUNIT_ASSERT(pieceMask.isEmpty());
    pieceMask.setAll();
    CPPUNIT_ASSERT(!pieceMask.isEmpty());
    pieceMask.clearAll();
    CPPUNIT_ASSERT(pieceMask.isEmpty());
    pieceMask.setNum(10);
    CPPUNIT_ASSERT(!pieceMask.isEmpty());
    pieceMask.clearNum(10);
    CPPUNIT_ASSERT(pieceMask.isEmpty());
    pieceMask.setNum(37);
    CPPUNIT_ASSERT(!pieceMask.isEmpty());
    pieceMask.clearNum(37);
    CPPUNIT_ASSERT(pieceMask.isEmpty());
  }
  {
#ifdef FAST_INT64
    CPPUNIT_ASSERT(PieceMask64((mask_t)0x0uLL).isEmpty());
    CPPUNIT_ASSERT(!PieceMask64((mask_t)0x8uLL).isEmpty());
    CPPUNIT_ASSERT(!PieceMask64((mask_t)0x800000000uLL).isEmpty());
#else
    CPPUNIT_ASSERT(PieceMask32((mask_t)0u,(mask_t)0x0u).isEmpty());
    CPPUNIT_ASSERT(!PieceMask32((mask_t)0u,(mask_t)0x8u).isEmpty());
    CPPUNIT_ASSERT(!PieceMask32((mask_t)0x8u,(mask_t)0u).isEmpty());
#endif
  }
}

void pieceMaskTest::testSetGet(){
  {
    PieceMask pieceMask;
#ifdef FAST_INT64
    CPPUNIT_ASSERT(pieceMask.getMask(0)==0uLL);
    pieceMask.setNum(10);
    CPPUNIT_ASSERT(pieceMask.getMask(0)==(1uLL<<10));
    pieceMask.setNum(37);
    CPPUNIT_ASSERT(pieceMask.getMask(0)==(1uLL<<10)|(1uLL<<37));
#else
    CPPUNIT_ASSERT(pieceMask.getMask(0)==0u && pieceMask.getMask(1)==0u);
    pieceMask.setNum(10);
    CPPUNIT_ASSERT(pieceMask.getMask(0)==(1u<<10) && pieceMask.getMask(1)==0u);
    pieceMask.setNum(37);
    CPPUNIT_ASSERT(pieceMask.getMask(0)==(1u<<10) &&
		   pieceMask.getMask(1)==(1u<<5));
#endif
  }
  {
    PieceMask pieceMask;
#ifdef FAST_INT64
    pieceMask.setMask((mask_t)0,(mask_t)0xf00000000fuLL);
    CPPUNIT_ASSERT(pieceMask.isSet(3));
    CPPUNIT_ASSERT(!pieceMask.isSet(4));
    CPPUNIT_ASSERT(!pieceMask.isSet(35));
    CPPUNIT_ASSERT(pieceMask.isSet(36));
#else
    pieceMask.setMask(0,(mask_t)0x0000000fu);
    pieceMask.setMask(1,(mask_t)0xf0u);
    CPPUNIT_ASSERT(pieceMask.isSet(3));
    CPPUNIT_ASSERT(!pieceMask.isSet(4));
    CPPUNIT_ASSERT(!pieceMask.isSet(35));
    CPPUNIT_ASSERT(pieceMask.isSet(36));
#endif
  }
}

void pieceMaskTest::testMultiple(){
  {
    PieceMask pieceMask;
    CPPUNIT_ASSERT(!pieceMask.hasMultipleBit());
    pieceMask.setNum(10);
    CPPUNIT_ASSERT(!pieceMask.hasMultipleBit());
    pieceMask.setNum(37);
    CPPUNIT_ASSERT(pieceMask.hasMultipleBit());
    pieceMask.clearNum(10);
    CPPUNIT_ASSERT(!pieceMask.hasMultipleBit());
    pieceMask.setNum(32);
    CPPUNIT_ASSERT(pieceMask.hasMultipleBit());
    pieceMask.setNum(12);
    CPPUNIT_ASSERT(pieceMask.hasMultipleBit());
    pieceMask.setNum(31);
    CPPUNIT_ASSERT(pieceMask.hasMultipleBit());
    pieceMask.clearNum(32);
    CPPUNIT_ASSERT(pieceMask.hasMultipleBit());
    pieceMask.clearNum(37);
    CPPUNIT_ASSERT(pieceMask.hasMultipleBit());
    pieceMask.clearNum(12);
    CPPUNIT_ASSERT(!pieceMask.hasMultipleBit());
  }
}
