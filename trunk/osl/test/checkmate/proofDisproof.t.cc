#include "osl/checkmate/proofDisproof.h"
#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>
using namespace osl;
using namespace osl::checkmate;

class ProofDisproofTest : public CppUnit::TestFixture {
  CPPUNIT_TEST_SUITE(ProofDisproofTest);
  CPPUNIT_TEST(testFinal);
  CPPUNIT_TEST(testOrder);
  CPPUNIT_TEST_SUITE_END();
 public:
  void testFinal();
  void testOrder();
};

CPPUNIT_TEST_SUITE_REGISTRATION(ProofDisproofTest);

void ProofDisproofTest::testOrder()
{
  CPPUNIT_ASSERT(isBetterForAttack(PawnCheckmate, NoCheckmate));
  CPPUNIT_ASSERT(isBetterForAttack(LoopDetection, PawnCheckmate));
  CPPUNIT_ASSERT(isBetterForAttack(CheckUnknown, LoopDetection));
  CPPUNIT_ASSERT(isBetterForAttack(NoEscape, CheckUnknown));
  // (1) 下の(2)との両立が難しいのでアルゴリズムで対処する
  // SafeMoveFilter 導入したので大丈夫のはず?
  // CPPUNIT_ASSERT(isBetterForAttack(Checkmate, NoEscape));

  CPPUNIT_ASSERT(isBetterForDefense(NoCheckmate, PawnCheckmate));
  CPPUNIT_ASSERT(isBetterForDefense(PawnCheckmate, LoopDetection));
  CPPUNIT_ASSERT(isBetterForDefense(LoopDetection, CheckUnknown));
  CPPUNIT_ASSERT(isBetterForDefense(CheckUnknown, Checkmate));
  // (2) NoEscape の手はルール上指せないので Checkmate の方が好ましいとしておく
  CPPUNIT_ASSERT(isBetterForDefense(Checkmate, NoEscape));

  CPPUNIT_ASSERT(isBetterForAttack(NoCheckmate, BottomPdp));
  CPPUNIT_ASSERT(isBetterForAttack(Checkmate, BottomPdp));
  CPPUNIT_ASSERT(isBetterForDefense(NoCheckmate, BottomPdp));
  CPPUNIT_ASSERT(isBetterForDefense(Checkmate, BottomPdp));
}

void ProofDisproofTest::testFinal()
{
  CPPUNIT_ASSERT(isFinal(NoCheckmate));
  CPPUNIT_ASSERT(isFinal(Checkmate));

  CPPUNIT_ASSERT(getProof(PawnCheckmate) > 0);
  CPPUNIT_ASSERT(getDisproof(PawnCheckmate) == 0);
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
