#include "osl/record/opening/openingBook.h"
#include "osl/record/csaRecord.h"
#include "osl/record/compactBoard.h"
#include "osl/apply_move/applyMove.h"
#include "osl/oslConfig.h"
#include <boost/foreach.hpp>

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>
#include <iostream>

using namespace osl;

class OpeningBookTest : public CppUnit::TestFixture
{
  CPPUNIT_TEST_SUITE(OpeningBookTest);
  CPPUNIT_TEST(testOpen);
  CPPUNIT_TEST(testGetMoves);
  CPPUNIT_TEST(testMove);
  CPPUNIT_TEST(testCompactBoard);
  CPPUNIT_TEST(testCompactBoardOrder);
  CPPUNIT_TEST(testGetMaxWeight);
  CPPUNIT_TEST(testSumOfWeights);
  CPPUNIT_TEST(testDeleteLessWeightedMoves);
  CPPUNIT_TEST_SUITE_END();
public:
  void testOpen();
  void testGetMoves();
  void testMove();
  void testCompactBoard();
  void testCompactBoardOrder();
  void testGetMaxWeight();
  void testSumOfWeights();
  void testDeleteLessWeightedMoves();
};

CPPUNIT_TEST_SUITE_REGISTRATION(OpeningBookTest);

void OpeningBookTest::testOpen()
{
  osl::record::opening::WeightedBook book(osl::OslConfig::openingBook());
}

void OpeningBookTest::testGetMoves()
{
  osl::record::opening::WeightedBook book(osl::OslConfig::openingBook());
  osl::vector<osl::record::opening::WMove> moves = book.getMoves(book.getStartState());
  osl::vector<osl::record::opening::WMove> moves_nonzero = book.getMoves(book.getStartState(), false);
  BOOST_FOREACH(const osl::record::opening::WMove& move, moves_nonzero)
  {
    CPPUNIT_ASSERT(move.getWeight() > 0);
  }
  // moves usually include a (or more) zero weighted move. 
  CPPUNIT_ASSERT(moves_nonzero.size() < moves.size());
}

void OpeningBookTest::testMove()
{
  extern bool isShortTest;
  std::ifstream ifs(osl::OslConfig::testCsaFile("FILES"));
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
    std::string fullFileName = osl::OslConfig::testCsaFile(fileName);

    osl::Record rec=osl::CsaFile(fullFileName).getRecord();
    const osl::vector<osl::Move> moves=rec.getMoves();
    for (size_t i=0; i<moves.size(); ++i)
    {
      const osl::Move& m = moves[i];
      osl::record::opening::OMove om(m);
      CPPUNIT_ASSERT_EQUAL(m.from(), om.getFrom());
      CPPUNIT_ASSERT_EQUAL(m.to(), om.getTo());
      CPPUNIT_ASSERT_EQUAL(m.isPromote(), om.isPromote());
      CPPUNIT_ASSERT_EQUAL(m.capturePtype(), om.getCapturePtype());
      CPPUNIT_ASSERT_EQUAL(m.ptype(), om.getPtype());
      CPPUNIT_ASSERT_EQUAL(m.player(), om.getPlayer());
      CPPUNIT_ASSERT_EQUAL(m, om.operator osl::Move());
    }
  }
}

void OpeningBookTest::testCompactBoard()
{
  extern bool isShortTest;
  std::ifstream ifs(osl::OslConfig::testCsaFile("FILES"));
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
    std::string fullFileName = osl::OslConfig::testCsaFile(fileName);

    osl::Record rec=osl::CsaFile(fullFileName).getRecord();
    const osl::vector<osl::Move> moves=rec.getMoves();
    osl::SimpleState state(rec.getInitialState());
    // This doesn't test initial state itself but oh well...
    for (size_t i=0; i<moves.size(); ++i)
    {
      const osl::Move& m = moves[i];
      osl::ApplyMoveOfTurn::doMove(state, m);
      for (int p_index = 0; p_index < osl::Piece::SIZE; p_index++)
      {
	osl::Piece piece = state.getPieceOf(p_index);
	osl::record::OPiece opiece(piece);
	CPPUNIT_ASSERT_EQUAL(piece.position(), opiece.getPosition());
	CPPUNIT_ASSERT_EQUAL(piece.ptype(), opiece.getPtype());
	CPPUNIT_ASSERT_EQUAL(piece.owner(), opiece.getOwner());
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

void OpeningBookTest::testCompactBoardOrder()
{
  extern bool isShortTest;
  std::ifstream ifs(osl::OslConfig::testCsaFile("FILES"));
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
    std::string fullFileName = osl::OslConfig::testCsaFile(fileName);

    osl::Record rec=osl::CsaFile(fullFileName).getRecord();
    const osl::vector<osl::Move> moves=rec.getMoves();
    osl::SimpleState state(rec.getInitialState());
    // This doesn't test initial state itself but oh well...
    for (size_t i=0; i<moves.size(); ++i)
    {
      const osl::Move& m = moves[i];
      osl::ApplyMoveOfTurn::doMove(state, m);
      osl::record::CompactBoard board(state);

      std::ostringstream oss(std::ostringstream::out);
      oss << board;
      // test uniquness of CompactBoard representationg for given state.
      const std::string s = oss.str();
      char str[s.length() + 1];
      s.copy(str, s.length());
      str[s.length()] = '\0';
      // Swap pieces
      for (int i = 0; i < 1; i++)
      {
	for (int j = 0; j < 4; j++)
	{
	  char tmp = str[i * 4 + j];
	  str[i * 4 + j] = str[(40 - 1 - i) * 4 + j];
	  str[(40 - 1 - i) * 4 + j] = tmp;
	}
       }
      std::string board_string(str, s.length());
      std::istringstream iss(board_string);
      osl::record::CompactBoard tmp_board;
      iss >> tmp_board;
      // We need to do SimpleState -> CompactBoard convesion because
      // that's where sorting happens.
      osl::record::CompactBoard reconstructed_board(tmp_board.getState());
      std::ostringstream oss2(std::ostringstream::out);
      oss2 << reconstructed_board;
      CPPUNIT_ASSERT_EQUAL(oss.str(), oss2.str());
    }
  }
}

void OpeningBookTest::testGetMaxWeight()
{
  record::opening::WMoveContainer wmoves;
  CPPUNIT_ASSERT_EQUAL(0, record::opening::getMaxWeight(wmoves));

  const Move m76fu(Position(7,7),Position(7,6),PAWN,PTYPE_EMPTY,false,BLACK);
  const record::opening::WMove wm76fu(m76fu, 1, 200);
  wmoves.push_back(wm76fu);
  CPPUNIT_ASSERT_EQUAL(200, record::opening::getMaxWeight(wmoves));

  const Move m26fu(Position(2,7),Position(2,6),PAWN,PTYPE_EMPTY,false,BLACK);
  const record::opening::WMove wm26fu(m26fu, 2, 100);
  wmoves.push_back(wm26fu);
  CPPUNIT_ASSERT_EQUAL(200, record::opening::getMaxWeight(wmoves));

  const Move m36fu(Position(3,7),Position(3,6),PAWN,PTYPE_EMPTY,false,BLACK);
  const record::opening::WMove wm36fu(m36fu, 3, 300);
  wmoves.push_back(wm36fu);
  CPPUNIT_ASSERT_EQUAL(300, record::opening::getMaxWeight(wmoves));
}

void OpeningBookTest::testSumOfWeights()
{
  record::opening::WMoveContainer wmoves;
  CPPUNIT_ASSERT_EQUAL(0, record::opening::getMaxWeight(wmoves));

  const Move m76fu(Position(7,7),Position(7,6),PAWN,PTYPE_EMPTY,false,BLACK);
  const record::opening::WMove wm76fu(m76fu, 1, 200);
  wmoves.push_back(wm76fu);
  CPPUNIT_ASSERT_EQUAL(200, record::opening::getSumOfWeights(wmoves));

  const Move m26fu(Position(2,7),Position(2,6),PAWN,PTYPE_EMPTY,false,BLACK);
  const record::opening::WMove wm26fu(m26fu, 2, 100);
  wmoves.push_back(wm26fu);
  CPPUNIT_ASSERT_EQUAL(300, record::opening::getSumOfWeights(wmoves));

  const Move m36fu(Position(3,7),Position(3,6),PAWN,PTYPE_EMPTY,false,BLACK);
  const record::opening::WMove wm36fu(m36fu, 3, 300);
  wmoves.push_back(wm36fu);
  CPPUNIT_ASSERT_EQUAL(600, record::opening::getSumOfWeights(wmoves));
}

void OpeningBookTest::testDeleteLessWeightedMoves()
{
  const Move m76fu(Position(7,7),Position(7,6),PAWN,PTYPE_EMPTY,false,BLACK);
  const Move m26fu(Position(2,7),Position(2,6),PAWN,PTYPE_EMPTY,false,BLACK);
  const Move m36fu(Position(3,7),Position(3,6),PAWN,PTYPE_EMPTY,false,BLACK);

  const record::opening::WMove wm76fu(m76fu, 1, 300);
  const record::opening::WMove wm26fu(m26fu, 2, 200);
  const record::opening::WMove wm36fu(m36fu, 3, 100);

  // test 0
  record::opening::WMoveContainer wmoves0;
  record::opening::deleteLessWeightedMoves(wmoves0, 100);
  CPPUNIT_ASSERT_EQUAL((size_t)0u, wmoves0.size());

  // test many
  record::opening::WMoveContainer wmoves2;
  wmoves2.push_back(wm76fu);
  wmoves2.push_back(wm26fu);
  record::opening::deleteLessWeightedMoves(wmoves2, 100);
  CPPUNIT_ASSERT_EQUAL((size_t)2u, wmoves2.size());
  record::opening::deleteLessWeightedMoves(wmoves2, 200);
  CPPUNIT_ASSERT_EQUAL((size_t)2u, wmoves2.size());
  record::opening::deleteLessWeightedMoves(wmoves2, 201);
  CPPUNIT_ASSERT_EQUAL((size_t)1u, wmoves2.size());
  const record::opening::WMove wm1 = wmoves2.back();
  CPPUNIT_ASSERT_EQUAL(m76fu, wm1.getMove());
  record::opening::deleteLessWeightedMoves(wmoves2, 500);
  CPPUNIT_ASSERT_EQUAL((size_t)0u, wmoves2.size());

}

// ;;; local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
