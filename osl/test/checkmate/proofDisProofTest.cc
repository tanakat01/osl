#include "osl/checkmate/proofDisProof.h"
#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>
using namespace osl;
using namespace osl::checkmate;

class proofDisProofTest : public CppUnit::TestFixture {
  CPPUNIT_TEST_SUITE(proofDisProofTest);
  CPPUNIT_TEST(testFinal);
  CPPUNIT_TEST(testOrder);
  CPPUNIT_TEST_SUITE_END();
 public:
  void testFinal();
  void testOrder();
};

CPPUNIT_TEST_SUITE_REGISTRATION(proofDisProofTest);

void proofDisProofTest::testOrder()
{
  CPPUNIT_ASSERT(isBetterForAttack(PawnCheckMate, NoCheckMate));
  CPPUNIT_ASSERT(isBetterForAttack(LoopDetection, PawnCheckMate));
  CPPUNIT_ASSERT(isBetterForAttack(CheckUnknown, LoopDetection));
  CPPUNIT_ASSERT(isBetterForAttack(NoEscape, CheckUnknown));
  // (1) 下の(2)との両立が難しいのでアルゴリズムで対処する
  // SafeMoveFilter 導入したので大丈夫のはず?
  // CPPUNIT_ASSERT(isBetterForAttack(CheckMate, NoEscape));

  CPPUNIT_ASSERT(isBetterForDefense(NoCheckMate, PawnCheckMate));
  CPPUNIT_ASSERT(isBetterForDefense(PawnCheckMate, LoopDetection));
  CPPUNIT_ASSERT(isBetterForDefense(LoopDetection, CheckUnknown));
  CPPUNIT_ASSERT(isBetterForDefense(CheckUnknown, CheckMate));
  // (2) NoEscape の手はルール上指せないので CheckMate の方が好ましいとしておく
  CPPUNIT_ASSERT(isBetterForDefense(CheckMate, NoEscape));

  CPPUNIT_ASSERT(isBetterForAttack(NoCheckMate, BottomPdp));
  CPPUNIT_ASSERT(isBetterForAttack(CheckMate, BottomPdp));
  CPPUNIT_ASSERT(isBetterForDefense(NoCheckMate, BottomPdp));
  CPPUNIT_ASSERT(isBetterForDefense(CheckMate, BottomPdp));
}

void proofDisProofTest::testFinal()
{
  CPPUNIT_ASSERT(isFinal(NoCheckMate));
  CPPUNIT_ASSERT(isFinal(CheckMate));

  CPPUNIT_ASSERT(getProof(PawnCheckMate) > 0);
  CPPUNIT_ASSERT(getDisProof(PawnCheckMate) == 0);
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
