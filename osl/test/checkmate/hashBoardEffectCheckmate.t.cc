// 2003-12-17 checkmateSearcherTest から分離してみたものの動かない

/* hashBoardEffectCheckmate.t.cc
 */
#include "checkmateSearcherTest.h"
#include "osl/move_generator/addEffect.tcc"
#include "osl/move_generator/escape.tcc"
#include "osl/move_generator/capture.tcc"
#include "osl/move_generator/allMoves.tcc"
#include "osl/move_action/store.h"
#include "osl/checkmate/checkMoveGenerator.tcc"
#if 1
#  include "osl/hashBoardEffectState.h"
typedef osl::HashBoardEffectState state_t;
#else
#  include "osl/rotBitmapEffect.h"
#  include "osl/hash.h"
typedef osl::HashState<osl::RotBitmapEffect<osl::SimpleState> > state_t;
#endif

struct CheckmateSearcherTestStandard 
  : public CheckmateSearcherTest<osl::CheckmateSearcher<state_t> >,
    public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(CheckmateSearcherTestStandard);
  CPPUNIT_TEST(testNoCheck);
  CPPUNIT_TEST(testLimit);
  CPPUNIT_TEST(test30c);
  CPPUNIT_TEST(testFilesCheck);
  CPPUNIT_TEST(testFilesNoCheck);
  CPPUNIT_TEST_SUITE_END();
};
CPPUNIT_TEST_SUITE_REGISTRATION(CheckmateSearcherTestStandard);

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
