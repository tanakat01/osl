#include "osl/eval/endgame/attackKing.h"
#include "osl/eval/evalTraits.h"
#include "osl/eval/pieceEval.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

using namespace osl;
using namespace osl::eval;
using namespace osl::eval::endgame;

class EndgameAttackKing : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(EndgameAttackKing);
  CPPUNIT_TEST(testStand);
  CPPUNIT_TEST(testDirection);
  CPPUNIT_TEST_SUITE_END();
public:
  void testStand() {
    const Position king_position(5,5);
    const Piece black_king = Piece::makeKing(BLACK, king_position);
    const Piece white_king = Piece::makeKing(WHITE, king_position);

    const int black_attack
      = AttackKing::valueOf(white_king, newPtypeO(BLACK,GOLD), 
			    Position::STAND());
    CPPUNIT_ASSERT_EQUAL(Ptype_Eval_Table.value(GOLD), black_attack);

    const int white_attack
      = AttackKing::valueOf(black_king, newPtypeO(WHITE,GOLD), 
			    Position::STAND());
    CPPUNIT_ASSERT_EQUAL(-Ptype_Eval_Table.value(GOLD), white_attack);
  }
  void testDirection() {
    const Position king_position(5,5);
    const Piece black_king = Piece::makeKing(BLACK, king_position);
    const Piece white_king = Piece::makeKing(WHITE, king_position);

    const Position up(4,4);
    const Position down(4,6);


    // 上から抑える方が点数が高い
    const int white_attack_front
      = AttackKing::valueOf(black_king, newPtypeO(WHITE,LANCE), up);
    const int white_attack_back
      = AttackKing::valueOf(black_king, newPtypeO(WHITE,LANCE), down);

    const int black_attack_front 
      = AttackKing::valueOf(white_king, newPtypeO(BLACK,LANCE), down);
    const int black_attack_back
      = AttackKing::valueOf(white_king, newPtypeO(BLACK,LANCE), up);

    CPPUNIT_ASSERT(betterThan(WHITE, white_attack_front, white_attack_back));
    CPPUNIT_ASSERT(betterThan(BLACK, black_attack_front, black_attack_back));

    // 対称性
    CPPUNIT_ASSERT_EQUAL(black_attack_front, -white_attack_front);
    CPPUNIT_ASSERT_EQUAL(black_attack_back,  -white_attack_back);
  }
};

CPPUNIT_TEST_SUITE_REGISTRATION(EndgameAttackKing);

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
