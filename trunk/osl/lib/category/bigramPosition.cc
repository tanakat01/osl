/* bigramPosition.cc
 */
#include "osl/apply_move/applyMove.h"
#include "osl/category/bigramPosition.h"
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
    static BigramHelper bigramHelper = BigramHelper();
  }
}

osl::category::BigramHelper::
BigramHelper()
{
  for (size_t i = 0; i < osl::PieceStand::order.capacity(); i++)
  {
    pieceMap[osl::PieceStand::order[i]] = i;
  }
}

int osl::category::BigramHelper::
moveToIndex(osl::Move move, bool from)
{
  osl::Position p = from ? move.from() : move.to();

  if (p.isPieceStand())
    return 100 + pieceMap[osl::unpromote(move.ptype())];
  else
    return (p.x() * 10) + p.y();
}


int osl::category::BigramHelper::
moveToIndex(osl::Move move, osl::Player player)
{
  assert(move.isNormal());
  int value = (moveToIndex(move, true) << 8
	       | (moveToIndex(move, false)));
  if (player == osl::BLACK)
    value |= 1 << 31;

  return value;
}

osl::Move osl::category::BigramHelper::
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
    if (! Ptype_Table.canDropTo(state.getTurn(), type, toP))
      return Move::INVALID();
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

    if (! state.hasEffectByPiece(p, toP))
      return Move::INVALID();

    Move move = Move(fromP, toP, p.ptype(),
		     toPiece.ptype(), false, state.getTurn());
    if (!isPromoted(p.ptype())
	&& ! Ptype_Table.canDropTo(state.getTurn(), p.ptype(), toP))
    {
      move = Move(fromP, toP, promote(p.ptype()),
		  toPiece.ptype(), true, state.getTurn());
    }

    if (state.isAlmostValidMove<false>(move))
      return move;
    else
      return Move::INVALID();
  }
}


osl::category::BigramTable::
BigramTable() : table(new map_t)
{
}

osl::category::BigramTable::
BigramTable(const char *oslHome, const char *name) : table(new map_t)
{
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

    int key = (from1 << 8) | to1;
    int pos = (from2 << 8) | to2;
    if (turn[0] == '+')
    {
      key |= 1 << 31;
    }

    (*table)[key].push_back(std::make_pair(pos, value));
  }
  if (fp)
    fclose(fp);
}

void osl::category::BigramTable::
generate(const CategoryEnv& env, MoveLogProbVector& out, int back)
{
  assert(back == 1 || back == 2);
  const osl::Move key_move = env.history->lastMove(back);
  if (!key_move.isNormal())
    return;
  int index = bigramHelper.moveToIndex(key_move, env.state->getTurn());
  if (table->find(index) != table->end())
  {
    typedef osl::stl::vector<std::pair<int, int> > vector_t;
    vector_t moves = table->find(index)->second;
    for (size_t i = 0; i < moves.size(); i++)
    {
      if (moves[i].second > env.limit)
	break;
      
      const Move move = bigramHelper.indexToMove(moves[i].first, *env.state);
      if (move.isInvalid())
	continue;
      out.push_back(move, moves[i].second);
      if (!move.from().isPieceStand()
	  && move.ptype() != KING
	  && move.ptype() != GOLD
	  && !isPromoted(move.ptype())
	  && (move.from().canPromote(move.player())
	      || move.to().canPromote(move.player())))
      {
	const Move promoted_move(move.from(), move.to(),
				 promote(move.ptype()),
				 move.capturePtype(), true,
				 move.player());
	assert(env.state->isAlmostValidMove(promoted_move));
	out.push_back(promoted_move,
		      moves[i].second);
      }
    }
  }
}


osl::category::BigramHistoryTable::BigramHistoryTable(int) : table(new map_t)
{
}

void osl::category::BigramHistoryTable::
setupTable(const SimpleState& initialState,
	   const CategoryEnv::effect_state_t& eState,
	   const container::MoveStack& history)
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
      BigramPosition::generate(env, moves);
      SamePlayerBigramPosition::generate(env, moves);

      for (size_t i = 0; i < moves.size(); i++)
      {
	assert(!moves[i].getMove().isInvalid());
	int index = bigramHelper.moveToIndex(moves[i].getMove(),
					     eState.getTurn());
	if (moves[i].getLogProb() + decay < RETAIN_REALIZATION_PROBABILITY
	    && (table->find(index) == table->end()
		|| (*table)[index] > moves[i].getLogProb() + decay)
	    && !bigramHelper.indexToMove(index, eState).isInvalid())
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
    const Move move = bigramHelper.indexToMove(it->first, *env.state);
    if (move.isInvalid())
    {
      continue;
    }
    if (it->second <= env.limit)
    {
      assert(env.state->isAlmostValidMove(move));
      out.push_back(move, it->second);
      if (!move.from().isPieceStand()
	  && move.ptype() != KING
	  && move.ptype() != GOLD
	  && !isPromoted(move.ptype())
	  && (move.from().canPromote(move.player())
	      || move.to().canPromote(move.player())))
      {
	Move promoted_move(move.from(), move.to(), promote(move.ptype()),
			   move.capturePtype(), true, move.player());
	assert(env.state->isAlmostValidMove(promoted_move));
	out.push_back(promoted_move, it->second);
      }
    }
  }
}


/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
