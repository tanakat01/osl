/* repetitionCounter.cc
 */
#include "osl/repetitionCounter.h"
#include "osl/hashKey.h"
#include "osl/simpleState.h"
#include "osl/effectUtil.h"
#include "osl/move_classifier/check.h"
#include "osl/move_classifier/moveAdaptor.h"
#include "osl/simpleState.h"
#include "osl/stl/hash_map.h"
#include <iostream>

typedef osl::RepetitionCounter::list_t list_t;
typedef osl::hash_map<osl::HashKey,list_t> map_t;

struct osl::RepetitionCounter::Table : public map_t
{
};

osl::RepetitionCounter::
RepetitionCounter() : table(new Table()), order(0), 
		      black_continuous_check(0), white_continuous_check(0)
{
}

osl::RepetitionCounter::
RepetitionCounter(const HashKey& initial) 
  : table(new Table()), order(1), 
    black_continuous_check(0), white_continuous_check(0)
{
  (*table)[initial].push_front(0);
}

osl::RepetitionCounter::
~RepetitionCounter()
{
}

void osl::RepetitionCounter::
push(const HashEffectState& state, Move move)
{
  HashKey key = state.getHash();
  key = key.newHashWithMove(move);

  // 指した後の王手を検出
  using namespace move_classifier;
  if (PlayerMoveAdaptor<Check>::isMember(state, move))
  {
    if (state.getTurn() == BLACK)
      ++black_continuous_check;
    else
      ++white_continuous_check;
  }
  else
  {
    if (state.getTurn() == BLACK)
      black_continuous_check = 0;
    else
      white_continuous_check = 0;
  }

  const Table::iterator p=table->find(key);
  if (p == table->end())
  {
    (*table)[key].push_front(order);
  }
  else
  {
    list_t& l = p->second;
    l.push_front(order);
  }
  ++order;
}

int osl::RepetitionCounter::
getLastMove(const HashKey& key) const
{
  const Table::const_iterator p=table->find(key);
  if (p == table->end())
    return -1;
  return p->second.front();
}
int osl::RepetitionCounter::
getFirstMove(const HashKey& key) const
{
  const Table::const_iterator p=table->find(key);
  if (p == table->end())
    return -1;
  list_t::const_iterator q = p->second.begin();
  int result = *q++;
  while (q != p->second.end())
    result = *q++;
  return result;
}

osl::Sennichite osl::RepetitionCounter::
isSennichite(const HashEffectState& state, Move move) const
{
  HashKey key = state.getHash();
  key = key.newHashWithMove(move);
  const Table::const_iterator p=table->find(key);
  if (p == table->end())
    return NORMAL;

  // 現在3だと次で4
  if (p->second.size() < 3)
    return NORMAL;
  const unsigned int first_move = getFirstMove(key);
  const int duration = (order - first_move) / 2;
  if (black_continuous_check >= duration)
    return BLACK_LOSE;
  if (white_continuous_check >= duration)
    return WHITE_LOSE;
  return DRAW;
}

unsigned int osl::RepetitionCounter::
countRepetition(const HashKey& key) const
{
  const Table::const_iterator p=table->find(key);
  if (p == table->end())
    return 0;
  return p->second.size();
}

list_t osl::RepetitionCounter::
getRepetitions(const HashKey& key) const
{
  Table::const_iterator p=table->find(key);
  if (p == table->end())
    return list_t();
  return p->second;
}

void osl::RepetitionCounter::
printMatches(const HashKey& key) const
{
  Table::const_iterator p=table->find(key);
  if (p == table->end())
    return;
  const list_t& l = p->second;
  for (list_t::const_iterator q=l.begin(); q!=l.end(); ++q)
  {
    std::cerr << *q << " ";
  }
  std::cerr << "\n";
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
