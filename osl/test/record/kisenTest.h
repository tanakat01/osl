#ifndef _KISEN_TEST_H
#define _KISEN_TEST_H

#include "osl/record/kisen.h"
#include "osl/stl/vector.h"
#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

class kisenTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE( kisenTest );
  CPPUNIT_TEST( testShow );
  CPPUNIT_TEST( testConsistent );
  CPPUNIT_TEST_SUITE_END();
 private:
  osl::Record rec;
  osl::SimpleState state;
  osl::vector<osl::Move> moves;
 public:
  void setUp();
  void testShow();
  void testConsistent();
};

CPPUNIT_TEST_SUITE_REGISTRATION( kisenTest );
#endif /* _KISEN_TEST_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
