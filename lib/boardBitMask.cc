#include "osl/boardBitMask.h"
#include <iostream>

namespace osl{

  std::ostream& operator<<(std::ostream& os,BoardBitMask const& boardBitMask){
    os << "[";
    for(int i=15;i>=0;i--){
      unsigned char uc=boardBitMask.bMask[i];
      for(int j=7;j>=0;j--){
	if((uc&(1<<j))!=0) os << "1";
	else os<<"0";
      }
      os<<" ";
    }
    return os << "]";
  }
  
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
