/* bigramPosition.cc
 */
#include "osl/apply_move/applyMove.h"
#include "osl/category/bigramPosition.h"
#include "osl/category/classify.h"
#include "osl/category/classify.tcc"
#include "osl/container/moveLogProbVector.h"
#include <fstream>
#include <iostream>
#include <stdexcept>

namespace osl
{
  namespace category
  {
    BigramTable BigramPosition::probTable(OSL_HOME, "prev");
    BigramTable SamePlayerBigramPosition::probTable(OSL_HOME, "prev-prev");
    BigramHistoryTable BigramHistory::probTable(1);
    const Move BigramHistory::keyMove = Move(Position(9,9), ROOK, WHITE);
  }
}

osl::category::BigramTable::
BigramTable() : table(new map_t)
{
  for (size_t i = 0; i < osl::PieceStand::order.capacity(); i++)
  {
    pieceMap[osl::PieceStand::order[i]] = i;
  }
  min = 100;
}

osl::category::BigramTable::
BigramTable(const char *oslHome, const char *name) : table(new map_t)
{
  for (size_t i = 0; i < osl::PieceStand::order.capacity(); i++)
  {
    pieceMap[osl::PieceStand::order[i]] = i;
  }

  std::string path(oslHome);

  path += "/data/bigram/";
  path += name;
  path += ".txt";
  init(path.c_str());
}

void osl::category::BigramTable::
init(const char *filename)
{
  min = osl::category::CategoryTraits::maxProb();
  FILE *fp = fopen(filename, "r");
  if (!fp)
  {
    std::cerr << "Failed to open bigram table " << filename << std::endl;
    return;
  }

  while (true)
  {
    char turn[2];
    int from1, to1, from2, to2, value;
    int ret;
    ret = fscanf(fp, "%1s %d %d %d %d %d\n", &turn,
		 &from1, &to1, &from2, &to2, &value);
    if (ret == EOF)
      break;
    else if (ret < 6)
    {
      std::cerr << "Unknown Entry " << from1 << " " << to1 << std::endl;
    }
    min = std::min(min, value);

    int key = (from1 << 24) | (to1 << 16) | (from2 << 8) | to2;
    if (turn[0] == '+')
      key |= 1 << 31;

    (*table)[key] = value;
  }
  if (fp)
    fclose(fp);
}

int osl::category::BigramTable::
moveToIndex(osl::Move move, bool from)
{
  osl::Position p = from ? move.from() : move.to();

  if (p.isPieceStand())
    return 100 + pieceMap[osl::unpromote(move.ptype())];
  else
    return (p.x() * 10) + p.y();
}

int osl::category::BigramTable::
moveToIndex(osl::Move move1, osl::Move move2)
{
  assert(move1.isNormal() && move2.isNormal());
  int value = (moveToIndex(move1, true) << 24)
    | (moveToIndex(move1, false) << 16)
    | (moveToIndex(move2, true) << 8)
    | (moveToIndex(move2, false));
  if (move2.player() == osl::BLACK)
    value |= 1 << 31;

  return value;
}

bool osl::category::BigramTable::
exist(osl::Move move1, osl::Move move2)
{
  if (table->find(moveToIndex(move1, move2)) != table->end())
    return true;
  else
    return false;
}

osl::category::BigramHistoryTable::BigramHistoryTable(int)
  : BigramTable(), history_length(0)
{
}

osl::Move osl::category::BigramHistoryTable::
indexToMove(int value, const CategoryEnv::effect_state_t& state)
{
  int from, to, mask;
  mask = (1 << 8) - 1;
  from = (value >> 8) & mask;
  to = value & mask;
  Position toP(to / 10, to % 10);
  if (from >= 100)
  {
    if (!state.getPieceAt(toP).isEmpty())
      return Move::INVALID();
    Ptype type = PieceStand::order[from - 100];
    Move move(toP, type, state.getTurn());
    if (state.isAlmostValidMove<false>(move))
      return move;
    else
      return Move::INVALID();
  }
  else
  {
    Position fromP(from / 10, from % 10);
    Piece p = state.getPieceAt(fromP);
    Piece toPiece = state.getPieceAt(toP);

    if (p.isEmpty() || p.owner() != state.getTurn()
	|| (!toPiece.isEmpty() && toPiece.owner() == state.getTurn()))
      return Move::INVALID();
    Move move(fromP, toP, p.ptype(),
	      toPiece.ptype(), false, state.getTurn());
    if (state.isAlmostValidMove<false>(move))
      return move;
    else
      return Move::INVALID();
  }
}

void osl::category::BigramHistoryTable::
setupTable(const SimpleState& initialState,
	   const CategoryEnv::effect_state_t& eState,
	   const container::MoveStack& history,
	   const osl::Move keyMove)
{
  table->clear();

  CategoryEnv::effect_state_t state(initialState);
  container::MoveStack genHistory;

  for (size_t i = 0; i < history.size(); i++)
  {
    const int decay = DECAY_VALUE * (history.size() - i) / 2;
    if (eState.getTurn() == state.getTurn()
	&& RETAIN_REALIZATION_PROBABILITY > decay)
    {
      CategoryEnv env(&state, 200, &genHistory);
      container::MoveLogProbVector moves;
      Classify<CategoryList<BigramPosition,
	CategoryList<SamePlayerBigramPosition, NullCategory> > >::generate(env, moves);

      for (size_t i = 0; i < moves.size(); i++)
      {
	int index = moveToIndex(keyMove, moves[i].getMove());
	if (moves[i].getLogProb() + decay < RETAIN_REALIZATION_PROBABILITY
	    && (table->find(index) == table->end()
		|| (*table)[index] > moves[i].getLogProb() + decay)
	    && indexToMove(index, eState).isValid())
	{
	  (*table)[index] = moves[i].getLogProb() + decay;
	}
      }
    }
    const Move move = history.lastMove(history.size() - i);
    apply_move::ApplyMoveOfTurn::doMove(state, move);
    genHistory.push(move);
  }
  // 最後の現在の局面は BigramPosition にまかせる
}

void osl::category::BigramHistoryTable::
generate(const CategoryEnv& env, MoveLogProbVector& out)
{
  if (env.depth > 3 || env.depth == 0)
    return;

  for (map_t::iterator it = table->begin();
       it != table->end();
       ++it)
  {
    assert(indexToMove(it->first, *env.state).isValid());
    if (it->second <= env.limit)
    {
      const Move move = indexToMove(it->first, *env.state);
      out.push_back(move, it->second);
      if (!move.from().isPieceStand()
	  && move.ptype() != KING
	  && move.ptype() != GOLD
	  && !isPromoted(move.ptype())
	  && (move.from().canPromote(move.player())
	      || move.to().canPromote(move.player())))
      {
	out.push_back(Move(move.from(), move.to(), promote(move.ptype()),
			   move.capturePtype(), true, move.player()),
		      it->second);
      }
    }
  }
}


/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
