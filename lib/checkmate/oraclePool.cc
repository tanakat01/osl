#include "osl/trace.h"
OSL_TRACE;

/* oraclePool.cc
 */
#include "osl/checkmate/oraclePool.h"
#include "osl/checkmate/checkHashRecord.h"
#include "osl/simpleState.h"
#include "osl/hashKeyEqual.h"
#include "osl/centering3x3.h"
#include <algorithm>
#include "osl/stl/hash_map.h"

namespace osl
{
  namespace checkmate
  {
    typedef hash_map<HashKey,const CheckHashRecord*> hash_map_t;
  }
} // namespace osl

/** 
 * とりあえず8近傍で判定してみる.
 * 持駒(特に証明駒)や25近傍などが他の候補
 */
struct osl::checkmate::OraclePool::Table 
{
  hash_map_t table;
  const Player defender;
  explicit Table(Player attacker) : defender(alt(attacker))
  {
  }
  template <Direction DIR>
  static void addKey(HashKey& key, const SimpleState& state, Position target)
  {
    const Offset offset = directionTable.getOffsetForBlack(DIR);
    target += offset;	// 8 近傍全て試すなら手番による符合変換は不要
    const Piece piece = state.getPieceOnBoard(target);
    hashGenTable.addHashKey(key, target, getPtypeO(piece));
  }
  HashKey makeKey(const SimpleState& state) const
  {
    const Position target_king=state.getKingPosition(defender);
    const Position center = Centering3x3::adjustCenter(target_king);

    HashKey key;
    hashGenTable.addHashKey(key, center, 
			    getPtypeO(state.getPieceOnBoard(center)));
    addKey<UL>(key, state, center);
    addKey<U> (key, state, center);
    addKey<UR>(key, state, center);
    addKey<L> (key, state, center);
    addKey<R> (key, state, center);
    addKey<DL>(key, state, center);
    addKey<D> (key, state, center);
    addKey<DR>(key, state, center);
    return key;
  }
  const CheckHashRecord *& operator[](const SimpleState& state)
  {
    const HashKey key = makeKey(state);
    return table[key];
  }
  const CheckHashRecord * find(const SimpleState& state) const
  {
    const HashKey key = makeKey(state);
    hash_map_t::const_iterator pos = table.find(key);
    if (pos != table.end())
      return pos->second;
    return 0;
  }
  size_t size() const
  {
    return table.size();
  }
};
  
osl::checkmate::
OraclePool::OraclePool(Player attacker)
  : oracles(new Table(attacker))
{
}
  
osl::checkmate::
OraclePool::~OraclePool()
{
}
  
void osl::checkmate::
OraclePool::addOracle(const SimpleState& state, const CheckHashRecord* oracle)
{
  assert(oracle->hasProofPieces());
  (*oracles)[state] = oracle;
}
  
const osl::checkmate::CheckHashRecord *
osl::checkmate::
OraclePool::findOracle(const SimpleState& state, PieceStand black_stand,
		       unsigned short& age) const
{
  if (age)
    return 0;
  
  const CheckHashRecord *record = oracles->find(state);
  if (record)
  {
    ++age;
    const PieceStand attack_stand 
      = (oracles->defender != BLACK) ? black_stand : PieceStand(WHITE, state);
    if (attack_stand.hasMoreThan<BLACK>(record->proofPieces()))
      return record;
  }
  return 0;
}

size_t osl::checkmate::
OraclePool::size() const
{
  return oracles->size();
}
  

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
