#ifndef _HASH_TEST_H
#define _HASH_TEST_H
#include <cppunit/TestCase.h>
#include <cppunit/TestCaller.h>
#include <cppunit/TestSuite.h>
#include <cppunit/TestResult.h>
#include <cppunit/TextTestRunner.h>
#include <cppunit/extensions/HelperMacros.h>
#include <osl/hash.h>

class hashTest : public CppUnit::TestFixture {
  CPPUNIT_TEST_SUITE( hashTest );
  CPPUNIT_TEST( testShow );
  CPPUNIT_TEST( testDiff );
  CPPUNIT_TEST_SUITE_END();
 private:
 public:
  void testShow();
  void testDiff();
};

#endif /* _HASH_TEST_H */
