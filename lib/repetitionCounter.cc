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

typedef osl::RepetitionCounter::pair_t pair_t;
typedef osl::RepetitionCounter::list_t list_t;
typedef osl::hash_map<osl::HashKey,list_t> map_t;

struct osl::RepetitionCounter::Table : public map_t
{
};

osl::RepetitionCounter::MoveInfo::
MoveInfo(Move m, const HashEffectState& s)
{
  setInfo(m, s);
}

void osl::RepetitionCounter::MoveInfo::
setInfo(Move m, const HashEffectState& s, bool debug)
{
  blackWillLose = false;
  whiteWillLose = false;
  assert(getPlayer(m) == s.getTurn());
  // 指す前に王手を検出
  if (EffectUtil::isKingInCheck(BLACK, s))
  {
    if (debug)
      std::cerr << "MoveInfo: " << "black in check\n";
    assert(s.getTurn() == BLACK);
    whiteWillLose = true;
  }
  if (EffectUtil::isKingInCheck(WHITE, s))
  {
    if (debug)
      std::cerr << "MoveInfo: " << "white in check\n";
    assert(s.getTurn() == WHITE);
    blackWillLose = true;
  }
  // 指した後の王手を検出
  using namespace move_classifier;
  if (PlayerMoveAdaptor<Check>::isMember(s, m))
  {
    if (s.getTurn() == BLACK)
    {
      if (debug)
      {
	std::cerr << "MoveInfo: " << "black do check\n";
      }
      blackWillLose = true;
    }
    else
    {
      if (debug)
	std::cerr << "MoveInfo: " << "white do check\n";
      whiteWillLose = true;
    }
  } 
}

std::ostream& osl::operator<<(std::ostream& os, 
			      const RepetitionCounter::MoveInfo& info)
{
  os << "[foul info: " 
     << info.blackWillLose << " " 
     << info.whiteWillLose << "]";
  return os;
}

osl::RepetitionCounter::
RepetitionCounter() : table(new Table())
{
}

osl::RepetitionCounter::
~RepetitionCounter()
{
}

void osl::RepetitionCounter::
push(size_t order, const HashEffectState& state, Move move)
{
  HashKey key = state.getHash();
  key = key.newHashWithMove(move);
  MoveInfo newInfo;
  newInfo.setInfo(move, state /*, true*/);
  pair_t pair = std::make_pair(newInfo, order);
  Table::iterator p=table->find(key);
  if (p == table->end())
  {
    (*table)[key].push_front(pair);
  }
  else
  {
    list_t& l = p->second;
    if (! (l.begin()->first == newInfo))
    {
      std::cerr << "Warning: same pasition in different status ";
      for (list_t::const_iterator q=l.begin(); q!=l.end(); ++q)
      {
	std::cerr << q->first << " " << q->second << ", ";
      }
      std::cerr << newInfo << " " << order << "\n";
      std::cerr << " " << order;
      std::cerr << "\n";
    }
    l.push_front(pair);
  }
}

osl::RepetitionCounter::MoveInfo osl::RepetitionCounter::
getLastMoveInfo(const HashKey& key) const
{
  Table::const_iterator p=table->find(key);
  if (p == table->end())
    return MoveInfo();
  return p->second.front().first;
}

size_t osl::RepetitionCounter::
countRepetition(const HashKey& key) const
{
  Table::const_iterator p=table->find(key);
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
    std::cerr << q->first << " " << q->second << " ";
  }
  std::cerr << "\n";
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
