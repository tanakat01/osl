#include "osl/category/fWMoveGen.h"
#include "osl/category/categoryListUtil.h"
#include "osl/moveLogProbSet.h"
#include "osl/record.h"
#include "osl/csa.h"
#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>
#include <string>
#include <fstream>

class FWMoveGenTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(FWMoveGenTest);
  CPPUNIT_TEST(testCover);
  CPPUNIT_TEST_SUITE_END();
public:
  void testCover();
};

CPPUNIT_TEST_SUITE_REGISTRATION(FWMoveGenTest);

using namespace osl;
using namespace osl::category;
extern bool isShortTest;

static void testFile(std::string const& fileName)
{
  const Record rec=CsaFile(fileName).getRecord();
  const NumEffectState state(rec.getInitialState());
  const std::vector<osl::Move> moves=rec.getMoves();
  CategoryEnv env(&state, 500, 0);
  MoveLogProbSet generated;
  
  CategoryListUtil::gatherAllMoves<FWMoveGen>(env, generated);

}

void FWMoveGenTest::testCover()
{
  std::ifstream ifs("./kifdat/FILES");
  std::string fileName;
  for(int i=0;i<100 && (ifs >> fileName) ; i++){
    if(fileName == "") 
      break;
    testFile("./kifdat/" + fileName);
  }
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
