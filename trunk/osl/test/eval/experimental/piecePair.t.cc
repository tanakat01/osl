/* piecePair.t.cc
 */
#include "osl/eval/experimental/piecePair.h"
#include "osl/state/numEffectState.h"
#include "osl/record/csaString.h"
#include "osl/record/csaRecord.h"
#include "osl/apply_move/applyMove.h"
#include "osl/oslConfig.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>
#include <fstream>
#include <iostream>
#include <iomanip>

class PiecePairTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(PiecePairTest);
  CPPUNIT_TEST(testFilled);
  CPPUNIT_TEST(testCover);
  CPPUNIT_TEST(testIndex);
  CPPUNIT_TEST(testSymmetry);
  CPPUNIT_TEST(testSymmetryFile);
  CPPUNIT_TEST_SUITE_END();
public:
  static bool tableFilled(const osl::eval::experimental::PiecePair::IndexTable& table);
  static bool tableFilledSame(const osl::eval::experimental::PiecePair::IndexTable& table);
  static bool testCover(const osl::eval::experimental::PiecePair::IndexTable& table, bool);
  void testFilled();
  void testCover();
  void testIndex();
  void testSymmetry();
  void testSymmetryFile();
};

CPPUNIT_TEST_SUITE_REGISTRATION(PiecePairTest);

using namespace osl;
using namespace osl::eval;
using namespace osl::eval::experimental;
extern bool isShortTest;

const CArray<int,3> operator-(const CArray<int,3>& a) 
{
  CArray<int,3> ret = {{ -a[0], -a[1], -a[2], }};
  return ret;
}
std::ostream& operator<<(std::ostream& os, const CArray<int,3>& a)
{
  return os << '[' << a[0] << ',' << a[1] << ',' << a[2] << ']';
}

bool PiecePairTest::tableFilledSame(const PiecePair::IndexTable& table)
{
  for (int ip0=PTYPE_PIECE_MIN; ip0<=PTYPE_MAX; ++ip0) {
    for (int ip1=PTYPE_PIECE_MIN; ip1<=PTYPE_MAX; ++ip1) {
      for (size_t d=0; d<PiecePair::offsets.size(); ++d) {
	const Ptype p0 = static_cast<Ptype>(ip0), p1 = static_cast<Ptype>(ip1);
	const int pi0  = PiecePair::IndexTable::pindex(BLACK, p0), pi1  = PiecePair::IndexTable::pindex(BLACK, p1);
	const int pi0w = PiecePair::IndexTable::pindex(WHITE, p0), pi1w = PiecePair::IndexTable::pindex(WHITE, p1);
	if (! (table[d][pi0][pi1] && table[d][pi0w][pi1w])) {
	  return false;
	}
      }
    }
  }
  return true;
}
bool PiecePairTest::tableFilled(const PiecePair::IndexTable& table)
{
  for (int ip0=PTYPE_PIECE_MIN; ip0<=PTYPE_MAX; ++ip0) {
    for (int ip1=PTYPE_PIECE_MIN; ip1<=PTYPE_MAX; ++ip1) {
      for (size_t d=0; d<PiecePair::offsets.size(); ++d) {
	const Ptype p0 = static_cast<Ptype>(ip0), p1 = static_cast<Ptype>(ip1);
	const int pi0  = PiecePair::IndexTable::pindex(BLACK, p0), pi1  = PiecePair::IndexTable::pindex(BLACK, p1);
	const int pi0w = PiecePair::IndexTable::pindex(WHITE, p0), pi1w = PiecePair::IndexTable::pindex(WHITE, p1);
	if (! (table[d][pi0][pi1] && table[d][pi0w][pi1w]
	       && table[d][pi0][pi1w] && table[d][pi0w][pi1])) {
	  return false;
	}
      }
    }
  }
  return true;
}

void PiecePairTest::testFilled()
{
  PiecePair::init();
  
  CPPUNIT_ASSERT(tableFilled(PiecePair::plain_table));
  for (int x=1; x<=9; ++x) {
    CPPUNIT_ASSERT(tableFilledSame(PiecePair::x_table[x]));
  }
  for (int y=1; y<=9; ++y) {
    CPPUNIT_ASSERT(tableFilledSame(PiecePair::y_table[y]));
  }
}

bool PiecePairTest::testCover(const PiecePair::IndexTable& table, bool has_different)
{
  // ptypeが違う->index違う
  for (int ip0=PTYPE_PIECE_MIN; ip0<=PTYPE_MAX; ++ip0) {
    for (int ip1=PTYPE_PIECE_MIN; ip1<=PTYPE_MAX; ++ip1) {
      for (int ip2=PTYPE_PIECE_MIN; ip1<=PTYPE_MAX; ++ip1) {
	if (ip1 == ip2)
	  continue;
	for (size_t d=0; d<PiecePair::offsets.size(); ++d) {
	  const Ptype p0 = static_cast<Ptype>(ip0), p1 = static_cast<Ptype>(ip1), p2 = static_cast<Ptype>(ip2);
	  const int pi0  = PiecePair::IndexTable::pindex(BLACK, p0), pi1  = PiecePair::IndexTable::pindex(BLACK, p1);
	  const int pi0w = PiecePair::IndexTable::pindex(WHITE, p0), pi1w = PiecePair::IndexTable::pindex(WHITE, p1);
	  const int pi2  = PiecePair::IndexTable::pindex(BLACK, p2);
	  const int pi2w = PiecePair::IndexTable::pindex(WHITE, p2);
	  if (table[d][pi0][pi1] == table[d][pi0][pi2]
	      || table[d][pi0w][pi1w] == table[d][pi0w][pi2w])
	    return false;
	  if (has_different
	      && (table[d][pi0][pi1w] == table[d][pi0][pi2w]
		  || table[d][pi0w][pi1] == table[d][pi0w][pi2]))
	    return false;
	}
      }
    }
  }
  // direction が1or3違う
  for (int ip0=PTYPE_PIECE_MIN; ip0<=PTYPE_MAX; ++ip0) {
    for (int ip1=PTYPE_PIECE_MIN; ip1<=PTYPE_MAX; ++ip1) {
      for (size_t d=0; d<PiecePair::offsets.size(); ++d) {
	const Ptype p0 = static_cast<Ptype>(ip0), p1 = static_cast<Ptype>(ip1);
	const int pi0  = PiecePair::IndexTable::pindex(BLACK, p0), pi1  = PiecePair::IndexTable::pindex(BLACK, p1);
	const int pi0w = PiecePair::IndexTable::pindex(WHITE, p0), pi1w = PiecePair::IndexTable::pindex(WHITE, p1);
	const size_t d1 = (d+1)%12;
	const size_t d2 = (d+3)%12;
	if (table[d][pi0][pi1] == table[d1][pi0][pi1]
	    || table[d][pi0w][pi1w] == table[d1][pi0w][pi1w])
	  return false;
	if (has_different
	    && (table[d][pi0w][pi1] == table[d1][pi0w][pi1]
		|| table[d][pi0][pi1w] == table[d1][pi0][pi1w]))
	  return false;
	if (table[d][pi0][pi1] == table[d2][pi0][pi1]
	    || table[d][pi0w][pi1w] == table[d2][pi0w][pi1w])
	  return false;
	if (has_different
	    && (table[d][pi0w][pi1] == table[d2][pi0w][pi1]
		|| table[d][pi0][pi1w] == table[d2][pi0][pi1w]))
	  return false;
      }
    }
  }
  return true;
}

void PiecePairTest::testCover()
{
  CPPUNIT_ASSERT(testCover(PiecePair::plain_table, true));
  for (int i=1; i<=9; ++i)
    CPPUNIT_ASSERT(testCover(PiecePair::x_table[i], false));
}

void PiecePairTest::testIndex()
{
  PiecePair::init();
  CPPUNIT_ASSERT_EQUAL(PiecePair::index(7, Position(7,7), newPtypeO(BLACK,PAWN), 
					Position(8,6), newPtypeO(BLACK,GOLD)),
		       PiecePair::index(3, Position(3,7), newPtypeO(BLACK,PAWN), 
					Position(2,6), newPtypeO(BLACK,GOLD)));
  CPPUNIT_ASSERT_EQUAL(PiecePair::index(7, Position(7,7), newPtypeO(BLACK,PAWN), 
					Position(8,6), newPtypeO(BLACK,GOLD)),
		       PiecePair::index(9, Position(2,6), newPtypeO(BLACK,GOLD),
					Position(3,7), newPtypeO(BLACK,PAWN)));

  CPPUNIT_ASSERT_EQUAL(PiecePair::index(7, Position(7,7), newPtypeO(BLACK,PAWN), 
					Position(8,6), newPtypeO(BLACK,GOLD))[1],
		       PiecePair::index(3, Position(3,7), newPtypeO(BLACK,PAWN), 
					Position(2,6), newPtypeO(BLACK,GOLD))[1]);
  CPPUNIT_ASSERT_EQUAL(PiecePair::index(7, Position(7,7), newPtypeO(BLACK,PAWN), 
					Position(8,6), newPtypeO(BLACK,GOLD)),
		       -PiecePair::index(1, Position(3,3), newPtypeO(WHITE,PAWN), 
					 Position(2,4), newPtypeO(WHITE,GOLD)));
  CPPUNIT_ASSERT_EQUAL(PiecePair::index(7, Position(7,7), newPtypeO(BLACK,PAWN), 
					Position(8,6), newPtypeO(BLACK,GOLD)),
		       -PiecePair::index(9, Position(7,3), newPtypeO(WHITE,PAWN), 
					 Position(8,4), newPtypeO(WHITE,GOLD)));
  CPPUNIT_ASSERT_EQUAL(PiecePair::index(7, Position(7,7), newPtypeO(BLACK,PAWN), 
					Position(8,6), newPtypeO(BLACK,GOLD)),
		       -PiecePair::index(3, Position(8,4), newPtypeO(WHITE,GOLD), 
					 Position(7,3), newPtypeO(WHITE,PAWN)));

  CPPUNIT_ASSERT_EQUAL(PiecePair::index(7, Position(7,7), newPtypeO(BLACK,PAWN), 
					Position(8,6), newPtypeO(WHITE,GOLD)),
		       PiecePair::index(1, Position(8,6), newPtypeO(WHITE,GOLD),
					Position(7,7), newPtypeO(BLACK,PAWN)));

  CPPUNIT_ASSERT_EQUAL(PiecePair::index(11, Position(8,6), newPtypeO(WHITE,PAWN), 
					Position(8,7), newPtypeO(BLACK,PAWN)),
		       PiecePair::index(11, Position(2,3), newPtypeO(WHITE,PAWN),
					Position(2,4), newPtypeO(BLACK,PAWN)));
  CPPUNIT_ASSERT_EQUAL(PiecePair::index(11, Position(8,6), newPtypeO(WHITE,PAWN), 
					Position(8,7), newPtypeO(BLACK,PAWN)),
		       PiecePair::index(5, Position(2,4), newPtypeO(BLACK,PAWN),
					Position(2,3), newPtypeO(WHITE,PAWN)));

  CPPUNIT_ASSERT_EQUAL(PiecePair::index(6, Position(7,8), newPtypeO(BLACK,GOLD), 
					Position(8,6), newPtypeO(WHITE,PAWN)),
		       -PiecePair::index(6, Position(2,4), newPtypeO(BLACK,PAWN),
					Position(3,2), newPtypeO(WHITE,GOLD)));
}

void PiecePairTest::testSymmetry()
{
  PiecePair::init();
  Weights values(PiecePair::DIM);
  values.setRandom();

  PiecePair::sanitize(values);  
  {
    NumEffectState state(CsaString(
			   "P1-KY-KE-GI-KI-OU-KI-GI-KE-KY\n"
			   "P2 * -HI *  *  *  *  * -KA * \n"
			   "P3-FU * -FU-FU-FU-FU * -FU-FU\n"
			   "P4 * -FU *  *  *  * -FU *  * \n"
			   "P5 *  *  *  *  *  *  *  *  * \n"
			   "P6 *  * +FU *  *  *  * +FU * \n"
			   "P7+FU+FU * +FU+FU+FU+FU * +FU\n"
			   "P8 * +KA *  *  *  *  * +HI * \n"
			   "P9+KY+KE+GI+KI+OU+KI+GI+KE+KY\n"
			   "-\n").getInitialState());
    CPPUNIT_ASSERT_EQUAL(PiecePair::pieceValue(state, state.getPieceAt(Position(7,6)), values),
			 - PiecePair::pieceValue(state, state.getPieceAt(Position(3,4)), values));
  }
  {
    NumEffectState state(CsaString(
			   "P1-KY-KE-GI-KI-OU * -GI-KE-KY\n"
			   "P2 * -HI *  *  *  * -KI-KA * \n"
			   "P3-FU * -FU-FU-FU-FU * -FU-FU\n"
			   "P4 *  *  *  *  *  * -FU+FU * \n"
			   "P5 * -FU *  *  *  *  *  *  * \n"
			   "P6 *  * +FU *  *  *  *  *  * \n"
			   "P7+FU+FU * +FU+FU+FU+FU * +FU\n"
			   "P8 * +KA+KI *  *  *  * +HI * \n"
			   "P9+KY+KE+GI * +OU+KI+GI+KE+KY\n"
			   "-\n").getInitialState());
    NumEffectState state_h(state.flipHorizontal());
    CPPUNIT_ASSERT_EQUAL(PiecePair::pieceValue(state, state.getPieceAt(Position(2,4)), values),
			 PiecePair::pieceValue(state_h, state_h.getPieceAt(Position(8,4)), values));    
  }

  {
    NumEffectState state(CsaString(
			   "P1-KY-KE-GI-KI-OU-KI-GI-KE-KY\n"
			   "P2 * -HI *  *  *  *  * -KA * \n"
			   "P3-FU-FU-FU-FU-FU-FU * -FU-FU\n"
			   "P4 *  *  *  *  *  * -FU *  * \n"
			   "P5 *  *  *  *  *  *  *  *  * \n"
			   "P6 *  * +FU *  *  *  * +FU * \n"
			   "P7+FU+FU * +FU+FU+FU+FU * +FU\n"
			   "P8 * +KA *  *  *  *  * +HI * \n"
			   "P9+KY+KE+GI+KI+OU+KI+GI+KE+KY\n"
			   "-\n").getInitialState());
    NumEffectState state_r(CsaString(
			     "P1-KY-KE-GI-KI-OU-KI-GI-KE-KY\n"
			     "P2 * -HI *  *  *  *  * -KA * \n"
			     "P3-FU * -FU-FU-FU-FU * -FU-FU\n"
			     "P4 * -FU *  *  *  * -FU *  * \n"
			     "P5 *  *  *  *  *  *  *  *  * \n"
			     "P6 *  * +FU *  *  *  *  *  * \n"
			     "P7+FU+FU * +FU+FU+FU+FU+FU+FU\n"
			     "P8 * +KA *  *  *  *  * +HI * \n"
			     "P9+KY+KE+GI+KI+OU+KI+GI+KE+KY\n"
			     "+\n").getInitialState());
    CPPUNIT_ASSERT_EQUAL(PiecePair::pieceValue(state, state.getPieceAt(Position(3,4)), values),
			 - PiecePair::pieceValue(state_r, state.getPieceAt(Position(7,6)), values));
  }
  {
    NumEffectState state(CsaString(
			   "P1-KY-KE-GI-KI-OU * -GI-KE-KY\n"
			   "P2 * -HI *  *  *  * -KI-KA * \n"
			   "P3-FU * -FU-FU-FU-FU * -FU-FU\n"
			   "P4 *  *  *  *  *  * -FU+FU * \n"
			   "P5 * -FU *  *  *  *  *  *  * \n"
			   "P6 *  * +FU *  *  *  *  *  * \n"
			   "P7+FU+FU * +FU+FU+FU+FU * +FU\n"
			   "P8 * +KA+KI *  *  *  * +HI * \n"
			   "P9+KY+KE+GI * +OU+KI+GI+KE+KY\n"
			   "-\n").getInitialState());
    NumEffectState state_r(CsaString(
			     "P1-KY-KE-GI-KI-OU * -GI-KE-KY\n"
			     "P2 * -HI *  *  *  * -KI-KA * \n"
			     "P3-FU * -FU-FU-FU-FU * -FU-FU\n"
			     "P4 *  *  *  *  *  * -FU *  * \n"
			     "P5 *  *  *  *  *  *  * +FU * \n"
			     "P6 * -FU+FU *  *  *  *  *  * \n"
			     "P7+FU+FU * +FU+FU+FU+FU * +FU\n"
			     "P8 * +KA+KI *  *  *  * +HI * \n"
			     "P9+KY+KE+GI * +OU+KI+GI+KE+KY\n"
			     "+\n").getInitialState());
    CPPUNIT_ASSERT_EQUAL(PiecePair::pieceValue(state, state.getPieceAt(Position(2,4)), values),
			 - PiecePair::pieceValue(state_r, state_r.getPieceAt(Position(8,6)), values));
  }
  
}

void showEvalSummary(const NumEffectState& state, const Weights& values)
{
  for (int y=1; y<=9; ++y) {
    for (int x=9; x>=1; --x) {
      const Position position(x,y);
      const Piece piece = state.getPieceOnBoard(position);
      std::cerr << std::setw(4) << PiecePair::pieceValue(state, piece, values);
    }
    std::cerr << "\n";
  }
}

void PiecePairTest::testSymmetryFile()
{
  PiecePair::init();
  Weights values(PiecePair::DIM);
  values.setRandom();

  PiecePair::sanitize(values);

  std::ifstream ifs(OslConfig::testCsaFile("FILES"));
  CPPUNIT_ASSERT(ifs);
  std::string file_name;
  for (int i=0;i<(isShortTest ? 10 : 200) && (ifs >> file_name) ; i++)
  {
    if (file_name == "") 
      break;
    file_name = OslConfig::testCsaFile(file_name);

    const Record rec=CsaFile(file_name).getRecord();
    const vector<osl::Move> moves=rec.getMoves();

    NumEffectState state(rec.getInitialState());
    for (unsigned int i=0; i<moves.size(); i++) {
      const Move m = moves[i];
      ApplyMoveOfTurn::doMove(state, m);

      NumEffectState state_r(state.rotate180());
      if (PiecePair::eval(state, values) != -PiecePair::eval(state_r, values))
      {
	std::cerr << state; showEvalSummary(state, values);
	std::cerr << state_r; showEvalSummary(state_r, values);
	std::cerr << "\n";
      }
      CPPUNIT_ASSERT(PiecePair::eval(state, values) == -PiecePair::eval(state_r, values));
#if 1
      NumEffectState state_h(state.flipHorizontal());
      if (PiecePair::eval(state, values) != PiecePair::eval(state_h, values))
      {
	std::cerr << state; showEvalSummary(state, values);
	std::cerr << state_h; showEvalSummary(state_h, values);
	std::cerr << "\n";
      }
      CPPUNIT_ASSERT(PiecePair::eval(state, values) == PiecePair::eval(state_h, values));
#endif
    }
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
