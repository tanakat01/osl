/* minorPieceBonus.t.cc
 */
#include "osl/eval/minorPieceBonus.h"
#include "osl/progress/effect5x3.h"
#include "consistencyTest.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

using namespace osl;
using namespace osl::eval;

class MinorPieceBonusTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(MinorPieceBonusTest);
  CPPUNIT_TEST(testConsistent);
  CPPUNIT_TEST(testConsistentUpdate);
  CPPUNIT_TEST_SUITE_END();
public:
  void testConsistent();
  void testConsistentUpdate();
};

CPPUNIT_TEST_SUITE_REGISTRATION(MinorPieceBonusTest);

struct MinorPieceWithProgress
{
  typedef progress::Effect5x3 progress_t;
  progress_t current_progress;
  MinorPieceBonus minor_piece_bonus;

  MinorPieceWithProgress(const NumEffectState& state) 
    : current_progress(state), minor_piece_bonus(state)
  {
  }

  int value() const
  {
    return minor_piece_bonus.value(current_progress.progress16());
  }
  void doSimpleMove(const NumEffectState& state,
		    Position from, Position to,  int promote_mask)
  {
    current_progress.doSimpleMove(state,from,to,promote_mask);
    minor_piece_bonus.doSimpleMove(state,from,to,promote_mask);
  }
  void doDropMove(const NumEffectState& state,Position to,Ptype ptype)
  {
    current_progress.doDropMove(state,to,ptype);
    minor_piece_bonus.doDropMove(state,to,ptype);
  }
  void doCaptureMove(const NumEffectState& state,
		     Position from, Position to, 
		     Piece victim,int promote_mask)
  {
    current_progress.doCaptureMove(state,from,to,victim,promote_mask);
    minor_piece_bonus.doCaptureMove(state,from,to,victim,promote_mask);
  }
  void changeTurn() {}
  void update(const NumEffectState& new_state, Move last_move)
  {
    current_progress = progress_t(new_state);
    minor_piece_bonus.update(new_state, last_move);
  }
};

void MinorPieceBonusTest::testConsistent()
{
  consistencyTest<MinorPieceWithProgress>();
}

void MinorPieceBonusTest::testConsistentUpdate()
{
  consistencyTestUpdate<MinorPieceWithProgress>();
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
