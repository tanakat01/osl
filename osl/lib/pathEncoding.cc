/* pathEncoding.cc
 */
#include "osl/pathEncoding.h"
#include <boost/random/mersenne_twister.hpp>
#include <iostream>

typedef boost::mt19937 random_t;
static random_t mtRandom;

osl::PathEncodingTable osl::pathEncodingTable;

osl::PathEncodingTable::
PathEncodingTable()
{
  for (size_t i=0; i<MaxEncodingLength; ++i)
  {
    for (size_t j=0; j<POSITION_SIZE; ++j)
    {
      for (int k=0; k<PTYPE_SIZE; ++k)
      {
	values[i][j][k] = ((unsigned long long)mtRandom() << 32) + mtRandom();
	// 手番を表現するため下位1bitをあけておく
	values[i][j][k] &= (~1);
      }
    }
  }
}

osl::PathEncodingTable::
~PathEncodingTable()
{
}

std::ostream& osl::operator<<(std::ostream& os, const osl::PathEncoding& path)
{
  os << std::hex << path.getPath() << std::dec << " " << path.getDepth();
  return os;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
