/* oraclePool.cc
 */
#include "osl/checkmate/oraclePool.h"
#include "osl/checkmate/checkHashRecord.h"
#include "osl/state/simpleState.h"
#include "osl/hash/hashKey.h"
#include "osl/centering3x3.h"
#include "osl/stl/hash_map.h"
#include "osl/stl/vector.h"
#include <algorithm>

namespace osl
{
  namespace checkmate
  {
    // TODO: list の方がメモリは使うが速いはず
    typedef vector<const CheckHashRecord*> vector_t;
    typedef hash_map<HashKey,vector_t> hash_map_t;
  }
} // namespace osl

/** 
 * とりあえず8近傍で判定してみる.
 * 持駒や25近傍などが他の候補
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
    const Offset offset = Board_Table.getOffsetForBlack(DIR);
    target += offset;	// 8 近傍全て試すなら手番による符合変換は不要
    const Piece piece = state.getPieceOnBoard(target);
    hash::Hash_Gen_Table.addHashKey(key, target, piece.ptypeO());
  }
  const HashKey makeKey(const SimpleState& state) const
  {
    const Position target_king=state.getKingPosition(defender);
    const Position center = Centering3x3::adjustCenter(target_king);

    HashKey key;
    hash::Hash_Gen_Table.addHashKey(key, center, 
			    state.getPieceOnBoard(center).ptypeO());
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
  void addOracle(const SimpleState& state, const CheckHashRecord* oracle)
  {
    const HashKey key = makeKey(state);
    vector_t& v = table[key];
    v.push_back(oracle);
  }
  template <bool is_attack>
  const CheckHashRecord * find(const SimpleState& state, PieceStand stand,
			       unsigned short& age) const;
  size_t size() const
  {
    return table.size();
  }
};

template <bool is_attack>
const osl::checkmate::CheckHashRecord *
osl::checkmate::OraclePool::
Table::find(const SimpleState& state, PieceStand stand,
	    unsigned short& age) const
{
  const HashKey key = makeKey(state);
  hash_map_t::const_iterator pos = table.find(key);
  if (pos == table.end())
    return 0;

  const vector_t& v = pos->second;
  if (v.size() >= age)
    return 0;
  for (; age<v.size(); ++age)
  {
    const CheckHashRecord *record = v[age];
    if (is_attack)
    {
      if (stand.hasMoreThan<BLACK>(record->proofPieces()))
	return record;
    }
    else
    {
      if (stand.hasMoreThan<BLACK>(record->disproofPieces()))
	return record;
    }
  }
  return 0;
}
/* ------------------------------------------------------------------------- */

osl::checkmate::
OraclePool::OraclePool(Player attacker)
  : proof_oracles(new Table(attacker)), disproof_oracles(new Table(attacker))
{
}
  
osl::checkmate::
OraclePool::~OraclePool()
{
}
  
void osl::checkmate::
OraclePool::addProofOracle(const SimpleState& state, 
			   const CheckHashRecord* oracle)
{
  assert(oracle->hasProofPieces());
  proof_oracles->addOracle(state, oracle);
}
void osl::checkmate::
OraclePool::addDisproofOracle(const SimpleState& state, 
			      const CheckHashRecord* oracle)
{
  assert(oracle->hasProofPieces());
  disproof_oracles->addOracle(state, oracle);
}
  
const osl::checkmate::CheckHashRecord *
osl::checkmate::
OraclePool::findProofOracle(const SimpleState& state, PieceStand black_stand,
			    unsigned short& age) const
{
  const PieceStand attack_stand 
    = (proof_oracles->defender == WHITE) ? black_stand : PieceStand(WHITE, state);
  return proof_oracles->find<true>(state, black_stand, age);
}

const osl::checkmate::CheckHashRecord *
osl::checkmate::
OraclePool::findDisproofOracle(const SimpleState& state, PieceStand black_stand,
			       unsigned short& age) const
{
  const PieceStand defense_stand 
    = (disproof_oracles->defender == BLACK) ? black_stand : PieceStand(WHITE, state);
  return disproof_oracles->find<false>(state, black_stand, age);
}

size_t osl::checkmate::
OraclePool::size() const
{
  return proof_oracles->size() + disproof_oracles->size();
}
  
/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
