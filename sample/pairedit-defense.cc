/* pairedit-defence.cc
 */

#include "osl/piecePairEval.h"
#include <iostream>
#include <cstdlib>
#include <unistd.h>

// PiecePairEvalTable に人為的に手を加える

using namespace osl;

void usage(const char *prog)
{
  using namespace std;
  cerr << "Usage: " << prog << " [-f read-pair-file-name] [-o write-pair-file-name] "
       << endl;
  exit(1);
}

void adjust(PiecePairEvalTable& table, 
	    Position pos1, PtypeO ptypeo1, // king
	    Position pos2, PtypeO ptypeo2, // defender
	    int bonus)
{
  assert(getPtype(ptypeo1) == KING);
  assert(getPtype(ptypeo2) != KING);
  assert(getOwner(ptypeo1) == getOwner(ptypeo2));
  assert((bonus > 0) == (getOwner(ptypeo1) == BLACK));
  
  const unsigned int index1 = table.indexOf(pos1, ptypeo1);
  const unsigned int index2 = table.indexOf(pos2, ptypeo2);
  
  int val = table.valueOf(index1, index2);
  assert(val == table.valueOf(index2, index1));
  val += bonus;
  val = std::min(127, val);
  val = std::max(-127, val);
  if (table.valueOf(index1, index2) + bonus != val)
    std::cerr << "overflow " << pos1 << ptypeo1 << pos2 << ptypeo2 
	      << " " << table.valueOf(index1, index2) + bonus << "\n";
  table.valueOf(index1, index2) = val;
  table.valueOf(index2, index1) = val;
}

void adjustDual(PiecePairEvalTable& table, 
		Position king, Position defender, Ptype defenderType,
		int blackBonus, int whiteBonus)
{
  adjust(table, king, newPtypeO(BLACK, KING),
	 defender, newPtypeO(BLACK, defenderType),
	 blackBonus);
  adjust(table, king, newPtypeO(WHITE, KING),
	 defender, newPtypeO(WHITE, defenderType),
	 whiteBonus);
}


int main(int argc, char **argv)
{
  const char *program_name = argv[0];
  bool error_flag = false;
  const char *readPairFileName = 0;
  const char *writePairFileName = 0;
  
  extern char *optarg;
  extern int optind;
  char c;
  while ((c = getopt(argc, argv, "f:o:vh")) != EOF)
  {
    switch(c)
    {
    case 'f':	readPairFileName = optarg;
      break;
    case 'o':	writePairFileName = optarg;
      break;
    default:	error_flag = true;
    }
  }
  argc -= optind;
  argv += optind;

  if (error_flag || (! readPairFileName) || (! writePairFileName))
    usage(program_name);

  PiecePairEvalTable table;
  table.loadFromBinaryFile(readPairFileName);

  // 通常の5x5の範囲
  for (int kingX=1; kingX<=9; ++kingX)
  {
    for (int kingY=1; kingY<=9; ++kingY)
    {
      const Position king = newPosition(kingX,kingY);
      for (int defenderX = kingX-3; defenderX <= kingX+3; ++defenderX)
      {
	if ((defenderX < 2) || (defenderX > 8))
	  continue;
	// 先手 馬限定
	for (int defenderY = kingY-2; defenderY <= kingY; ++defenderY)
	{
	  if ((defenderY < 1) || (defenderY > 9))
	    continue;
	  const Position defender = newPosition(defenderX,defenderY);
	  if (king == defender)
	    continue;

	  adjust(table, king, newPtypeO(BLACK, KING),
		 defender, newPtypeO(BLACK, PBISHOP),
		 100);
	} // defenderY
	// 後手馬
	for (int defenderY = kingY; defenderY <= kingY+2; ++defenderY)
	{
	  if ((defenderY < 1) || (defenderY > 9))
	    continue;
	  const Position defender = newPosition(defenderX,defenderY);
	  if (king == defender)
	    continue;
	  adjust(table, king, newPtypeO(WHITE, KING),
		 defender, newPtypeO(WHITE, PBISHOP),
		 -100);
	} // defenderY
      }	// defenderX
      // 金
      for (int defenderX = kingX-2; defenderX <= kingX+2; ++defenderX)
      {
	if ((defenderX < 1) || (defenderX > 9))
	  continue;
	for (int defenderY = kingY-1; defenderY <= kingY+1; ++defenderY)
	{
	  if ((defenderY < 1) || (defenderY > 9))
	    continue;
	  const Position defender = newPosition(defenderX,defenderY);
	  if (king == defender)
	    continue;

	  adjustDual(table, king, defender, GOLD,
		     100, -100);
	} // defenderY
      }	// defenderX
      // 銀
      for (int defenderX = kingX-1; defenderX <= kingX+1; ++defenderX)
      {
	if ((defenderX < 1) || (defenderX > 9))
	  continue;
	for (int defenderY = kingY-1; defenderY <= kingY+1; ++defenderY)
	{
	  if ((defenderY < 1) || (defenderY > 9))
	    continue;
	  const Position defender = newPosition(defenderX,defenderY);
	  if (king == defender)
	    continue;

	  adjustDual(table, king, defender, SILVER,
		     100, -100);
	} // defenderY
      }	// defenderX
      
    } // kingY
  } // kingX
  
  // adjustDual(table, king, defender, PSILVER, 100, -100);
  
  table.writeInBinaryFile(writePairFileName);
}


/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
