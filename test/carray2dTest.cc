#include "osl/carray2d.h"
#include "osl/ptype.h"
#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>
#include <iostream>
using namespace osl;

class CArray2dTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE( CArray2dTest );
  CPPUNIT_TEST(testAddress);
  CPPUNIT_TEST(testExhaustive);
  CPPUNIT_TEST(testExhaustiveEnum);
  CPPUNIT_TEST_SUITE_END();
public:
  void testAddress();
  void testExhaustive();
  void testExhaustiveEnum();
};

CPPUNIT_TEST_SUITE_REGISTRATION(CArray2dTest);
extern bool isShortTest;

void CArray2dTest::testAddress()
{
  const size_t c1 = 4, c2 = 3;
  CArray2d<int,c1,c2> a;
  for (size_t i=0; i<c1; ++i)
  {
    for (size_t j=0; j<c2; ++j)
    {
      CPPUNIT_ASSERT_EQUAL(&a(i,j), &a[i][j]);
    }
  }
}

void CArray2dTest::testExhaustive()
{
  const size_t c1 = 4, c2 = 3;
  CArray2d<int,c1,c2> a;
  {
    int c = 0;
    for (size_t i=0; i<c1; ++i)
    {
      for (size_t j=0; j<c2; ++j)
      {
	a[i][j] = c++;
      }
    }
  }
  const CArray2d<int,c1,c2>& c = a;
  for (size_t i=0; i<c1; ++i)
  {
    for (size_t j=0; j<c2; ++j)
    {
      for (size_t i2=0; i2<c1; ++i2)
      {
	if (isShortTest && (i2 % 3))
	  continue;
	  
	for (size_t j2=0; j2<c2; ++j2)
	{
	  if (isShortTest && (j2 % 5))
	    continue;

	  if ((i==i2) && (j == j2))
	  {
	    CPPUNIT_ASSERT_EQUAL(a(i,j), a(i2,j2));
	    CPPUNIT_ASSERT_EQUAL(a(i,j), c(i2,j2));
	    CPPUNIT_ASSERT_EQUAL(c(i,j), c(i2,j2));

	    CPPUNIT_ASSERT(&a(i,j) == &a(i2,j2));
	    CPPUNIT_ASSERT(&a(i,j) == &c(i2,j2));
	    CPPUNIT_ASSERT(&c(i,j) == &c(i2,j2));

	    CPPUNIT_ASSERT_EQUAL(a[i][j], a[i2][j2]);
	    CPPUNIT_ASSERT_EQUAL(a[i][j], c[i2][j2]);
	    CPPUNIT_ASSERT_EQUAL(c[i][j], c[i2][j2]);

	    CPPUNIT_ASSERT(&a[i][j] == &a[i2][j2]);
	    CPPUNIT_ASSERT(&a[i][j] == &c[i2][j2]);
	    CPPUNIT_ASSERT(&c[i][j] == &c[i2][j2]);
	  }
	  else
	  {
	    CPPUNIT_ASSERT(a(i,j) != a(i2,j2));
	    CPPUNIT_ASSERT(a(i,j) != c(i2,j2));
	    CPPUNIT_ASSERT(c(i,j) != c(i2,j2));

	    CPPUNIT_ASSERT(&a(i,j) != &a(i2,j2));
	    CPPUNIT_ASSERT(&a(i,j) != &c(i2,j2));
	    CPPUNIT_ASSERT(&c(i,j) != &c(i2,j2));

	    CPPUNIT_ASSERT(a[i][j] != a[i2][j2]);
	    CPPUNIT_ASSERT(a[i][j] != c[i2][j2]);
	    CPPUNIT_ASSERT(c[i][j] != c[i2][j2]);

	    CPPUNIT_ASSERT(&a[i][j] != &a[i2][j2]);
	    CPPUNIT_ASSERT(&a[i][j] != &c[i2][j2]);
	    CPPUNIT_ASSERT(&c[i][j] != &c[i2][j2]);
	  }
	}
      }
    }
  }
}

void CArray2dTest::testExhaustiveEnum()
{
  const size_t c1 = PTYPEO_SIZE, c2 = OFFSET32_SIZE;
  CArray2d<EffectContent,c1,c2> a;
  {
    int c = 0;
    for (size_t i=0; i<c1; ++i)
    {
      for (size_t j=0; j<c2; ++j)
      {
	a[i][j] = static_cast<EffectContent>(c++);
      }
    }
  }
  const CArray2d<EffectContent,c1,c2>& c = a;
  for (size_t i=0; i<c1; ++i)
  {
    std::cerr << i << " ";
    for (size_t j=0; j<c2; ++j)
    {
      for (size_t i2=0; i2<c1; ++i2)
      {
	for (size_t j2=0; j2<c2; ++j2)
	{
	  if ((i==i2) && (j == j2))
	  {
	    CPPUNIT_ASSERT_EQUAL(a(i,j), c(i2,j2));

	    CPPUNIT_ASSERT(&a(i,j) == &c(i2,j2));

	    CPPUNIT_ASSERT_EQUAL(a[i][j], c[i2][j2]);

	    CPPUNIT_ASSERT(&a[i][j]== &c[i2][j2]);
	  }
	  else
	  {
	    CPPUNIT_ASSERT(a(i,j) != c(i2,j2));

	    CPPUNIT_ASSERT(&a(i,j) != &c(i2,j2));

	    CPPUNIT_ASSERT(a[i][j] != c[i2][j2]);

	    CPPUNIT_ASSERT(&a[i][j] != &c[i2][j2]);
	  }
	}
      }
    }
  }
}


// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
