#include "doEscapeMovesTest.h"
#include "osl/doEscapeMoves.h"
#include "osl/csa.h"
#include "osl/perfmon.h"
#include "osl/numSimpleEffect.h"
#include <algorithm>
#include <fstream>
using namespace osl;

void doEscapeMovesTest::setUp(){
  state=CsaString(
"P1+NY *  *  *  *  * -OU * -KY\n"
"P2 * +TO *  *  * -GI-KI *  *\n"
"P3 * -RY *  * +UM * -KI-FU-FU\n"
"P4 *  * +FU-FU *  *  *  *  *\n"
"P5+KE * -KE * +FU *  * +FU *\n"
"P6 *  *  * +FU+GI-FU *  * +FU\n"
"P7+KE *  * -UM *  *  *  *  *  *\n"
"P8 *  *  *  *  *  *  *  *  * \n"
"P9 * +OU * -GI *  *  *  * -NG\n"
"P+00HI00KI00KE00KY00FU00FU00FU00FU00FU00FU\n"
"P-00KI00KY00FU00FU\n"
"P-00AL\n"
"+\n"
).getInitialState();
}

template<class State>
class MyAction {
  static const size_t MoveMax=600;
  Move moves[MoveMax];
  int index;
public:
  MyAction() { init(); }
  // setter, getter
  size_t size() const { return index; }
  void init() { index=0; }
  Move& operator[](size_t i){
    return moves[i];
  }
  Move* begin() { return &moves[0]; }
  Move* end() { return &moves[index]; }
  //
  bool isMember(Move move){
      return std::find(begin(),end(),move)!=end();
  }
  void addMove(Move move){
    if(!isMember(move))
      moves[index++]=move;
    assert(size()<MoveMax);
  }
  // 
  void doSimpleMove(State& state,Position from,Position to,Ptype ptype, bool isPromote,Player p){
    addMove(newMove(from,to,ptype,PTYPE_EMPTY,isPromote,p));
  }
  void doUnknownMove(State& state,Position from,Position to,Piece p1,Ptype ptype,bool isPromote,Player p){
    addMove(newMove(from,to,ptype,getPtype(p1),isPromote,p));
  }
  void doPutMove(State& state,Position to,Ptype ptype,Player p){
    addMove(newPut(to,ptype,p));
  }
};

template<class State>
std::ostream& operator<<(std::ostream& os,MyAction<State> action){
  os << "Action:" << std::endl;
  for(size_t i=0;i<action.size();i++)
    os << i << ":" << action[i] << std::endl;
  return os << std::endl;
}


typedef EffectState<BitSimpleState,NumSimpleEffectTable<BitSimpleState> > NumEffectState;

void doEscapeMovesTest::testValid(){
  NumEffectState eState(state);
  MyAction<NumEffectState> moves;
  DoEscapeMoves<NumEffectState,MyAction>::
    doMoves(eState,BLACK,eState.getPieceAt(newPosition(8,9)),newPosition(8,3),moves);
  for(size_t i=0;i<moves.size();i++)
    CPPUNIT_ASSERT(eState.isAlmostValidMove(moves[i]) ||
		   (std::cout << eState << moves[i] << std::endl,0));
  // 本当に escape になっているかはチェックしない
}

void doEscapeMovesTest::testCapture(){
  NumEffectState eState(state);
  MyAction<NumEffectState> moves;
  DoEscapeMoves<NumEffectState,MyAction>::
    doMoves(eState,BLACK,eState.getPieceAt(newPosition(8,9)),newPosition(8,3),moves);
  CPPUNIT_ASSERT(moves.isMember(newMove(newPosition(9,5),newPosition(8,3),KNIGHT,PROOK,true,BLACK)));
  CPPUNIT_ASSERT(moves.isMember(newMove(newPosition(9,5),newPosition(8,3),KNIGHT,PROOK,false,BLACK)));
  CPPUNIT_ASSERT(moves.isMember(newMove(newPosition(8,2),newPosition(8,3),PPAWN,PROOK,false,BLACK)));
}

/**
 * 当たりをつけられている駒を逃げる手を生成する
 */
void doEscapeMovesTest::testEscape(){
  NumEffectState eState(state);
  MyAction<NumEffectState> moves;
  DoEscapeMoves<NumEffectState,MyAction>::
    doMoves(eState,BLACK,eState.getPieceAt(newPosition(8,9)),newPosition(8,3),moves);
  // valid escape
  CPPUNIT_ASSERT(moves.isMember(newMove(newPosition(8,9),newPosition(9,8),KING,PTYPE_EMPTY,false,BLACK)));
  CPPUNIT_ASSERT(moves.isMember(newMove(newPosition(8,9),newPosition(7,9),KING,PTYPE_EMPTY,false,BLACK)));
  // 
  CPPUNIT_ASSERT(!moves.isMember(newMove(newPosition(8,9),newPosition(9,9),KING,PTYPE_EMPTY,false,BLACK)));
  CPPUNIT_ASSERT(!moves.isMember(newMove(newPosition(8,9),newPosition(8,8),KING,PTYPE_EMPTY,false,BLACK)));
  CPPUNIT_ASSERT(!moves.isMember(newMove(newPosition(8,9),newPosition(7,8),KING,PTYPE_EMPTY,false,BLACK)));
}

// 
void doEscapeMovesTest::testMid(){
  NumEffectState eState(state);
  MyAction<NumEffectState> moves;
  DoEscapeMoves<NumEffectState,MyAction>::
    doMoves(eState,BLACK,eState.getPieceAt(newPosition(8,9)),newPosition(8,3),moves);
  CPPUNIT_ASSERT(moves.isMember(newMove(newPosition(9,7),newPosition(8,5),KNIGHT,PTYPE_EMPTY,false,BLACK)));
  CPPUNIT_ASSERT(moves.isMember(newPut(newPosition(8,4),PAWN,BLACK)));
  CPPUNIT_ASSERT(moves.isMember(newPut(newPosition(8,5),PAWN,BLACK)));
  CPPUNIT_ASSERT(moves.isMember(newPut(newPosition(8,6),PAWN,BLACK)));
  CPPUNIT_ASSERT(moves.isMember(newPut(newPosition(8,7),PAWN,BLACK)));
  CPPUNIT_ASSERT(moves.isMember(newPut(newPosition(8,8),PAWN,BLACK)));
  CPPUNIT_ASSERT(moves.isMember(newPut(newPosition(8,4),LANCE,BLACK)));
  CPPUNIT_ASSERT(moves.isMember(newPut(newPosition(8,5),LANCE,BLACK)));
  CPPUNIT_ASSERT(moves.isMember(newPut(newPosition(8,6),LANCE,BLACK)));
  CPPUNIT_ASSERT(moves.isMember(newPut(newPosition(8,7),LANCE,BLACK)));
  CPPUNIT_ASSERT(moves.isMember(newPut(newPosition(8,8),LANCE,BLACK)));
  CPPUNIT_ASSERT(moves.isMember(newPut(newPosition(8,4),KNIGHT,BLACK)));
  CPPUNIT_ASSERT(moves.isMember(newPut(newPosition(8,5),KNIGHT,BLACK)));
  CPPUNIT_ASSERT(moves.isMember(newPut(newPosition(8,6),KNIGHT,BLACK)));
  CPPUNIT_ASSERT(moves.isMember(newPut(newPosition(8,7),KNIGHT,BLACK)));
  CPPUNIT_ASSERT(moves.isMember(newPut(newPosition(8,8),KNIGHT,BLACK)));
  CPPUNIT_ASSERT(moves.isMember(newPut(newPosition(8,4),GOLD,BLACK)));
  CPPUNIT_ASSERT(moves.isMember(newPut(newPosition(8,5),GOLD,BLACK)));
  CPPUNIT_ASSERT(moves.isMember(newPut(newPosition(8,6),GOLD,BLACK)));
  CPPUNIT_ASSERT(moves.isMember(newPut(newPosition(8,7),GOLD,BLACK)));
  CPPUNIT_ASSERT(moves.isMember(newPut(newPosition(8,8),GOLD,BLACK)));
}
#if 0
template<typename State> 
static bool isAddEffectMove(State& state,Position pos,Move move){
  state.doMove(move);
  bool flag=state.hasEffectByBoard(alt(state.getTurn()),pos);
  state.undoMove(move);
  return flag;
}
#endif
static void testMoveFile(const std::string& fileName){
  Record rec=CsaFile(fileName).getRecord();
  BitSimpleState state=rec.getInitialState();
  NumEffectState eState(state);
  std::vector<osl::Move> moves=rec.getMoves();
#if 0
  for(unsigned int i=0;i<moves.size();i++){
    MyAction<NumEffectState> allMoves;
    DoAllMoves<NumEffectState,MyAction>::doMoves(eState,eState.getTurn(),allMoves);
    for(int y=1;y<=9;y++)
      for(int x=9;x>0;x--){
	Position pos=newPosition(x,y);
	MyAction<NumEffectState> effectMoves;
	DoAddEffectMoves<NumEffectState,MyAction>::
	  doMoves(eState,eState.getTurn(),pos,effectMoves);
	for(size_t j=0;j<effectMoves.size();j++){
	  CPPUNIT_ASSERT( (eState.isAlmostValidMove(effectMoves[j],true)  &&
			   isAddEffectMove(eState,pos,effectMoves[j]))||
			  (std::cout << eState << effectMoves[j] << std::endl,0)
			  );
	}
	if(eState.hasEffectByBoard(eState.getTurn(),pos)) continue;
	// 
	size_t count=0;
	for(size_t j=0;j<allMoves.size();j++){
	  if(isAddEffectMove(eState,pos,allMoves[j])){
	    count++;
	    CPPUNIT_ASSERT(effectMoves.isMember(allMoves[j])||
			   (std::cout << eState << pos << std::endl << allMoves[j] << std::endl,0));
	  }
	}
	CPPUNIT_ASSERT(count == effectMoves.size() ||
		       (std::cout << eState << count << std::endl << effectMoves << effectMoves.size() << std::endl,0)
		       );
      }
    Move move=moves[i];
    eState.doMove(move);
  }
#endif
}

void doEscapeMovesTest::testMoveMember(){
  std::ifstream ifs("./kifdat/FILES");
  int i=0;
  while(!ifs.eof() && ++i<100){
    std::string fileName;
    ifs >> fileName;
    if(fileName == "") break;
    testMoveFile("./kifdat/" + fileName);
  }
}

