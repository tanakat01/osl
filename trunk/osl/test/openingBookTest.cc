#include "osl/record/csaRecord.h"
#include "osl/record/openingBook.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>
#include <iostream>

class OpeningBookTest : public CppUnit::TestFixture
{
  CPPUNIT_TEST_SUITE(OpeningBookTest);
  CPPUNIT_TEST(testMove);
  CPPUNIT_TEST_SUITE_END();
public:
  void testMove();
};

CPPUNIT_TEST_SUITE_REGISTRATION(OpeningBookTest);

void OpeningBookTest::testMove()
{
  extern bool isShortTest;
  std::ifstream ifs(CSAFILES "/FILES");
  CPPUNIT_ASSERT(ifs);
  int max=100;
  if (isShortTest)
      max=10;
  std::string fileName;
  int i=0;
  while((ifs >> fileName) && (++i<max)) 
  {
    if (! isShortTest)
      std::cerr << fileName << " ";
    std::string fullFileName = CSAFILES "/";
    fullFileName += fileName;

    osl::Record rec=osl::CsaFile(fullFileName).getRecord();
    const osl::vector<osl::Move> moves=rec.getMoves();
    for (size_t i=0; i<moves.size(); ++i)
    {
      const osl::Move& m = moves[i];
      osl::record::OMove om(m);
      CPPUNIT_ASSERT_EQUAL(osl::getFrom(m), om.getFrom());
      CPPUNIT_ASSERT_EQUAL(osl::getTo(m), om.getTo());
      CPPUNIT_ASSERT_EQUAL(osl::isPromote(m), om.isPromote());
      CPPUNIT_ASSERT_EQUAL(osl::getCapturePtype(m), om.getCapturePtype());
      CPPUNIT_ASSERT_EQUAL(osl::getPtype(m), om.getPtype());
      CPPUNIT_ASSERT_EQUAL(osl::getPlayer(m), om.getPlayer());
      CPPUNIT_ASSERT_EQUAL(m, static_cast<osl::Move>(om));
    }
  }
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
