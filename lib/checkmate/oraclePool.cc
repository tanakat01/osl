#include "osl/trace.h"
OSL_TRACE;

/* oraclePool.cc
 */
#include "osl/checkmate/oraclePool.h"
#include "osl/simpleState.h"
#include "osl/hashKeyEqual.h"
#include <algorithm>
#include "osl/stl/hash_map.h"

namespace osl
{
  namespace checkmate
  {
    typedef hash_map<HashKey,const CheckHashRecord*> hash_map_t;

    /** とりあえず8近傍で判定してみる
     * 持駒(特に証明駒)や25近傍などが他の候補
     */
    struct OraclePool::Table 
    {
      hash_map_t table;
      Player defense;
      Table(Player attacker) : defense(alt(attacker))
      {
      }
      template <Direction DIR>
      void addKey(HashKey& key, const SimpleState& state, Position target) const
      {
	const Offset offset = directionTable.getOffsetForBlack(DIR);
	target += offset;	// 8 近傍全て試すなら手番による符合変換は不要
	const Piece p = state.getPieceAt(target);
	if (isPiece(p))
	{
	  hashGenTable.addHashKey(key, target, getPtypeO(p));
	}
      }
      HashKey makeKey(const SimpleState& state) const
      {
	const Position targetKing=state.getKingPosition(defense);

	HashKey key;
	hashGenTable.addHashKey(key, targetKing, newPtypeO(defense, KING));
	addKey<UL>(key, state, targetKing);
	addKey<U>(key, state, targetKing);
	addKey<UR>(key, state, targetKing);
	addKey<L>(key, state, targetKing);
	addKey<R>(key, state, targetKing);
	addKey<DL>(key, state, targetKing);
	addKey<D>(key, state, targetKing);
	addKey<DR>(key, state, targetKing);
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
  
    OraclePool::OraclePool(Player attacker)
      : oracles(new Table(attacker))
    {
    }
  
    OraclePool::~OraclePool()
    {
    }
  
    void OraclePool::addOracle(const SimpleState& state,
			       const CheckHashRecord* oracle)
    {
      (*oracles)[state] = oracle;
    }
  
    const CheckHashRecord *OraclePool::findOracle(const SimpleState& state) const
    {
      return oracles->find(state);
    }

    size_t OraclePool::size() const
    {
      return oracles->size();
    }
  
  } // namespace checkmate
} // namespace osl


/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
