/* midgameEval.cc
 */
#include "osl/eval/experimental/midgameEval.h"
#include "osl/eval/experimental/ptypeAttackedLong.h"
#include "osl/eval/experimental/ptypePosition.h"
#include "osl/eval/experimental/fromEffect.h"
#include "osl/eval/experimental/attackKing.h"
#include "osl/eval/experimental/defenseKing.h"
#include "osl/eval/experimental/neighbor.h"
#include "neighbor.cc" // for optimization
#include "osl/oslConfig.h"
#include <iostream>
#include <iomanip>
#include <fstream>

namespace osl
{
  using namespace osl::eval::experimental;
  namespace
  {
    bool initialized_flag = false;
    struct Features
    {
      const PtypeAttackedLong f0;
      const FromEffect f1;
      const PtypePosition f2;
      const AttackKing f3;
      const DefenseKing f4;
      const NeighborAll f5, f6, f7, f8, f9, f10;
      Features()
	: f2(), f3(), f4(), f5(U), f6(UL, UR), f7(L, R), f8(DL, DR), f9(D), f10(UUL, UUR)
      {
      }
    };
    const Features* factory() 
    {
      static Features features;
      return &features;
    }
    const Features *features = 0;
    CArray<Weights,11> weights;

    CArray<size_t,11> dimensions = {{
      PtypeAttackedLong::DIM, FromEffect::DIM, PtypePosition::DIM, AttackKing::DIM, DefenseKing::DIM,
      NeighborAll::DIM, NeighborAll::DIM, NeighborAll::DIM, NeighborAll::DIM, NeighborAll::DIM, NeighborAll::DIM, 
    }};
  }
}

#define UPDATE(id, new_state, last_move, old_value) features->f##id.evalWithUpdate(new_state, last_move, old_value, weights[id])
#define EVAL(id, state) features->f##id.eval(state, weights[id])
#define PIECEVALUE(id, state, p) features->f##id.pieceValue(state, p, weights[id])

osl::eval::experimental::
MidgameEval::MidgameEval(const NumEffectState& state)
  : piece(state), cache(INVALID)
{
  values[0]  = EVAL(0, state);
  values[1]  = EVAL(1, state);
  values[2]  = EVAL(2, state);
  values[3]  = EVAL(3, state);
  values[4]  = EVAL(4, state);
  values[5]  = EVAL(5, state);
  values[6]  = EVAL(6, state);
  values[7]  = EVAL(7, state);
  values[8]  = EVAL(8, state);
  values[9]  = EVAL(9, state);
  values[10] = EVAL(10, state);
}

bool osl::eval::experimental::
MidgameEval::initialized()
{
  return initialized_flag;
}

bool osl::eval::experimental::
MidgameEval::setUp(const char *filename)
{
  if (initialized_flag)
    return true;
  ::osl::features = factory();

  std::ifstream is(filename);
  int dummy_for_piece;
  is >> dummy_for_piece;
  
  for (size_t i=0; i<11; ++i) {
    weights[i].resetDimension(dimensions[i]);
    for (size_t j=0; j<dimensions[i]; ++j) {
      int val;
      is >> val;
      weights[i].setValue(j, val);
    }
  }
  initialized_flag = is;
  if (! is)
    std::cerr << "warning read weights failed in MidgameEval::setUp " << filename << "\n";
  return is;
}

bool osl::eval::experimental::
MidgameEval::setUp()
{
  std::string filename = OslConfig::home();
  filename += "/data/experimental-eval.txt";
  return setUp(filename.c_str());  
}

void osl::eval::experimental::
MidgameEval::update(const NumEffectState& new_state, Move last_move)
{
  piece.update(new_state, last_move);
  values[0]  = EVAL(0, new_state);
  values[1]  = UPDATE(1, new_state, last_move, values[1]);
  values[2]  = UPDATE(2, new_state, last_move, values[2]);
  values[3]  = UPDATE(3, new_state, last_move, values[3]);
  values[4]  = UPDATE(4, new_state, last_move, values[4]);
  values[5]  = UPDATE(5, new_state, last_move, values[5]);
  values[6]  = UPDATE(6, new_state, last_move, values[6]);
  values[7]  = UPDATE(7, new_state, last_move, values[7]);
  values[8]  = UPDATE(8, new_state, last_move, values[8]);
  values[9]  = UPDATE(9, new_state, last_move, values[9]);
  values[10] =UPDATE(10, new_state, last_move, values[10]);
  invalidateCache();
}

int osl::eval::experimental::
MidgameEval::pieceValue(const NumEffectState& state, Piece p)
{
  int sum = 0;
  sum += PIECEVALUE(0, state, p);
  sum += PIECEVALUE(1, state, p);
  sum += PIECEVALUE(2, state, p);
  sum += PIECEVALUE(3, state, p);
  sum += PIECEVALUE(4, state, p);
  sum += PIECEVALUE(5, state, p);
  sum += PIECEVALUE(6, state, p);
  sum += PIECEVALUE(7, state, p);
  sum += PIECEVALUE(8, state, p);
  sum += PIECEVALUE(9, state, p);
  sum += PIECEVALUE(10, state, p);

  return sum * 128 / 100;
}

void osl::eval::experimental::
MidgameEval::showEvalSummary(const NumEffectState& state)
{
  for (int y=1; y<=9; ++y) {
    for (int x=9; x>=1; --x) {
      const Position position(x,y);
      const Piece piece = state.getPieceOnBoard(position);
      if (piece.isPiece())
	std::cerr << std::setw(4) << pieceValue(state, piece);
      else
	std::cerr << "    ";
    }
    std::cerr << "\n";
  }
}

void osl::eval::experimental::
MidgameEval::setValues(const SimpleState& sstate, PieceValues& out)
{
  NumEffectState state(sstate);
  for (int i=0; i<Piece::SIZE; i++) {
    const Piece target = state.getPieceOf(i);
    out[i] = pieceValue(state, target);
  }  
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
