#include "osl/piece.h"
#include "osl/pieceMask.h"
#include "osl/slowBsf.h"

#include <iomanip>
#include <iostream>
#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

class PieceTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE( PieceTest );
  CPPUNIT_TEST( testShow );
  CPPUNIT_TEST( testSize );
  CPPUNIT_TEST( testBsf );
  CPPUNIT_TEST( testAddPosition );
  CPPUNIT_TEST( testIsEmpty);
  CPPUNIT_TEST( testIsEdge);
  CPPUNIT_TEST( testIsOnBoardBy);
  CPPUNIT_TEST( testPromote);
  CPPUNIT_TEST( testPieceMask);
  CPPUNIT_TEST_SUITE_END();
 public:
  void testSize();
  void testShow();
  void testBsf();
  void testAddPosition();
  void testIsEmpty();
  void testIsEdge();
  void testIsOnBoardBy();
  void testPromote();
  void testPieceMask();
};

using namespace osl;
extern bool isShortTest;

CPPUNIT_TEST_SUITE_REGISTRATION(PieceTest);

void PieceTest::testSize(){
  CPPUNIT_ASSERT_EQUAL(sizeof(int), sizeof(Piece));
}

void PieceTest::testShow(){
  if (! isShortTest)
  {
    for(int num=0;num<PIECE_SIZE;num++)
      std::cerr << num << ":" << numTable.getPtype(num) 
	//	      << "," << std::setbase(16) << numTable.getMaskLow(num) 
		<< std::setbase(10) << std::endl;
  }
  //  std::cerr << newPiece(BLACK,PPAWN,0,newPosition(7,5)) << std::endl;
  //  std::cerr << newPiece(WHITE,KING,30,newPosition(1,9)) << std::endl;
}
void PieceTest::testBsf(){
  // std::cerr << std::endl << "PieceTest::testBsf()" << std::endl;
  for(unsigned int i=1;i<i+11111;i+=11111){
    CPPUNIT_ASSERT( bsf(i)==slowbsf(i) || (std::cerr << std::setbase(16)  << "," << i << "," << bsf(i) << "," << slowbsf(i) << std::setbase(10) << std::endl,0));
  }
}
void PieceTest::testAddPosition(){
  Piece p1=newPiece(BLACK,PPAWN,0,newPosition(7,5));
  CPPUNIT_ASSERT( getPosition(p1)==newPosition(7,5));
  p1+=newOffset(1,2);
  CPPUNIT_ASSERT( p1==newPiece(BLACK,PPAWN,0,newPosition(8,7)));
  p1=setPosition(p1,newPosition(6,4));
  CPPUNIT_ASSERT( p1==newPiece(BLACK,PPAWN,0,newPosition(6,4)));
}
void PieceTest::testIsEmpty(){
  CPPUNIT_ASSERT( !isEmpty(newPiece(BLACK,PPAWN,0,newPosition(8,7))));
  CPPUNIT_ASSERT( !isEmpty(newPiece(WHITE,KING,30,newPosition(6,4))));
  CPPUNIT_ASSERT( isEmpty(PIECE_EMPTY));
  CPPUNIT_ASSERT( !isEmpty(PIECE_EDGE));
}
void PieceTest::testIsEdge(){
  CPPUNIT_ASSERT( !isEdge(newPiece(BLACK,PPAWN,0,newPosition(8,7))));
  CPPUNIT_ASSERT( !isEdge(newPiece(WHITE,KING,30,newPosition(6,4))));
  CPPUNIT_ASSERT( !isEdge(PIECE_EMPTY));
  CPPUNIT_ASSERT( isEdge(PIECE_EDGE));
}
void PieceTest::testIsOnBoardBy(){
  Piece p1=newPiece(BLACK,PPAWN,0,newPosition(8,7));
  Piece p2=newPiece(WHITE,KING,30,newPosition(6,4));
  Piece p3=newPiece(BLACK,PAWN,0,OFFBOARD);
  Piece p4=newPiece(WHITE,ROOK,39,OFFBOARD);
  CPPUNIT_ASSERT( isOnBoardByOwner<BLACK>(p1));
  CPPUNIT_ASSERT( !isOnBoardByOwner<WHITE>(p1));
  CPPUNIT_ASSERT( !isOnBoardByOwner<BLACK>(p2));
  CPPUNIT_ASSERT( isOnBoardByOwner<WHITE>(p2));
  CPPUNIT_ASSERT( !isOnBoardByOwner<BLACK>(p3));
  CPPUNIT_ASSERT( !isOnBoardByOwner<WHITE>(p3));
  CPPUNIT_ASSERT( !isOnBoardByOwner<BLACK>(p4));
  CPPUNIT_ASSERT( !isOnBoardByOwner<WHITE>(p4));
  CPPUNIT_ASSERT( !isOnBoardByOwner<BLACK>(PIECE_EMPTY));
  CPPUNIT_ASSERT( !isOnBoardByOwner<WHITE>(PIECE_EMPTY));
  CPPUNIT_ASSERT( !isOnBoardByOwner<BLACK>(PIECE_EDGE));
  CPPUNIT_ASSERT( !isOnBoardByOwner<WHITE>(PIECE_EDGE));
}
void PieceTest::testPromote(){
  Piece p1=newPiece(BLACK,PAWN,0,newPosition(8,7));
  Piece p2=promote(p1);
  CPPUNIT_ASSERT( p2==newPiece(BLACK,PPAWN,0,newPosition(8,7)));
  Piece p3=unpromote(p2);
  CPPUNIT_ASSERT( p1==p3 );
  Piece p4=checkPromote(p1,0); 
  CPPUNIT_ASSERT( p1==p4 );
  Piece p5=checkPromote(p1,1); 
  CPPUNIT_ASSERT( p2==p5 );
  Piece p6=checkUnpromote(p2,0);
  CPPUNIT_ASSERT( p2==p6 );
  Piece p7=checkUnpromote(p2,1);
  CPPUNIT_ASSERT( p1==p7 );
}
void PieceTest::testPieceMask(){
  PieceMask pm;
  // std::cerr << pm << std::endl;
  for(int i=0;i<40;i++)
    pm.setNum(i);
  for(int i=5;i<30;i++)
    pm.clearNum(i);
#if OSL_WORDSIZE == 64
  CPPUNIT_ASSERT_EQUAL((mask_t)0xffc000001fuLL,pm.getMask(0));
#elif OSL_WORDSIZE == 32
  std::cerr << std::hex << (mask_t)0xc000001f << "\n";
  CPPUNIT_ASSERT_EQUAL((mask_t)0xc000001f,pm.getMask(0));
  CPPUNIT_ASSERT_EQUAL((mask_t)0xff,pm.getMask(1));
#endif
  for(int i=0;i<5;i++)
    CPPUNIT_ASSERT(pm.isSet(i));
  for(int i=5;i<30;i++)
    CPPUNIT_ASSERT(!pm.isSet(i));
  for(int i=30;i<40;i++)
    CPPUNIT_ASSERT(pm.isSet(i));
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
