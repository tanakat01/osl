#include "osl/record/csaRecord.h"
#include "osl/record/openingBook.h"
#include "osl/record/compactBoard.h"
#include "osl/applyMove.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>
#include <iostream>

class OpeningBookTest : public CppUnit::TestFixture
{
  CPPUNIT_TEST_SUITE(OpeningBookTest);
  CPPUNIT_TEST(testMove);
  CPPUNIT_TEST(testCompactBoard);
  CPPUNIT_TEST_SUITE_END();
public:
  void testMove();
  void testCompactBoard();
};

CPPUNIT_TEST_SUITE_REGISTRATION(OpeningBookTest);

void OpeningBookTest::testMove()
{
  extern bool isShortTest;
  std::ifstream ifs(CSAFILES "/FILES");
  CPPUNIT_ASSERT(ifs);
  int max=100;
  if (isShortTest)
      max=10;
  std::string fileName;
  int i=0;
  while((ifs >> fileName) && (++i<max)) 
  {
    if (! isShortTest)
      std::cerr << fileName << " ";
    std::string fullFileName = CSAFILES "/";
    fullFileName += fileName;

    osl::Record rec=osl::CsaFile(fullFileName).getRecord();
    const osl::vector<osl::Move> moves=rec.getMoves();
    for (size_t i=0; i<moves.size(); ++i)
    {
      const osl::Move& m = moves[i];
      osl::record::opening::OMove om(m);
      CPPUNIT_ASSERT_EQUAL(osl::getFrom(m), om.getFrom());
      CPPUNIT_ASSERT_EQUAL(osl::getTo(m), om.getTo());
      CPPUNIT_ASSERT_EQUAL(osl::isPromote(m), om.isPromote());
      CPPUNIT_ASSERT_EQUAL(osl::getCapturePtype(m), om.getCapturePtype());
      CPPUNIT_ASSERT_EQUAL(osl::getPtype(m), om.getPtype());
      CPPUNIT_ASSERT_EQUAL(osl::getPlayer(m), om.getPlayer());
      CPPUNIT_ASSERT_EQUAL(m, static_cast<osl::Move>(om));
    }
  }
}

void OpeningBookTest::testCompactBoard()
{
  extern bool isShortTest;
  std::ifstream ifs(CSAFILES "/FILES");
  CPPUNIT_ASSERT(ifs);
  int max=100;
  if (isShortTest)
      max=10;
  std::string fileName;
  int i=0;
  while((ifs >> fileName) && (++i<max)) 
  {
    if (! isShortTest)
      std::cerr << fileName << " ";
    std::string fullFileName = CSAFILES "/";
    fullFileName += fileName;

    osl::Record rec=osl::CsaFile(fullFileName).getRecord();
    const osl::vector<osl::Move> moves=rec.getMoves();
    osl::SimpleState state(rec.getInitialState());
    // This doesn't test initial state itself but oh well...
    for (size_t i=0; i<moves.size(); ++i)
    {
      const osl::Move& m = moves[i];
      osl::ApplyMoveOfTurn::doMove(state, m);
      for (int p_index = 0; p_index < osl::PIECE_SIZE; p_index++)
      {
	osl::Piece piece = state.getPieceOf(p_index);
	osl::record::OPiece opiece(piece);
	CPPUNIT_ASSERT_EQUAL(osl::getPosition(piece), opiece.getPosition());
	CPPUNIT_ASSERT_EQUAL(osl::getPtype(piece), opiece.getPtype());
	CPPUNIT_ASSERT_EQUAL(osl::getOwner(piece), opiece.getOwner());
      }
      osl::record::CompactBoard board(state);
      CPPUNIT_ASSERT_EQUAL(state, board.getState());

      std::ostringstream oss(std::ostringstream::out);
      osl::record::CompactBoard reconstructed_board;
      oss << board;
      std::istringstream iss(oss.str());
      iss >> reconstructed_board;
      CPPUNIT_ASSERT_EQUAL(board.getState(), reconstructed_board.getState());
    }
  }
}

// ;;; local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
