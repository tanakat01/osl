/* piecePairEvalTest.cc
 */
#include "osl/piecePairEval.h"
#include "osl/piecePairEval.tcc"
#include "osl/csaString.h"
#include "osl/bitSimpleState.h"
#include <boost/scoped_ptr.hpp>
#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

class piecePairEvalTest : public CppUnit::TestFixture {
  CPPUNIT_TEST_SUITE(piecePairEvalTest);
#if 0
  CPPUNIT_TEST(testIndex);
#endif
  CPPUNIT_TEST(testLoad);
  // testEval は testLoad の後にテストすること
  CPPUNIT_TEST(testEval);
  CPPUNIT_TEST_SUITE_END();
public:
  void testIndex();
  void testLoad();
  void testEval();
};

CPPUNIT_TEST_SUITE_REGISTRATION(piecePairEvalTest);

using namespace osl;

void testPieces(Piece p1, Piece p2)
{
  CPPUNIT_ASSERT(PiecePairEvalTable::indexOf(p1, p2) < PiecePairEvalTable::maxPairIndex);
  CPPUNIT_ASSERT(PiecePairEvalTable::indexOf(p2, p1) < PiecePairEvalTable::maxPairIndex);
}

void piecePairEvalTest::testEval()
{
  BitSimpleState state(HIRATE);
  const int start_value = PiecePairEval(state).getVal();
  const Move m1 = newMove(newPosition(7,7),newPosition(7,6),PAWN,PTYPE_EMPTY,false,BLACK);
  state.doMove(m1);
  CPPUNIT_ASSERT(state.isConsistent());

  const int value1 = PiecePairEval(state).getVal();
  const Move m12 = newMove(newPosition(3,3),newPosition(3,4),PAWN,PTYPE_EMPTY,false,WHITE);
  state.doMove(m12);
  CPPUNIT_ASSERT(state.isConsistent());
  const int value12 = PiecePairEval(state).getVal();
  std::cerr << "value is " << start_value 
	    << " ==> " << value1 
	    << " ==> " << value12 
	    << "\n";
  state.undoMove(m12);
  CPPUNIT_ASSERT(state.isConsistent());
  state.undoMove(m1);
  CPPUNIT_ASSERT(state.isConsistent());

  const Move m2 = newMove(newPosition(2,7),newPosition(2,6),PAWN,PTYPE_EMPTY,false,BLACK);
  state.doMove(m2);
  CPPUNIT_ASSERT(state.isConsistent());
  const int value2 = PiecePairEval(state).getVal();
  std::cerr << "value is " << start_value << " ==> " << value2 << "\n";
  state.undoMove(m2);
  CPPUNIT_ASSERT(state.isConsistent());

  const Move m3 = newMove(newPosition(8,7),newPosition(8,6),PAWN,PTYPE_EMPTY,false,BLACK);
  state.doMove(m3);
  CPPUNIT_ASSERT(state.isConsistent());
  const int value3 = PiecePairEval(state).getVal();
  std::cerr << "value is " << start_value << " ==> " << value3 << "\n";

  CPPUNIT_ASSERT(start_value < value1);
  CPPUNIT_ASSERT(value1 > value12);
  CPPUNIT_ASSERT(start_value < value2);
  CPPUNIT_ASSERT(value3 < value1);
  CPPUNIT_ASSERT(value3 < value2);
#if 0
  BitSimpleState state=CsaString(
"P1+NY+TO *  *  *  * -OU-KE-KY\n"
"P2 *  *  *  *  * -GI-KI *  *\n"
"P3 * +RY *  * +UM * -KI-FU-FU\n"
"P4 *  * +FU-FU *  *  *  *  *\n"
"P5 *  * -KE * +FU *  * +FU *\n"
"P6-KE *  * +FU+GI-FU *  * +FU\n"
"P7 *  * -UM *  *  *  *  *  *\n"
"P8 *  *  *  *  *  *  *  *  * \n"
"P9 * +OU * -GI *  *  *  * -NG\n"
"P+00HI00KI00KE00KY00FU00FU00FU00FU00FU00FU\n"
"P-00KI00KY00FU00FU\n"
"P-00AL\n"
"+\n").getInitialState();
  PiecePairEval eval(state);
  std::cerr << "value is " << eval.getVal() << "\n";

  state=CsaString(
"P1-KY-KE-GI-KI *  * -HI-KE-KY\n"
"P2 * -HI *  * -KA-OU *  *  * \n"
"P3-FU * -FU-FU-FU * -GI-FU-FU\n"
"P4 *  *  *  *  * -FU *  *  * \n"
"P5 * -FU * +KA *  *  *  *  * \n"
"P6 *  * +FU *  *  * +FU * +FU\n"
"P7+FU+FU * +FU+FU+FU+KE *  * \n"
"P8 * +GI+KI *  *  * +GI *  * \n"
"P9+KY+KE *  * +OU+KI *  * +KY\n"
"P+00FU\n"
"P+00FU\n"
"P+00KI\n"
"+\n").getInitialState();
  PiecePairEval eval2(state);
  std::cerr << "value is " << eval2.getVal() << "\n";
#endif
}

void piecePairEvalTest::testLoad()
{
  const char *filename = "../nodist/data/01.pairX";
  piecePairEvalTable.loadFromTextFile(filename);
}

void piecePairEvalTest::testIndex()
{
  for (int x=1; x<9; ++x)
  {
    for (int y=1; y<9; ++y)
    {
      const Position pos1 = newPosition(x,y);
      std::cerr << pos1 << " ";
      for (int ptype=PPAWN; ptype<=PTYPE_MAX; ++ptype)
      {
	const Piece p1 = newPiece(BLACK, static_cast<Ptype>(ptype), 0/*?*/, pos1);
	const unsigned int index = PiecePairEvalTable::indexOf(p1);
	CPPUNIT_ASSERT(index < PiecePairEvalTable::maxPieceIndex
		       || (std::cerr << p1 << "\n" << index << "\n" << PiecePairEvalTable::maxPieceIndex << "\n", 0));
	const Piece p1w = newPiece(WHITE, static_cast<Ptype>(ptype), 0/*?*/, pos1);
	CPPUNIT_ASSERT(PiecePairEvalTable::indexOf(p1w) < PiecePairEvalTable::maxPieceIndex);

	for (int x2=x; x2<9; ++x2)
	{
	  for (int y2=y; y2<9; ++y2)
	  {
	    Position pos2 = newPosition(x2,y2);
	    for (int ptype2=PPAWN; ptype2<=PTYPE_MAX; ++ptype2)
	    {
	      const Piece p2 = newPiece(BLACK, static_cast<Ptype>(ptype2), 0/*?*/, pos2);
	      const unsigned int index2 = PiecePairEvalTable::indexOf(p2);
	      CPPUNIT_ASSERT(index2 < PiecePairEvalTable::maxPieceIndex
			     || (std::cerr << p1 << "\n" << index << "\n" << PiecePairEvalTable::maxPieceIndex << "\n", 0));
	      const Piece p2w = newPiece(WHITE, static_cast<Ptype>(ptype2), 0/*?*/, pos2);
	      CPPUNIT_ASSERT(PiecePairEvalTable::indexOf(p2w) < PiecePairEvalTable::maxPieceIndex);

	      testPieces(p1, p1);
	      testPieces(p1w, p1w);
	      testPieces(p2, p2);
	      testPieces(p2, p2w);

	      testPieces(p1, p2);
	      testPieces(p1, p2w);
	      testPieces(p1w, p2);
	      testPieces(p1w, p2w);
	    }
	  }
	}

	for (int ptype2=PPAWN; ptype2<=PTYPE_MAX; ++ptype2)
	{
	  const Piece p2 = newPiece(BLACK, static_cast<Ptype>(ptype2), 0/*?*/, OFFBOARD);
	  const unsigned int index2 = PiecePairEvalTable::indexOf(p2);
	  CPPUNIT_ASSERT(index2 < PiecePairEvalTable::maxPieceIndex
			 || (std::cerr << p1 << "\n" << index << "\n" << PiecePairEvalTable::maxPieceIndex << "\n", 0));
	  const Piece p2w = newPiece(WHITE, static_cast<Ptype>(ptype2), 0/*?*/, OFFBOARD);
	  CPPUNIT_ASSERT(PiecePairEvalTable::indexOf(p2w) < PiecePairEvalTable::maxPieceIndex);

	  testPieces(p1, p1);
	  testPieces(p1w, p1w);
	  testPieces(p2, p2);
	  testPieces(p2, p2w);

	  testPieces(p1, p2);
	  testPieces(p1, p2w);
	  testPieces(p1w, p2);
	  testPieces(p1w, p2w);
	}
      }	// ptype
    } // x
  } // y
#if 0
  std::cerr << PiecePairEvalTable::maxPieceIndex << "\n";
  std::cerr << PiecePairEvalTable::maxPairIndex << "\n";
#endif
  boost::scoped_ptr<PiecePairEvalTable> ptr(new PiecePairEvalTable());
}


/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
