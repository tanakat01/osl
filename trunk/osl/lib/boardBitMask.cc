#include "osl/boardBitMask.h"

namespace osl{

  BoardBitMaskTable boardBitMaskTable;

  void BoardBitMaskTable::initMaskOfPosition(){
    for(int i=0;i<POSITION_SIZE;i++){
      maskOfPosition[i].clear();
    }
    for(int y=1;y<=9;y++)
      for(int x=1;x<=9;x++){
	Position pos=newPosition(x,y);
	maskOfPosition[pos].setBit(BoardBitMask::positionToOffset(pos));
      }
  }

  void BoardBitMaskTable::initBetweenMask(){
    for(int j=0;j<POSITION_SIZE;j++){
      for(int i=0;i<POSITION_SIZE;i++){
	rookBetweenMask[i][j].setAll();
      }
    }
    for(int y1=1;y1<=9;y1++)
      for(int x1=1;x1<=9;x1++){
	Position pos1=newPosition(x1,y1);
	for(int y2=1;y2<=9;y2++)
	  for(int x2=1;x2<=9;x2++){
	    Position pos2=newPosition(x2,y2);
	    /**
	     * 利きがあったら対応するビットを立てる
	     */
	  }
      }
  }

  BoardBitMaskTable::BoardBitMaskTable(){
    initMaskOfPosition();
    initBetweenMask();
  }
}
