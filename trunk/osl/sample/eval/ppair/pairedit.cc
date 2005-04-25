/* pairedit.cc
 */

#include "osl/eval/ppair/piecePairRawEval.h"
#include <boost/scoped_ptr.hpp>
#include <iostream>
#include <cstdlib>
#include <unistd.h>

/**
 * @file
 * PiecePairEvalTable に人為的に手を加える
 *
 * 試しに，玉の周り5x5 端では4x4 にいる敵の駒を+100してみる
 * 歩桂香は玉より下では加点しない，代わりに上を延ばす
 * 下にいる金は半分?
 * 頂点は半分?
 *
 * 参考
 * http://www32.ocn.ne.jp/~yss/book.html#SEC3
 * 桂、香の駒は玉が実際の位置よりももう１段上にいるとして計算している（桂香では敵玉から３段上が最大となる）
 */
using namespace osl;
using namespace osl::eval;

void usage(const char *prog)
{
  using namespace std;
  cerr << "Usage: " << prog << " [-f read-pair-file-name] [-o write-pair-file-name] "
       << endl;
  exit(1);
}

void adjust(PiecePairRawTable& table, 
	    Position pos1, PtypeO ptypeo1, // king
	    Position pos2, PtypeO ptypeo2, // attacker
	    int bonus)
{
  assert(getPtype(ptypeo1) == KING);
  assert(getPtype(ptypeo2) != KING);
  assert(getOwner(ptypeo1) != getOwner(ptypeo2));
  assert((bonus > 0) ^ (getOwner(ptypeo1) == BLACK));
  
  const unsigned int index1 = table.indexOf(pos1, ptypeo1);
  const unsigned int index2 = table.indexOf(pos2, ptypeo2);
  
  int val = table.valueOf(index1, index2);
  assert(val == table.valueOf(index2, index1));
  val += bonus;
  val = std::min(127, val);
  val = std::max(-127, val);
  table.valueOf(index1, index2) = val;
  table.valueOf(index2, index1) = val;
}

void adjustDual(PiecePairRawTable& table, 
		Position king, Position attacker, Ptype attackerType,
		int blackAttackBonus, int whiteAttackBonus)
{
  adjust(table, king, newPtypeO(BLACK, KING),
	 attacker, newPtypeO(WHITE, attackerType),
	 whiteAttackBonus);
  adjust(table, king, newPtypeO(WHITE, KING),
	 attacker, newPtypeO(BLACK, attackerType),
	 blackAttackBonus);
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

  boost::scoped_ptr<PiecePairRawTable> table(new PiecePairRawTable);
  table->loadFromBinaryFile(readPairFileName);

  // 通常の5x5の範囲
  for (int kingX=1; kingX<=9; ++kingX)
  {
    for (int kingY=1; kingY<=9; ++kingY)
    {
      const Position king(kingX,kingY);
      for (int attackerX = ((kingX==9) ? kingX-3 : kingX-2); 
	   attackerX <= ((kingX==1) ? kingX+3 : kingX+2); ++attackerX)
      {
	if ((attackerX < 1) || (attackerX > 9))
	  continue;
	for (int attackerY = ((kingY==9) ? kingY-3 : kingY-2); 
	     attackerY <= ((kingY==1) ? kingY+3 : kingY+2); ++attackerY)
	{
	  if ((attackerY < 1) || (attackerY > 9))
	    continue;
	  const Position attacker(attackerX,attackerY);
	  if (king == attacker)
	    continue;

	  adjustDual(*table, king, attacker, PPAWN,   100, -100);
	  adjustDual(*table, king, attacker, PLANCE,  100, -100);
	  adjustDual(*table, king, attacker, PKNIGHT, 100, -100);
	  adjustDual(*table, king, attacker, PBISHOP, 100, -100);
	  adjustDual(*table, king, attacker, PROOK,   100, -100);
	  adjustDual(*table, king, attacker, SILVER,  100, -100);
	  adjustDual(*table, king, attacker, BISHOP,  100, -100);
	  adjustDual(*table, king, attacker, ROOK,    100, -100);

	  // 金と成銀は1段目以外
	  if (attackerY != 1)
	  {
	    const int bonus = 
	      (attackerY >= kingY) ? 100 : 50;
	    adjust(*table, king, newPtypeO(WHITE, KING),
		   attacker, newPtypeO(BLACK, PSILVER),
		   bonus);
	    adjust(*table, king, newPtypeO(WHITE, KING),
		   attacker, newPtypeO(BLACK, GOLD),
		   bonus);
	  }
	  if (attackerY != 9)
	  {
	    const int bonus = 
	      (attackerY <= kingY) ? -100 : -50;
	    adjust(*table, king, newPtypeO(BLACK, KING),
		   attacker, newPtypeO(WHITE, PSILVER),
		   bonus);
	    adjust(*table, king, newPtypeO(BLACK, KING),
		   attacker, newPtypeO(WHITE, GOLD),
		   bonus);
	  }
	  // 歩は王と同列かより手前
	  if (attackerY >= kingY)
	  {
	    adjust(*table, king, newPtypeO(WHITE, KING),
		   attacker, newPtypeO(BLACK, PAWN),
		   100);
	  }
	  if (attackerY <= kingY)
	  {
	    adjust(*table, king, newPtypeO(BLACK, KING),
		   attacker, newPtypeO(WHITE, PAWN),
		   -100);
	  }
	} // attackerY
	// 桂香は長目にとる
	for (int attackerY = ((kingY==9) ? kingY-4 : kingY-3);
	     attackerY <= ((kingY==1) ? kingY+4 : kingY+3); ++attackerY)
	{
	  if ((attackerY < 1) || (attackerY > 9))
	    continue;
	  const Position attacker(attackerX,attackerY);
	  if (king == attacker)
	    continue;

	  // 王より手前, 25,45,65,85 は弊害が大きいので除く
	  if (! ((attackerY == 5)
		 && ((attackerX == 2)
		     || (attackerX == 4)
		     || (attackerX == 6)
		     || (attackerX == 8))))
	  {
	    if ((attackerY > kingY) && (attackerY > 2))
	    {
	      adjust(*table, king, newPtypeO(WHITE, KING),
		     attacker, newPtypeO(BLACK, LANCE),
		     100);
	      adjust(*table, king, newPtypeO(WHITE, KING),
		     attacker, newPtypeO(BLACK, KNIGHT),
		     100);
	    }
	    if ((attackerY < kingY) && (attackerY < 8))
	    {
	      adjust(*table, king, newPtypeO(BLACK, KING),
		     attacker, newPtypeO(WHITE, LANCE),
		     -100);
	      adjust(*table, king, newPtypeO(BLACK, KING),
		     attacker, newPtypeO(WHITE, KNIGHT),
		     -100);
	    }
	  }
	}
      }	// attackerX
    } // kingY
  } // kingX
  
  table->writeInBinaryFile(writePairFileName);
}


/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
