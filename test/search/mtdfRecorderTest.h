#ifndef _MTDF_RECORDER_TEST_H
#define _MTDF_RECORDER_TEST_H
#include "osl/state.h"
#include "osl/search/searchRecorder.h"
#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

class mtdfRecorderTest : public CppUnit::TestFixture {
  CPPUNIT_TEST_SUITE( mtdfRecorderTest );
  CPPUNIT_TEST(testWrite);
  CPPUNIT_TEST_SUITE_END();
public:
  void testWrite();
};

#endif /* _MTDF_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
