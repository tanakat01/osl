/* piecePairEval.cc
 */
#include "osl/eval/piecePairEval.h"
#include <boost/static_assert.hpp>
#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>

namespace osl
{
  namespace eval
  {
    BOOST_STATIC_ASSERT(PiecePairEvalTable::maxPtypeOIndex == 32);
    // roundup が 2^n かつ 2 以上であることの確認
    BOOST_STATIC_ASSERT((PiecePairEval::ROUND_UP & (PiecePairEval::ROUND_UP-1))
			== 0);
    BOOST_STATIC_ASSERT(PiecePairEval::ROUND_UP >= 2);
  }
}

osl::eval::PiecePairEval::PiecePairEval(const SimpleState& state) 
  : val(0)
{
  for (int i=0; i<Piece::SIZE; i++) {
    for (int j=i; j<Piece::SIZE; j++) {
      val += Piece_Pair_Eval_Table.valueOf
	(PiecePairEvalTable::getIndexOfPieceNum(state, i), 
	 PiecePairEvalTable::getIndexOfPieceNum(state, j));
    }
  }
}

void osl::eval::PiecePairEval::
doSimpleMove(const SimpleState& state,Position from, Position to, 
	     int promoteMask)
{
  piece_pair_assert(state.getPieceAt(from) != Piece::EMPTY());
  piece_pair_assert(state.getPieceAt(to) == Piece::EMPTY());
  val += diffAfterSimpleMove(state, from, to, promoteMask);
}

#if 0
int osl::eval::PiecePairEval::    
computeValWithMove(Player, const SimpleState& state, Move move) const
{
  return roundUp(val + diffWithMove(state, move));
}
#endif

void osl::eval::PiecePairEval::
doDropMove(const SimpleState& state,Position to,Ptype ptype)
{
  piece_pair_assert(state.getPieceAt(to) == Piece::EMPTY());
  const Player player = state.getTurn();
  val += diffAfterDropMove(state, to, newPtypeO(player, ptype));
}

void osl::eval::PiecePairEval::
doCaptureMove(const SimpleState& state,
	      Position from, Position to, Piece victim,int promoteMask)
{
  piece_pair_assert(state.getPieceAt(from) != Piece::EMPTY());
  piece_pair_assert(state.getPieceAt(to) != Piece::EMPTY());
  val += diffAfterCaptureMove(state, from, to, victim.ptypeO(), promoteMask);
}

int osl::eval::PiecePairEval::
adjustPairs(const SimpleState& state,
	    unsigned int indexOld, unsigned int indexNew)
{
  int diff = 0;
  for (int i=0; i<Piece::SIZE; i++) 
  {
    const unsigned int target = 
      PiecePairEvalTable::getIndexOfPieceNum(state, i);
    diff -= Piece_Pair_Eval_Table.valueOf(target, indexOld);
    // 以下は target==indexOld で1回以上(駒台)マッチ
    diff += Piece_Pair_Eval_Table.valueOf(target, indexNew);
  }
  diff -= Piece_Pair_Eval_Table.valueOf(indexOld, indexNew); // 足しすぎた分
  diff += Piece_Pair_Eval_Table.valueOf(indexNew, indexNew);
  return diff;
}

int osl::eval::PiecePairEval::
adjustPairs(const SimpleState& state, 
	    unsigned int indexOld, unsigned int indexOld2, 
	    unsigned int indexNew, unsigned int indexNew2)
{
  int diff = 0;
  for (int i=0;i<Piece::SIZE; i++) 
  {
    const unsigned int target = 
      PiecePairEvalTable::getIndexOfPieceNum(state, i);
    diff += Piece_Pair_Eval_Table.valueOf(target, indexNew);
    diff += Piece_Pair_Eval_Table.valueOf(target, indexNew2);
    diff -= Piece_Pair_Eval_Table.valueOf(target, indexOld);
    diff -= Piece_Pair_Eval_Table.valueOf(target, indexOld2);
  }

  diff -= Piece_Pair_Eval_Table.valueOf(indexOld, indexNew);
  diff -= Piece_Pair_Eval_Table.valueOf(indexOld, indexNew2);
  diff -= Piece_Pair_Eval_Table.valueOf(indexOld2, indexNew);
  diff -= Piece_Pair_Eval_Table.valueOf(indexOld2, indexNew2);
  diff += Piece_Pair_Eval_Table.valueOf(indexOld, indexOld2);

  diff += Piece_Pair_Eval_Table.valueOf(indexNew, indexNew);
  diff += Piece_Pair_Eval_Table.valueOf(indexNew, indexNew2);
  diff += Piece_Pair_Eval_Table.valueOf(indexNew2, indexNew2);
  return diff;
}
    

osl::eval::PiecePairEvalTable::PiecePairEvalTable()
{
  values.fill();
}

osl::eval::PiecePairEvalTable::~PiecePairEvalTable()
{
}

void osl::eval::PiecePairEvalTable::writeInBinaryFile(const char *filename) const
{
  std::ofstream os(filename);
  os.write(reinterpret_cast<const char*>(&*values.begin()), sizeof(values));
}

bool osl::eval::PiecePairEvalTable::
loadFromBinaryFile(const char *filename) const
{
  std::cerr << "PiecePairEvalTable loading  " << filename << "\n";
  std::ifstream is(filename);
  is.read(reinterpret_cast<char*>(&*values.begin()), sizeof(values));
  if (! is)
    return false;

  return true;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
