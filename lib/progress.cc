#include "osl/simpleState.h"
#include "osl/piece.h"
#include "osl/progress.h"
#include <iostream>

/** y 座標に対応した進行度の係数、最初は0 (使用しない)*/
const osl::CArray<int,10> osl::PtypeProgressTable::yVals =
{
  0,4,4,4,3,2,1,0,0,0
};

osl::
Progress::Progress(SimpleState const& state)
{
  int ret=0;
  for(int num=0;num<PIECE_SIZE;num++)
  {
    if(state.getOffBoardMask(BLACK).isSet(num)){
      ret+=Ptype_Progress_Table.getVal(newPtypeO(BLACK,Piece_Table.getPtypeOf(num)),
				     Position::STAND());
    }
    else if(state.getOffBoardMask(WHITE).isSet(num)){
      ret+=Ptype_Progress_Table.getVal(newPtypeO(WHITE,Piece_Table.getPtypeOf(num)),
				     Position::STAND());
    }
    else{
      assert(state.isOnBoard(num));
      const Piece p=state.getPieceOf(num);
      ret+=Ptype_Progress_Table.getVal(p.ptypeO(),p.position());
    }
  }
  val=ret;
}

osl::PtypeProgressTable::PtypeProgressTable()
{
  ptype2Val[PAWN]=PtypeProgressTraits<PAWN>::val;
  ptype2Val[PPAWN]=PtypeProgressTraits<PPAWN>::val;
  ptype2Val[LANCE]=PtypeProgressTraits<LANCE>::val;
  ptype2Val[PLANCE]=PtypeProgressTraits<PLANCE>::val;
  ptype2Val[KNIGHT]=PtypeProgressTraits<KNIGHT>::val;
  ptype2Val[PKNIGHT]=PtypeProgressTraits<PKNIGHT>::val;
  ptype2Val[SILVER]=PtypeProgressTraits<SILVER>::val;
  ptype2Val[PSILVER]=PtypeProgressTraits<PSILVER>::val;
  ptype2Val[GOLD]=PtypeProgressTraits<GOLD>::val;
  ptype2Val[KING]=PtypeProgressTraits<KING>::val;
  ptype2Val[BISHOP]=PtypeProgressTraits<BISHOP>::val;
  ptype2Val[PBISHOP]=PtypeProgressTraits<PBISHOP>::val;
  ptype2Val[ROOK]=PtypeProgressTraits<ROOK>::val;
  ptype2Val[PROOK]=PtypeProgressTraits<PROOK>::val;
  for(int i=PTYPE_MIN;i<=PTYPE_MAX;i++){
    Ptype ptype=static_cast<Ptype>(i);
    pos2Val[newPtypeO(BLACK,ptype)-PTYPEO_MIN][Position::STAND().index()]=ptype2Val[i]*yVals[5];
    pos2Val[newPtypeO(WHITE,ptype)-PTYPEO_MIN][Position::STAND().index()]=ptype2Val[i]*yVals[5];
    for(int y=1;y<10;y++)
    {
      for(int x=9;x>0;x--)
      {
	pos2Val[newPtypeO(BLACK,ptype)-PTYPEO_MIN][newPosition(x,y).index()]
	  = ptype2Val[i]*yVals[y];
	pos2Val[newPtypeO(WHITE,ptype)-PTYPEO_MIN][newPosition(x,10-y).index()]
	  = ptype2Val[i]*yVals[y];
      }
    }
  }
}

osl::PtypeProgressTable::~PtypeProgressTable() {
}

std::ostream& osl::operator<<(std::ostream& os, Progress prog)
{
  return os << "progress " << prog.getVal();
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
