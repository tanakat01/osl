#include "osl/pieceMask.h"
#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

using namespace osl;

class PieceMaskTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(PieceMaskTest);
  CPPUNIT_TEST(testIsEmpty);
  CPPUNIT_TEST(testSetGet);
  CPPUNIT_TEST(testMultiple);
  CPPUNIT_TEST(testCount2);
  CPPUNIT_TEST_SUITE_END();
 public:
  void testIsEmpty();
  void testSetGet();
  void testMultiple();
  void testCount2();
};

CPPUNIT_TEST_SUITE_REGISTRATION(PieceMaskTest);

void PieceMaskTest::testCount2()
{
    PieceMask piece_mask;
    CPPUNIT_ASSERT_EQUAL(0, piece_mask.countBit2());
    piece_mask.setNum(0);
    CPPUNIT_ASSERT_EQUAL(1, piece_mask.countBit2());
    piece_mask.setNum(1);
    CPPUNIT_ASSERT_EQUAL(2, piece_mask.countBit2());
}

void PieceMaskTest::testIsEmpty()
{
  {
    PieceMask piece_mask;
    CPPUNIT_ASSERT(piece_mask.none());
    piece_mask.setAll();
    CPPUNIT_ASSERT(!piece_mask.none());
    piece_mask.clearAll();
    CPPUNIT_ASSERT(piece_mask.none());
    piece_mask.setNum(10);
    CPPUNIT_ASSERT(!piece_mask.none());
    piece_mask.clearNum(10);
    CPPUNIT_ASSERT(piece_mask.none());
    piece_mask.setNum(37);
    CPPUNIT_ASSERT(!piece_mask.none());
    piece_mask.clearNum(37);
    CPPUNIT_ASSERT(piece_mask.none());
  }
  {
#if OSL_WORDSIZE == 64
    CPPUNIT_ASSERT(PieceMask64(mask_t::makeDirect(0x0uLL)).none());
    CPPUNIT_ASSERT(!PieceMask64(mask_t::makeDirect(0x8uLL)).none());
    CPPUNIT_ASSERT(!PieceMask64(mask_t::makeDirect(0x800000000uLL)).none());
#elif OSL_WORDSIZE == 32
    CPPUNIT_ASSERT(PieceMask32(mask_t::makeDirect(0u),mask_t::makeDirect(0x0u)).none());
    CPPUNIT_ASSERT(!PieceMask32(mask_t::makeDirect(0u),mask_t::makeDirect(0x8u)).none());
    CPPUNIT_ASSERT(!PieceMask32(mask_t::makeDirect(0x8u),mask_t::makeDirect(0u)).none());
#endif
  }
}

void PieceMaskTest::testSetGet()
{
  {
    PieceMask piece_mask;
#if OSL_WORDSIZE == 64
    CPPUNIT_ASSERT(piece_mask.getMask(0).value()==0uLL);
    piece_mask.setNum(10);
    CPPUNIT_ASSERT(piece_mask.getMask(0).value()==(1uLL<<10));
    piece_mask.setNum(37);
    CPPUNIT_ASSERT(piece_mask.getMask(0).value()==(1uLL<<10)|(1uLL<<37));
#elif OSL_WORDSIZE == 32
    CPPUNIT_ASSERT(piece_mask.getMask(0).value()==0u 
		   && piece_mask.getMask(1).value()==0u);
    piece_mask.setNum(10);
    CPPUNIT_ASSERT(piece_mask.getMask(0).value()==(1u<<10)
		   && piece_mask.getMask(1).value()==0u);
    piece_mask.setNum(37);
    CPPUNIT_ASSERT(piece_mask.getMask(0).value()==(1u<<10) &&
		   piece_mask.getMask(1).value()==(1u<<5));
#endif
  }
  {
    PieceMask piece_mask;
#if OSL_WORDSIZE == 64
    piece_mask.setMask(0, mask_t::makeDirect(0xf00000000fuLL));
    CPPUNIT_ASSERT(piece_mask.isSet(3));
    CPPUNIT_ASSERT(!piece_mask.isSet(4));
    CPPUNIT_ASSERT(!piece_mask.isSet(35));
    CPPUNIT_ASSERT(piece_mask.isSet(36));
#elif OSL_WORDSIZE == 32
    piece_mask.setMask(0,mask_t::makeDirect(0x0000000fu));
    piece_mask.setMask(1,mask_t::makeDirect(0xf0u));
    CPPUNIT_ASSERT(piece_mask.isSet(3));
    CPPUNIT_ASSERT(!piece_mask.isSet(4));
    CPPUNIT_ASSERT(!piece_mask.isSet(35));
    CPPUNIT_ASSERT(piece_mask.isSet(36));
#endif
  }
}

void PieceMaskTest::testMultiple()
{
  {
    PieceMask piece_mask;
    CPPUNIT_ASSERT(!piece_mask.hasMultipleBit());
    piece_mask.setNum(10);
    CPPUNIT_ASSERT(!piece_mask.hasMultipleBit());
    piece_mask.setNum(37);
    CPPUNIT_ASSERT(piece_mask.hasMultipleBit());
    piece_mask.clearNum(10);
    CPPUNIT_ASSERT(!piece_mask.hasMultipleBit());
    piece_mask.setNum(32);
    CPPUNIT_ASSERT(piece_mask.hasMultipleBit());
    piece_mask.setNum(12);
    CPPUNIT_ASSERT(piece_mask.hasMultipleBit());
    piece_mask.setNum(31);
    CPPUNIT_ASSERT(piece_mask.hasMultipleBit());
    piece_mask.clearNum(32);
    CPPUNIT_ASSERT(piece_mask.hasMultipleBit());
    piece_mask.clearNum(37);
    CPPUNIT_ASSERT(piece_mask.hasMultipleBit());
    piece_mask.clearNum(12);
    CPPUNIT_ASSERT(!piece_mask.hasMultipleBit());
  }
}
