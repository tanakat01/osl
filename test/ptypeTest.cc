#include "osl/ptype.h"
#include <iostream>
#include <iomanip>
#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

class ptypeTest : public CppUnit::TestFixture {
  CPPUNIT_TEST_SUITE( ptypeTest );
  CPPUNIT_TEST( testCanDropTo );
  CPPUNIT_TEST( testMayPromote );
  CPPUNIT_TEST( testIsPromoted );
  CPPUNIT_TEST( testCanPromote );
  CPPUNIT_TEST( testPromote );
  CPPUNIT_TEST( testUnpromote );
  CPPUNIT_TEST( testPromoteUnpromote );
  CPPUNIT_TEST( testShow );
  CPPUNIT_TEST( testTable );
  CPPUNIT_TEST( testInput );
  CPPUNIT_TEST_SUITE_END();
 public:
  void testCanDropTo();
  void testMayPromote();
  void testIsPromoted();
  void testCanPromote();
  void testPromote();
  void testUnpromote();
  void testPromoteUnpromote();
  void testShow();
  void testTable();
  void testInput();
};

using namespace osl;
extern bool isShortTest;

CPPUNIT_TEST_SUITE_REGISTRATION(ptypeTest);

void ptypeTest::testInput(){
  std::istringstream is("GOLD ROOK PPAWN PAWN PGOLD PBISHOP");
  Ptype g;
  is >> g;
  CPPUNIT_ASSERT_EQUAL( GOLD, g );
  is >> g;
  CPPUNIT_ASSERT_EQUAL( ROOK, g );
  is >> g;
  CPPUNIT_ASSERT_EQUAL( PPAWN, g );
  is >> g;
  CPPUNIT_ASSERT_EQUAL( PAWN, g );
  is >> g;
  CPPUNIT_ASSERT_EQUAL( PTYPE_EMPTY, g );
  is >> g;
  CPPUNIT_ASSERT_EQUAL( PBISHOP, g );

}

void ptypeTest::testCanDropTo(){
  CPPUNIT_ASSERT_EQUAL( false, (PtypePlayerTraits<PAWN,BLACK>::canDropTo(newPosition(4,1))));
  CPPUNIT_ASSERT_EQUAL( false, canDropTo(BLACK,PAWN,newPosition(4,1)));
}
void ptypeTest::testMayPromote(){
  CPPUNIT_ASSERT((PtypePlayerTraits<PAWN,BLACK>::mayPromote(newPosition(9,2))));
  CPPUNIT_ASSERT((PtypePlayerTraits<PAWN,BLACK>::mayPromote(newPosition(8,4))));
  CPPUNIT_ASSERT((!PtypePlayerTraits<PAWN,BLACK>::mayPromote(newPosition(1,5))));

  CPPUNIT_ASSERT((PtypePlayerTraits<PAWN,WHITE>::mayPromote(newPosition(9,8))));
  CPPUNIT_ASSERT((PtypePlayerTraits<PAWN,WHITE>::mayPromote(newPosition(8,6))));
  CPPUNIT_ASSERT((!PtypePlayerTraits<PAWN,WHITE>::mayPromote(newPosition(1,5))));

  CPPUNIT_ASSERT((PtypePlayerTraits<SILVER,BLACK>::mayPromote(newPosition(9,2))));
  CPPUNIT_ASSERT((PtypePlayerTraits<SILVER,BLACK>::mayPromote(newPosition(8,4))));
  CPPUNIT_ASSERT((!PtypePlayerTraits<SILVER,BLACK>::mayPromote(newPosition(1,5))));

  CPPUNIT_ASSERT((PtypePlayerTraits<SILVER,WHITE>::mayPromote(newPosition(9,8))));
  CPPUNIT_ASSERT((PtypePlayerTraits<SILVER,WHITE>::mayPromote(newPosition(8,6))));
  CPPUNIT_ASSERT((!PtypePlayerTraits<SILVER,WHITE>::mayPromote(newPosition(1,5))));

  CPPUNIT_ASSERT((PtypePlayerTraits<KNIGHT,BLACK>::mayPromote(newPosition(9,3))));
  CPPUNIT_ASSERT((PtypePlayerTraits<KNIGHT,BLACK>::mayPromote(newPosition(8,5))));
  CPPUNIT_ASSERT((!PtypePlayerTraits<KNIGHT,BLACK>::mayPromote(newPosition(1,6))));

  CPPUNIT_ASSERT((PtypePlayerTraits<KNIGHT,WHITE>::mayPromote(newPosition(9,7))));
  CPPUNIT_ASSERT((PtypePlayerTraits<KNIGHT,WHITE>::mayPromote(newPosition(8,6))));
  CPPUNIT_ASSERT((!PtypePlayerTraits<KNIGHT,WHITE>::mayPromote(newPosition(1,2))));

  CPPUNIT_ASSERT((PtypePlayerTraits<LANCE,BLACK>::mayPromote(newPosition(1,9))));
  CPPUNIT_ASSERT((PtypePlayerTraits<LANCE,WHITE>::mayPromote(newPosition(8,2))));

  CPPUNIT_ASSERT((PtypePlayerTraits<ROOK,BLACK>::mayPromote(newPosition(1,9))));
  CPPUNIT_ASSERT((PtypePlayerTraits<ROOK,WHITE>::mayPromote(newPosition(8,2))));

  CPPUNIT_ASSERT((PtypePlayerTraits<BISHOP,BLACK>::mayPromote(newPosition(1,9))));
  CPPUNIT_ASSERT((PtypePlayerTraits<BISHOP,WHITE>::mayPromote(newPosition(8,2))));
  // 先手BISHOPが49,58,59,69などにいる場合はこれではチェックはできない．
  CPPUNIT_ASSERT((PtypePlayerTraits<BISHOP,BLACK>::mayPromote(newPosition(5,9))));

}
void ptypeTest::testIsPromoted(){
  CPPUNIT_ASSERT( isPromoted(PPAWN) == true);
  CPPUNIT_ASSERT( isPromoted(PROOK) == true);
  CPPUNIT_ASSERT( isPromoted(KING) == false);
  CPPUNIT_ASSERT( isPromoted(ROOK) == false);
}
static void checkCanPromote(Ptype ptype){
  if(isPromoted(ptype) || ptype==GOLD || ptype==KING){
    CPPUNIT_ASSERT( canPromote(ptype) == false);
  }
  else {
    CPPUNIT_ASSERT( canPromote(ptype) == true);
  }
}
void ptypeTest::testCanPromote(){
  for_each_piece_ptype(checkCanPromote);
}
void ptypeTest::testPromote(){
  CPPUNIT_ASSERT( promote(PAWN) == PPAWN);
  CPPUNIT_ASSERT( promote(ROOK) == PROOK);
}
void ptypeTest::testUnpromote(){
  CPPUNIT_ASSERT( unpromote(PPAWN) == PAWN);
  CPPUNIT_ASSERT( unpromote(PROOK) == ROOK);
  CPPUNIT_ASSERT( unpromote(KING) == KING);
  CPPUNIT_ASSERT( unpromote(ROOK) == ROOK);
}
// promote可能なら
static void checkPromoteUnpromote(Ptype ptype){
  if(canPromote(ptype)){
    CPPUNIT_ASSERT( unpromote(promote(ptype)) == ptype);
  }
}
void ptypeTest::testPromoteUnpromote(){
  for_each_piece_ptype(checkPromoteUnpromote);
}
static void checkTable(Ptype ptype){
  std::cout << ptype << ",Index=" << ptypeTable.getIndex(ptype) 
	    << ",maskLow=" << (mask_int_t)ptypeTable.getMaskLow(ptype) 
	    << ",moveMask=" << std::setbase(16) 
	    << ptypeTable.getMoveMask(ptype) 
	    << std::setbase(10) << std::endl;
}

void ptypeTest::testShow(){
  if (! isShortTest)
  {
    for_each_piece_ptype(checkTable);
    for(int i=0;i<2;i++){
      Player p=static_cast<Player>(-i);
      for(int j=0;j<SHORT_DIRECTION_SIZE;j++){
	Direction dir=static_cast<Direction>(j);
	for(int k=PPAWN;k<=PTYPE_MAX;k++){
	  Ptype ptype=static_cast<Ptype>(k);
	  std::cout << p << "," << dir << "," << ptype << "," << std::setbase(16) 
		    << ptypeTable.getShortMoveMask(p,static_cast<PtypeO>(k),dir)
		    << ","
		    << ptypeTable.getShortMoveMask(p,static_cast<PtypeO>(k-16),dir)
		    << std::setbase(10) << std::endl;
	}
      }
    }
  }
}

void ptypeTest::testTable(){
  CPPUNIT_ASSERT( ptypeTable.hasLongMove(LANCE) );
  CPPUNIT_ASSERT( ptypeTable.hasLongMove(ROOK) );
#if OSL_WORDSIZE == 64
#if 0
  CPPUNIT_ASSERT_EQUAL( PtypeFuns<PAWN>::indexMask,0x3ffffuLL);
  CPPUNIT_ASSERT_EQUAL( PtypeFuns<ROOK>::indexMask,0xc000000000uLL);
#endif
  CPPUNIT_ASSERT_EQUAL( (mask_int_t)ptypeTable.getMaskLow(PAWN),0x3ffffuLL);
  CPPUNIT_ASSERT_EQUAL( (mask_int_t)ptypeTable.getMaskLow(ROOK),0xc000000000uLL);
#elif OSL_WORDSIZE == 32
#if 0
  CPPUNIT_ASSERT_EQUAL( PtypeFuns<PAWN>::indexMask,(mask_int_t)0x3ffffu);
  CPPUNIT_ASSERT_EQUAL( PtypeFuns<ROOK>::indexMask,(mask_int_t)0xc0u);
#endif
  CPPUNIT_ASSERT_EQUAL( (mask_int_t)ptypeTable.getMaskLow(PAWN),0x3ffffu);
  CPPUNIT_ASSERT_EQUAL( (mask_int_t)ptypeTable.getMaskLow(ROOK),0xc0u);
#endif
 {
   int dx= -1, dy=8;
   Ptype ptype=ROOK;
   EffectContent effectContent=ptypeTable.getEffect(newPtypeO(BLACK,ptype),
						    newOffset32(dx,dy));
   CPPUNIT_ASSERT(! hasBlockableEffect(effectContent));
   CPPUNIT_ASSERT(! hasUnblockableEffect(effectContent));
 }
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
