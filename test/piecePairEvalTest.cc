/* piecePairEvalTest.cc
 */
#include "osl/piecePairEval.h"
#include <boost/scoped_ptr.hpp>
#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

class piecePairEvalTest : public CppUnit::TestFixture {
  CPPUNIT_TEST_SUITE( piecePairEvalTest );
  CPPUNIT_TEST(testIndex);
  CPPUNIT_TEST_SUITE_END();
public:
  void testIndex();
};

CPPUNIT_TEST_SUITE_REGISTRATION(piecePairEvalTest);

using namespace osl;

void piecePairEvalTest::testIndex()
{
  for (int x=1; x<9; ++x)
  {
    for (int y=1; y<9; ++y)
    {
      const Position pos1 = newPosition(x,y);
      for (int ptype=PPAWN; ptype<=PTYPE_MAX; ++ptype)
      {
	const Piece p1 = newPiece(BLACK, static_cast<Ptype>(ptype), 0/*?*/, pos1);
	const unsigned int index = PiecePairEvalTable::indexOf(p1);
	CPPUNIT_ASSERT(index < PiecePairEvalTable::maxPieceIndex
		       || (std::cerr << p1 << "\n" << index << "\n" << PiecePairEvalTable::maxPieceIndex << "\n", 0));
	const Piece p1w = newPiece(WHITE, static_cast<Ptype>(ptype), 0/*?*/, pos1);
	CPPUNIT_ASSERT(PiecePairEvalTable::indexOf(p1w) < PiecePairEvalTable::maxPieceIndex);
	for (int x2=1; x2<9; ++x2)
	{
	  for (int y2=1; y2<9; ++y2)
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

	      CPPUNIT_ASSERT(PiecePairEvalTable::indexOf(p1, p1w) < PiecePairEvalTable::maxPairIndex);
	      CPPUNIT_ASSERT(PiecePairEvalTable::indexOf(p1w, p1) < PiecePairEvalTable::maxPairIndex);
	      CPPUNIT_ASSERT(PiecePairEvalTable::indexOf(p2, p2w) < PiecePairEvalTable::maxPairIndex);
	      CPPUNIT_ASSERT(PiecePairEvalTable::indexOf(p2w, p2) < PiecePairEvalTable::maxPairIndex);
	      CPPUNIT_ASSERT(PiecePairEvalTable::indexOf(p1, p2w) < PiecePairEvalTable::maxPairIndex);
	      CPPUNIT_ASSERT(PiecePairEvalTable::indexOf(p2w, p1) < PiecePairEvalTable::maxPairIndex);
	      CPPUNIT_ASSERT(PiecePairEvalTable::indexOf(p1w, p2) < PiecePairEvalTable::maxPairIndex);
	      CPPUNIT_ASSERT(PiecePairEvalTable::indexOf(p2, p1w) < PiecePairEvalTable::maxPairIndex);
	    }
	  }
	}
      }
    }
  }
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
