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
		      black_continuous_check(), white_continuous_check()
{
  black_continuous_check.push_back(0);
  white_continuous_check.push_back(0);
}

osl::RepetitionCounter::
RepetitionCounter(const RepetitionCounter& c)
  : order(c.order), black_continuous_check(c.black_continuous_check), 
    white_continuous_check(c.white_continuous_check)
{
  if (c.table)
    table.reset(new Table(*c.table));
}


osl::RepetitionCounter::
RepetitionCounter(const HashKey& initial) 
  : table(new Table()), order(1), 
    black_continuous_check(0), white_continuous_check(0)
{
  (*table)[initial].push_front(0);
  black_continuous_check.push_back(0); // TODO: fixme
  white_continuous_check.push_back(0);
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
  const Player turn = getPlayer(move);

  // 指した後の王手を検出
  using namespace move_classifier;
  if (PlayerMoveAdaptor<Check>::isMember(state, move))
  {
    if (turn == BLACK)
      black_continuous_check.push_back(black_continuous_check.back()+1);
    else
      white_continuous_check.push_back(white_continuous_check.back()+1);
  }
  else
  {
    if (turn == BLACK)
      black_continuous_check.push_back(0);
    else
      white_continuous_check.push_back(0);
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

void osl::RepetitionCounter::
pop(Player last_turn, HashKey last_key)
{
  if (last_turn == BLACK)
  {
    black_continuous_check.pop_back();
  }
  else
  {
    white_continuous_check.pop_back();
  }

  const Table::iterator p=table->find(last_key);
  assert(p != table->end());

  --order;
#ifndef NDEBUG
  const list_t::iterator q = p->second.begin();
  assert(q != p->second.end());
  assert(*q == order);
#endif
  p->second.pop_front();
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
  if (black_continuous_check.back() >= duration)
    return BLACK_LOSE;
  if (white_continuous_check.back() >= duration)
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

#if 0
namespace osl
{
  namespace 
  {
    void debug(const osl::vector<int>& v)
    {
      for (unsigned int i=0; i<v.size(); ++i) 
	std::cerr << v[i] << " ";
      std::cerr << "\n";
    }
  }
}
#endif

bool osl::operator==(const RepetitionCounter& l, const RepetitionCounter& r)
{
  if (*l.table != *r.table)
    return false;
  if (l.order != r.order)
    return false;
  if (l.black_continuous_check != r.black_continuous_check)
    return false;
  return (l.white_continuous_check == r.white_continuous_check);
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
