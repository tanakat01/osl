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
#include "osl/stl/slist.h"

typedef osl::slist<size_t> list_t;
typedef std::pair<osl::RepetitionCounter::MoveInfo,list_t> pair_t;
typedef osl::hash_map<osl::HashKey,pair_t> map_t;

struct osl::RepetitionCounter::Table : public map_t
{
};

osl::RepetitionCounter::MoveInfo::
MoveInfo(Move m, const SimpleState& s)
{
  // 指す前に王手を検出
  if (EffectUtil::isKingInCheck(BLACK, s))
    whiteWillLose = true;
  if (EffectUtil::isKingInCheck(WHITE, s))
    blackWillLose = true;
  // 指した後の王手を検出
}

osl::RepetitionCounter::
RepetitionCounter() : table(new Table())
{
}

osl::RepetitionCounter::
~RepetitionCounter()
{
}
#if 0
void osl::RepetitionCounter::
push(size_t order, Move move, const HashEffectState& state)
{
  (*table)[key].push_front(order);
}

size_t osl::RepetitionCounter::
countRepetition(const HashKey& key) const
{
  Table::const_iterator p=table->find(key);
  if (p == table->end())
    return 0;
  return p->second.size();
}

void osl::RepetitionCounter::
printOrders(const HashKey& key) const
{
}
#endif
/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
