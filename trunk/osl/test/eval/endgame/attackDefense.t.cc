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
  CPPUNIT_TEST(testMax);
  CPPUNIT_TEST(testConsistent);
  CPPUNIT_TEST_SUITE_END();
public:
  void testMax();
  void testStand();
  void testConsistent();
};

CPPUNIT_TEST_SUITE_REGISTRATION(EndgameAttackDeffenseTest);

void EndgameAttackDeffenseTest::testMax() 
{
  extern bool isShortTest;
  std::ifstream ifs(CSAFILES "/FILES");
  CPPUNIT_ASSERT(ifs);
  std::string file_name;
  for (int i=0; i<(isShortTest ? 10 : 100) && (ifs >> file_name) ; i++)
  {
    if ((i % 20) == 0)
      std::cerr << '.';
    if (file_name == "") 
      break;
    file_name = CSAFILES "/" + file_name;

    const Record record=CsaFile(file_name).getRecord();
    const vector<osl::Move> moves=record.getMoves();

    PawnMaskState state(record.getInitialState());
    for (unsigned int i=0; i<moves.size(); i++)
    {
      const Move m = moves[i];
      ApplyMoveOfTurn::doMove(state, m);

      for (int j=0; j<Piece::SIZE; ++j)
      {
	const Piece target = state.getPieceOf(j);
	const Piece black_king = state.getKingPiece<BLACK>();
	const Piece white_king = state.getKingPiece<WHITE>();

	const int attack_black = AttackKing::valueOf(black_king, target);
	const int attack_white = AttackKing::valueOf(white_king, target);
	CPPUNIT_ASSERT((attack_black == 0) || (attack_white == 0));

	const int defense_black = DefenseKing::valueOf(black_king, target);
	const int defense_white = DefenseKing::valueOf(white_king, target);
	CPPUNIT_ASSERT((defense_black == 0) || (defense_white == 0));
	
	const int attack_defense 
	  = AttackDefense::valueOf(black_king, white_king, target);
	CPPUNIT_ASSERT_EQUAL(max(target.owner(), 
				 attack_black  + attack_white,
				 defense_black + defense_white),
			     attack_defense);
      }
    }
  }
}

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
