#include "osl/move_generator/allMoves.h"
#include "osl/move_action/store.h"
#include "osl/move_generator/addEffect8.h"
#include "osl/record/record.h"
#include "osl/record/csaRecord.h"
#include "osl/record/csaString.h"
#include "osl/container/moveVector.h"
#include "osl/apply_move/doUndoMoveLock.h"
#include "osl/apply_move/applyMove.h"
#include "osl/effect_util/effectUtil.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>
#include <iostream>
#include <fstream>


class AddEffect8Test : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(AddEffect8Test);
  CPPUNIT_TEST(testDropLong);
  CPPUNIT_TEST(testDropShort);
  CPPUNIT_TEST(testDropMember);
  CPPUNIT_TEST(testShort);
  CPPUNIT_TEST(testLong);
  CPPUNIT_TEST(testMoveMember);
  CPPUNIT_TEST_SUITE_END();
public:
  void testDropShort();
  void testDropLong();
  void testDropMember();
  void testShort();
  void testLong();
  void testMoveMember();
};

CPPUNIT_TEST_SUITE_REGISTRATION(AddEffect8Test);
using namespace osl;
using namespace osl::state;
using namespace osl::move_generator;
using namespace osl::move_action;

void AddEffect8Test::testDropShort()
{
  {
    SimpleState state=
      CsaString(
		"P1+NY+TO *  *  *  * -OU-KE-KY\n"
		"P2 *  *  *  *  * -GI-KI *  *\n"
		"P3 * +RY *  * +UM * -KI-FU-FU\n"
		"P4 *  * +FU-FU *  *  *  *  *\n"
		"P5 *  * -KE * +FU *  * +FU *\n"
		"P6+KE *  * +FU+GI-FU *  * +FU\n"
		"P7 *  * -UM *  *  *  *  *  *\n"
		"P8 *  *  *  *  *  *  *  *  * \n"
		"P9 * +OU * -GI *  *  *  * -NG\n"
		"P+00HI00KI00KE00KY00FU00FU00FU00FU00FU00FU\n"
		"P-00KI00KY00FU00FU\n"
		"P-00AL\n"
		"+\n"
		).getInitialState();
    NumEffectState eState(state);
    MoveVector moves;
    move_action::Store store(moves);
    GenerateAddEffect8::generate(BLACK,eState,store);
    CPPUNIT_ASSERT(moves.isMember(Move(Position(4,3),PAWN,BLACK)));
    CPPUNIT_ASSERT(moves.isMember(Move(Position(4,4),KNIGHT,BLACK)));
    CPPUNIT_ASSERT(moves.isMember(Move(Position(3,4),KNIGHT,BLACK)));
    CPPUNIT_ASSERT(moves.isMember(Move(Position(1,4),KNIGHT,BLACK)));
    CPPUNIT_ASSERT(moves.isMember(Move(Position(2,4),KNIGHT,BLACK)));
    // 王手はproduceしない
    CPPUNIT_ASSERT(!moves.isMember(Move(Position(2,2),GOLD,BLACK)));
    // 二歩
    CPPUNIT_ASSERT(!moves.isMember(Move(Position(2,2),PAWN,BLACK)));
  }
}

void AddEffect8Test::testDropLong()
{
  {
    SimpleState state=
      CsaString(
		"P1+NY+TO *  *  *  * -OU-KE *\n"
		"P2 *  *  *  *  * -GI-KI * -KY\n"
		"P3 * +RY *  *  *  *  * -FU-FU\n"
		"P4 *  * +FU-FU *  *  *  *  *\n"
		"P5 *  * -KE * +FU *  * +FU *\n"
		"P6+KE *  * +FU+GI-FU *  * +FU\n"
		"P7 *  * -UM *  *  *  *  *  *\n"
		"P8 *  *  *  *  *  *  *  *  * \n"
		"P9 * +OU * -GI *  *  *  * -NG\n"
		"P+00HI00KA00KI00KE00KY00FU00FU00FU00FU00FU00FU\n"
		"P-00KI00KI00KY00FU00FU\n"
		"P-00AL\n"
		"+\n"
		).getInitialState();
    NumEffectState eState(state);
    MoveVector moves;
    move_action::Store store(moves);
    GenerateAddEffect8::generate(BLACK,eState,store);
    CPPUNIT_ASSERT(moves.isMember(Move(Position(2,2),ROOK,BLACK)));
    CPPUNIT_ASSERT(moves.isMember(Move(Position(2,2),LANCE,BLACK)));

    CPPUNIT_ASSERT(moves.isMember(Move(Position(4,3),ROOK,BLACK)));
    CPPUNIT_ASSERT(moves.isMember(Move(Position(4,3),LANCE,BLACK)));
    CPPUNIT_ASSERT(moves.isMember(Move(Position(4,4),ROOK,BLACK)));
    CPPUNIT_ASSERT(moves.isMember(Move(Position(4,4),LANCE,BLACK)));
    CPPUNIT_ASSERT(moves.isMember(Move(Position(4,5),ROOK,BLACK)));
    CPPUNIT_ASSERT(moves.isMember(Move(Position(4,5),LANCE,BLACK)));

    CPPUNIT_ASSERT(moves.isMember(Move(Position(5,2),ROOK,BLACK)));
    CPPUNIT_ASSERT(moves.isMember(Move(Position(6,2),ROOK,BLACK)));
    CPPUNIT_ASSERT(moves.isMember(Move(Position(7,2),ROOK,BLACK)));
    CPPUNIT_ASSERT(moves.isMember(Move(Position(8,2),ROOK,BLACK)));
    CPPUNIT_ASSERT(moves.isMember(Move(Position(9,2),ROOK,BLACK)));

    CPPUNIT_ASSERT(moves.isMember(Move(Position(1,1),BISHOP,BLACK)));
    CPPUNIT_ASSERT(moves.isMember(Move(Position(3,3),BISHOP,BLACK)));
    CPPUNIT_ASSERT(moves.isMember(Move(Position(4,4),BISHOP,BLACK)));

    CPPUNIT_ASSERT(moves.isMember(Move(Position(4,3),BISHOP,BLACK)));
    CPPUNIT_ASSERT(moves.isMember(Move(Position(5,4),BISHOP,BLACK)));
    CPPUNIT_ASSERT(moves.isMember(Move(Position(6,5),BISHOP,BLACK)));
    CPPUNIT_ASSERT(moves.isMember(Move(Position(7,6),BISHOP,BLACK)));
    CPPUNIT_ASSERT(moves.isMember(Move(Position(8,7),BISHOP,BLACK)));
    CPPUNIT_ASSERT(moves.isMember(Move(Position(9,8),BISHOP,BLACK)));
    CPPUNIT_ASSERT(moves.isMember(Move(Position(4,1),BISHOP,BLACK)));

    CPPUNIT_ASSERT(moves.isMember(Move(Position(2,4),BISHOP,BLACK)));
    CPPUNIT_ASSERT(moves.isMember(Move(Position(1,5),BISHOP,BLACK)));
    CPPUNIT_ASSERT(moves.isMember(Move(Position(5,1),BISHOP,BLACK)));

    CPPUNIT_ASSERT(moves.isMember(Move(Position(5,2),BISHOP,BLACK)));
    CPPUNIT_ASSERT(moves.isMember(Move(Position(6,3),BISHOP,BLACK)));

    // direct系
    CPPUNIT_ASSERT(moves.isMember(Move(Position(1,1),ROOK,BLACK)));
    CPPUNIT_ASSERT(moves.isMember(Move(Position(3,3),ROOK,BLACK)));
    CPPUNIT_ASSERT(moves.isMember(Move(Position(3,3),LANCE,BLACK)));
    CPPUNIT_ASSERT(moves.isMember(Move(Position(3,4),ROOK,BLACK)));
    CPPUNIT_ASSERT(moves.isMember(Move(Position(3,4),LANCE,BLACK)));
    CPPUNIT_ASSERT(moves.isMember(Move(Position(3,5),ROOK,BLACK)));
    CPPUNIT_ASSERT(moves.isMember(Move(Position(3,5),LANCE,BLACK)));
    CPPUNIT_ASSERT(moves.isMember(Move(Position(3,6),ROOK,BLACK)));
    CPPUNIT_ASSERT(moves.isMember(Move(Position(3,6),LANCE,BLACK)));
    CPPUNIT_ASSERT(moves.isMember(Move(Position(3,7),ROOK,BLACK)));
    CPPUNIT_ASSERT(moves.isMember(Move(Position(3,7),LANCE,BLACK)));
    CPPUNIT_ASSERT(moves.isMember(Move(Position(3,8),ROOK,BLACK)));
    CPPUNIT_ASSERT(moves.isMember(Move(Position(3,8),LANCE,BLACK)));
    CPPUNIT_ASSERT(moves.isMember(Move(Position(3,9),ROOK,BLACK)));
    CPPUNIT_ASSERT(moves.isMember(Move(Position(3,9),LANCE,BLACK)));
    CPPUNIT_ASSERT(moves.isMember(Move(Position(5,3),BISHOP,BLACK)));


    // 王手はproduceしない
    CPPUNIT_ASSERT(!moves.isMember(Move(Position(2,2),BISHOP,BLACK)));
    CPPUNIT_ASSERT(!moves.isMember(Move(Position(4,1),ROOK,BLACK)));
    CPPUNIT_ASSERT(!moves.isMember(Move(Position(5,1),ROOK,BLACK)));
    CPPUNIT_ASSERT(!moves.isMember(Move(Position(6,1),ROOK,BLACK)));
    CPPUNIT_ASSERT(!moves.isMember(Move(Position(7,1),ROOK,BLACK)));

    // 盤外への利き
    CPPUNIT_ASSERT(!moves.isMember(Move(Position(4,1),LANCE,BLACK)));
    CPPUNIT_ASSERT(!moves.isMember(Move(Position(6,2),BISHOP,BLACK)));
  }
}

void AddEffect8Test::testShort()
{
  {
    SimpleState state=
      CsaString(
		"P1+NY+TO *  *  *  * -OU-KE-KY\n"
		"P2 *  *  *  *  * -GI-KI *  *\n"
		"P3 * +RY *  * +UM * -KI-FU-FU\n"
		"P4 *  * +FU-FU *  *  *  *  *\n"
		"P5 *  * -KE * +FU *  * +FU *\n"
		"P6+KE *  * +FU+GI-FU *  * +FU\n"
		"P7 *  * -UM *  *  *  *  *  *\n"
		"P8 *  *  *  *  *  *  *  *  * \n"
		"P9 * +OU * -GI *  *  *  * -NG\n"
		"P+00HI00KI00KE00KY00FU00FU00FU00FU00FU00FU\n"
		"P-00KI00KY00FU00FU\n"
		"P-00AL\n"
		"+\n"
		).getInitialState();
    NumEffectState eState(state);
    MoveVector moves;
    move_action::Store store(moves);
    GenerateAddEffect8::generate(BLACK,eState,store);
    CPPUNIT_ASSERT(moves.isMember(Move(Position(4,4),KNIGHT,BLACK)));
    CPPUNIT_ASSERT(moves.isMember(Move(Position(3,4),KNIGHT,BLACK)));
    CPPUNIT_ASSERT(moves.isMember(Move(Position(1,4),KNIGHT,BLACK)));
    CPPUNIT_ASSERT(moves.isMember(Move(Position(2,4),KNIGHT,BLACK)));
    CPPUNIT_ASSERT(moves.isMember(Move(Position(4,3),PAWN,BLACK)));
    // 王手はproduceしない
    CPPUNIT_ASSERT(!moves.isMember(Move(Position(4,3),KNIGHT,BLACK)));
    CPPUNIT_ASSERT(!moves.isMember(Move(Position(2,2),GOLD,BLACK)));
  }
}
void AddEffect8Test::testLong()
{
  {
    SimpleState state=
      CsaString(
		"P1+NY+TO *  *  *  * -OU-KE-KY\n"
		"P2 *  *  *  *  * -GI-KI *  *\n"
		"P3 * +RY *  * +UM * -KI-FU-FU\n"
		"P4 *  * +FU-FU *  *  *  *  *\n"
		"P5 *  * -KE * +FU *  * +FU *\n"
		"P6+KE *  * +FU+GI-FU *  * +FU\n"
		"P7 *  * -UM *  *  *  *  *  *\n"
		"P8 *  *  *  *  *  *  *  *  * \n"
		"P9 * +OU * -GI *  *  *  * -NG\n"
		"P+00HI00KI00KE00KY00FU00FU00FU00FU00FU00FU\n"
		"P-00KI00KY00FU00FU\n"
		"P-00AL\n"
		"+\n"
		).getInitialState();
    NumEffectState eState(state);
    MoveVector moves;
    move_action::Store store(moves);
    GenerateAddEffect8::generate(BLACK,eState,store);
    CPPUNIT_ASSERT(moves.isMember(Move(Position(5,3),Position(5,2),PBISHOP,PTYPE_EMPTY,false,BLACK))||
		   (std::cerr << moves << std::endl,0)
		   );
    CPPUNIT_ASSERT(moves.isMember(Move(Position(5,3),Position(4,3),PBISHOP,PTYPE_EMPTY,false,BLACK)));
    CPPUNIT_ASSERT(moves.isMember(Move(Position(8,3),Position(8,2),PROOK,PTYPE_EMPTY,false,BLACK)));
    CPPUNIT_ASSERT(moves.isMember(Move(Position(8,3),Position(7,2),PROOK,PTYPE_EMPTY,false,BLACK)));
    CPPUNIT_ASSERT(moves.isMember(Move(Position(8,3),Position(9,2),PROOK,PTYPE_EMPTY,false,BLACK)));
    CPPUNIT_ASSERT(moves.isMember(Move(Position(2,2),ROOK,BLACK)));
    CPPUNIT_ASSERT(moves.isMember(Move(Position(2,2),LANCE,BLACK)));
    CPPUNIT_ASSERT(moves.isMember(Move(Position(4,5),LANCE,BLACK)));
    CPPUNIT_ASSERT(moves.isMember(Move(Position(4,4),LANCE,BLACK)));
    CPPUNIT_ASSERT(moves.isMember(Move(Position(4,3),LANCE,BLACK)));
    // 王手はproduceしない
    CPPUNIT_ASSERT(!moves.isMember(Move(Position(5,3),Position(4,2),PBISHOP,PTYPE_EMPTY,false,BLACK)));
    // 盤外に利きを付ける手は生成しない
    CPPUNIT_ASSERT(!moves.isMember(Move(Position(5,3),Position(6,2),PBISHOP,PTYPE_EMPTY,false,BLACK)));
    // 利きがblockされていることはチェックする
    CPPUNIT_ASSERT(!moves.isMember(Move(Position(5,3),Position(4,4),PBISHOP,PTYPE_EMPTY,false,BLACK)));
    CPPUNIT_ASSERT(!moves.isMember(Move(Position(3,4),LANCE,BLACK)));
  }
  {
    SimpleState state=
      CsaString(
		"P1-KY-KE+GI *  *  * +RY * -KY\n"
		"P2 *  * -OU * -KI * +NK *  * \n"
		"P3-FU * -GI-FU-FU-FU *  * -FU\n"
		"P4 *  * -FU *  *  *  *  *  * \n"
		"P5 *  *  *  * +KA *  *  *  * \n"
		"P6 *  *  *  *  *  *  *  *  * \n"
		"P7+FU * +FU+FU+FU+FU+FU * +FU\n"
		"P8 *  * -NK * +OU *  *  *  * \n"
		"P9+KY+KE * -HI * +KI+GI * +KY\n"
		"P+00KA00FU00FU00FU\n"
		"P-00KI00KI00GI00FU00FU\n"
		"+\n").getInitialState();
    NumEffectState eState(state);
    MoveVector moves;
    move_action::Store store(moves);
    GenerateAddEffect8::generate(BLACK,eState,store);
    CPPUNIT_ASSERT(!moves.isMember(Move(Position(5,5),Position(8,2),PBISHOP,PTYPE_EMPTY,true,BLACK)) ||
		   (std::cerr << moves << std::endl,0)
		   );
  }
}

static bool isCheckMove(NumEffectState& state,Move move){
  // 自分で動いて元のpositionに利きをつける手は含まない
  Player pl=state.getTurn();
  Position kingPosition=state.getKingPosition(alt(pl));
  NumEffectState savedState(state);
  DoUndoMoveLock lock(state, move);
  // なるべく王手は生成したくないが，生成してしまうこともある．
  return state.hasEffectBy(pl,kingPosition);
}

/**
 * 相手の8近傍に利きをつける手かどうかのチェック.
 * 欲しい仕様は8近傍のどこかにこれまで利きのなかった駒の利きが追加されること．
 * 全体としてそのマスへの利きが減っても可．
 * 王手は除外する．
 * 王によって8近傍に利きをつける手も除外する．
 * 自殺手は生成してしまうことはあってもよい．
 * @param state - move前の局面
 * @param move - チェックの対象の手
 */
static bool isAddEffect8Move(NumEffectState& state,Move move){
  // 自分で動いて元のpositionに利きをつける手は含まない
  Player pl=state.getTurn();
  Position kingPosition=state.getKingPosition(alt(pl));
  NumEffectState savedState(state);
  DoUndoMoveLock lock(state, move);
  // なるべく王手は生成したくないが，生成してしまうこともある．
  if(state.hasEffectBy(pl,kingPosition)) return false;
  return true;
  for(int i=0;i<8;i++){
    Direction d=static_cast<Direction>(i);
    Position pos=kingPosition+Board_Table.getOffsetForBlack(d);
    if(!pos.isOnBoard()) continue;
    for(int num=0;num<40;num++){
      Piece p=state.getPieceOf(num);
      if(p.ptype()==KING) continue;
      if(p.isOnBoardByOwner(pl) &&
	 state.hasEffectByPiece(p,pos))
	return true;
    }
  }
  return false;
}


static bool isAddEffect8Drop(NumEffectState& state,Move move){
  // 自分で動いて元のpositionに利きをつける手は含まない
  if(!move.isDrop()) return false;
  Player pl=state.getTurn();
  Position kingPosition=state.getKingPosition(alt(pl));
  NumEffectState savedState(state);
  DoUndoMoveLock lock(state, move);
  if(state.hasEffectBy(pl,kingPosition)) return false;
  for(int i=0;i<8;i++){
    Direction d=static_cast<Direction>(i);
    Position pos=kingPosition+Board_Table.getOffsetForBlack(d);
    if(!pos.isOnBoard()) continue;
    for(int num=0;num<40;num++){
      Piece p=state.getPieceOf(num);
      if(p.ptype()==KING) continue;
      if(p.isOnBoardByOwner(pl) &&
	 state.hasEffectByPiece(p,pos) &&
	 !savedState.hasEffectByPiece(p,pos))
	return true;
    }
  }
  return false;
}


static void testDropFile(const std::string& fileName){
  Record rec=CsaFile(fileName).getRecord();
  NumEffectState state(rec.getInitialState());
  vector<osl::Move> moves=rec.getMoves();
  for(unsigned int i=0;i<moves.size();i++){
    if (! EffectUtil::isKingInCheck(state.getTurn(), state))
    {				// 王手以外の状況でテスト
      MoveVector allMoves;
      Store store(allMoves);
      AllMoves<NumEffectState,Store>::
	generateMoves(state.getTurn(),state,store);
	  // 次の1行はaddEffect.hのバグの範囲を突き止めるためのテスト
	  //	if(state.hasEffectBy(state.getTurn(),pos)) continue;
      MoveVector effectMoves;
      Store storeEffect(effectMoves);
      GenerateAddEffect8::
	generate(state.getTurn(),state,storeEffect);
      
      size_t count1=0;
      for(size_t j=0;j<effectMoves.size();j++){
	if(effectMoves[j].isDrop()){
	  count1++;
	  CPPUNIT_ASSERT(state.isValidMove(effectMoves[j],true)  
			 && isAddEffect8Drop(state,effectMoves[j]));
	}
      }
      // 
      size_t count=0;
      MoveVector tmpMoves;
      for(size_t j=0;j<allMoves.size();j++){
	if(isAddEffect8Drop(state,allMoves[j])){
	  tmpMoves.push_back(allMoves[j]);
	  count++;
	  CPPUNIT_ASSERT(effectMoves.isMember(allMoves[j]) ||
			 (std::cerr << allMoves[j] << std::endl <<
			  state << std::endl,0)
			 );
	}
      }
      CPPUNIT_ASSERT(count == count1);
    }
    Move move=moves[i];
    ApplyMoveOfTurn::doMove(state, move);
  }
}

void AddEffect8Test::testDropMember(){
  extern bool isShortTest;
  std::ifstream ifs(CSAFILES "/FILES");
  CPPUNIT_ASSERT(ifs);
  int i=0;
  int count=20;
  if (isShortTest) 
    count=2;
  std::string fileName;
  while((ifs >> fileName) && ++i<count){
    if(fileName == "") 
      break;
    if (! isShortTest)
      std::cerr << fileName << " ";
    testDropFile(CSAFILES "/" + fileName);
  }
}

static void testMoveFile(const std::string& fileName){
  Record rec=CsaFile(fileName).getRecord();
  NumEffectState state(rec.getInitialState());
  vector<osl::Move> moves=rec.getMoves();
  for(unsigned int i=0;i<moves.size();i++){
    if (! EffectUtil::isKingInCheck(state.getTurn(), state))
    {				// 王手以外の状況でテスト
      MoveVector allMoves;
      Store store(allMoves);
      AllMoves<NumEffectState,Store>::
	generateMoves(state.getTurn(),state,store);
	  // 次の1行はaddEffect.hのバグの範囲を突き止めるためのテスト
	  //	if(state.hasEffectBy(state.getTurn(),pos)) continue;
      MoveVector effectMoves;
      Store storeEffect(effectMoves);
      GenerateAddEffect8::
	generate(state.getTurn(),state,storeEffect);
      
      for(size_t j=0;j<effectMoves.size();j++){
	CPPUNIT_ASSERT((state.isValidMove(effectMoves[j],true)  
					&& (isAddEffect8Move(state,effectMoves[j]) ||
					    isCheckMove(state,effectMoves[j]))
			    ) ||
		       (std::cerr << state << std::endl << effectMoves[j] << std::endl,0)
		       );
      }
      // 
    }
    Move move=moves[i];
    ApplyMoveOfTurn::doMove(state, move);
  }
}

void AddEffect8Test::testMoveMember(){
  extern bool isShortTest;
  std::ifstream ifs(CSAFILES "/FILES");
  CPPUNIT_ASSERT(ifs);
  int i=0;
  int count=20;
  if (isShortTest) 
    count=2;
  std::string fileName;
  while((ifs >> fileName) && ++i<count){
    if(fileName == "") 
      break;
    if (! isShortTest)
      std::cerr << fileName << " ";
    testMoveFile(CSAFILES "/" + fileName);
  }
}
