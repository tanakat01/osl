#include "osl/trace.h"
OSL_TRACE;

/* oraclePoolLastMove.cc
 */
#include "osl/checkmate/oraclePoolLastMove.h"
#include "osl/stl/hash_map.h"
#include <algorithm>

typedef osl::hash_map<int,const osl::checkmate::CheckHashRecord*,
		      __gnu_cxx::hash<int> > hash_map_t;

struct osl::checkmate::OraclePoolLastMove::Table 
{
  hash_map_t table;
  Player defense;
  Table(Player attacker) : defense(alt(attacker))
  {
  }
  /**
   * from と old ptype だけ見る
   */
  int makeKey(Position king_position, Move last_move) const
  {
    assert(! isOffBoard(getFrom(last_move)));
    assert(getPlayer(last_move) == defense);
    int result = king_position * POSITION_SIZE;
    result += getTo(last_move);
    result *= POSITION_SIZE;
    result += getFrom(last_move);
    result *= PTYPE_SIZE;
    result += getOldPtype(last_move);
    return result;
  }
  const CheckHashRecord *& get(Position king_position, Move last_move)
  {
    const int key = makeKey(king_position, last_move);
    return table[key];
  }
  const CheckHashRecord * find(Position king_position, Move last_move) const
  {
    const int key = makeKey(king_position, last_move);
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
OraclePoolLastMove::OraclePoolLastMove(Player attacker)
  : oracles(new Table(attacker))
{
}
  
osl::checkmate::
OraclePoolLastMove::~OraclePoolLastMove()
{
}
  
void osl::checkmate::
OraclePoolLastMove::addOracle(Position king_position, Move last_move, const CheckHashRecord* oracle)
{
  oracles->get(king_position,last_move) = oracle;
}
  
const osl::checkmate::CheckHashRecord *osl::checkmate::
OraclePoolLastMove::findOracle(Position king_position, Move last_move) const
{
  return oracles->find(king_position, last_move);
}

size_t osl::checkmate::
OraclePoolLastMove::size() const
{
  return oracles->size();
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
