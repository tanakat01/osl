/* piecePairEvalTest.cc
 */
#include "osl/piecePairEval.h"
#include "osl/csaString.h"
#include "osl/bitSimpleState.h"
#include <boost/scoped_ptr.hpp>
#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

class piecePairEvalTest : public CppUnit::TestFixture {
  CPPUNIT_TEST_SUITE(piecePairEvalTest);
  CPPUNIT_TEST(testIndex);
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
}

void piecePairEvalTest::testLoad()
{
  const char *filename = "../nodist/data/01.pair";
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
