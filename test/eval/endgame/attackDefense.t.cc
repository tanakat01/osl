#include "osl/eval/endgame/attackDefense.h"
#include "osl/eval/evalTraits.h"
#include "osl/eval/pieceEval.h"
#include "../consistencyTest.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

using namespace osl;
using namespace osl::eval;
using namespace osl::eval::endgame;

class EndgameAttackDeffenseTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(EndgameAttackDeffenseTest);
  CPPUNIT_TEST(testStand);
  CPPUNIT_TEST(testConsistent);
  CPPUNIT_TEST_SUITE_END();
public:
  void testStand();
  void testConsistent();
};

CPPUNIT_TEST_SUITE_REGISTRATION(EndgameAttackDeffenseTest);

void EndgameAttackDeffenseTest::testStand() 
{
  const Position king_position(5,5);
  const Piece black_king = Piece::makeKing(BLACK, king_position);
  const Piece white_king = Piece::makeKing(WHITE, king_position);

  const int black_value
    = AttackDefense::valueOf(black_king, white_king, newPtypeO(BLACK,GOLD), 
			     Position::STAND());
  CPPUNIT_ASSERT_EQUAL(Ptype_Eval_Table.value(GOLD), black_value);

  const int white_value
    = AttackDefense::valueOf(black_king, white_king, newPtypeO(WHITE,GOLD), 
			     Position::STAND());
  CPPUNIT_ASSERT_EQUAL(-Ptype_Eval_Table.value(GOLD), white_value);
}

void EndgameAttackDeffenseTest::testConsistent()
{
  consistencyTest<AttackDefense>();
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
