/* bigramPosition.cc
 */
#include "osl/category/bigramPosition.h"
#include <fstream>
#include <iostream>
#include <stdexcept>

namespace osl
{
  namespace category
  {
    BigramTable BigramPosition::probTable(OSL_HOME, "prev");
    BigramTable SamePlayerBigramPosition::probTable(OSL_HOME, "prev-prev");
  }
}

osl::category::BigramTable::
BigramTable() : table(new map_t)
{
  for (size_t i = 0; i < osl::PieceStand::order.capacity(); i++)
  {
    pieceMap[osl::PieceStand::order[i]] = i;
  }
}

osl::category::BigramTable::
BigramTable(const char *oslHome, const char *name) : table(new map_t)
{
  for (size_t i = 0; i < osl::PieceStand::order.capacity(); i++)
  {
    pieceMap[osl::PieceStand::order[i]] = i;
  }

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

    int key = (from1 << 24) | (to1 << 16) | (from2 << 8) | to2;
    if (turn[0] == '+')
      key |= 1 << 31;

    (*table)[key] = value;
  }
  if (fp)
    fclose(fp);
}

int osl::category::BigramTable::
moveToIndex(osl::Move move, bool from)
{
  osl::Position p = from ? move.from() : move.to();

  if (p.isPieceStand())
    return 100 + pieceMap[osl::unpromote(move.ptype())];
  else
    return (p.x() * 10) + p.y();
}

int osl::category::BigramTable::
moveToIndex(osl::Move move1, osl::Move move2)
{
  assert(move1.isNormal() && move2.isNormal());
  int value = (moveToIndex(move1, true) << 24)
    | (moveToIndex(move1, false) << 16)
    | (moveToIndex(move2, true) << 8)
    | (moveToIndex(move2, false));
  if (move2.player() == osl::BLACK)
    value |= 1 << 31;

  return value;
}

bool osl::category::BigramTable::
exist(osl::Move move1, osl::Move move2)
{
  if (table->find(moveToIndex(move1, move2)) != table->end())
    return true;
  else
    return false;
}
/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
