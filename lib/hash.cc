#include "shogi.h"
#include <stdlib.h>

/* デバッグのため再現性のある乱数を使う */
/* 定義しないと time(NULL)による乱数 */
/* 手番をハッシュ値に入れないと駄目なはず */
#define RANDOM_SEED 0x12345678

int initHashCalled=0;
void initHashSeed(){
  int i,pos;
  int ptypeo;
  srandom(RANDOM_SEED);
  for(pos=0;pos<BOARD_SIZE;pos++)
    for(ptypeo=PTYPEO_MIN;ptypeo<=PTYPEO_MAX;ptypeo++){
      HASH_SEED(pos,ptypeo).key=(unsigned int)random()+((unsigned int)random()<<4);
      for(i=0;i<2;i++){
	  /* randomは 0-(2^31-1)の範囲の正の乱数を生成するので */
	HASH_SEED(pos,ptypeo).hv[i]=(unsigned int)random()+((unsigned int)random()<<4);
      }
    }
      initHashCalled=1;
}

/* piecesからhash値を計算する */
HashVal getHashVal(State *b){
  int turn=b->turn;
  HashVal ret;
  int i,k;
  Piece piece;
  PtypeO ptypeo;
  int position;

  ASSERT(initHashCalled!=0);
  ret.key=ret.hv[0]=ret.hv[1]=0;
  for(i=0;i<40;i++){
    piece=b->pieces[i];
    ptypeo=PIECE_GET_PTYPEO(piece);
    position=PIECE_GET_POSITION(piece);
    ASSERT((PTYPEO_MIN<= ptypeo)&&(ptypeo <= PTYPEO_MAX));
    ASSERT((0<= position)&&(position<BOARD_SIZE));
    ret.key+=HASH_SEED(position,ptypeo).key;
    for(k=0;k<2;k++){
      ret.hv[k]+=HASH_SEED(position,ptypeo).hv[k];
    }
  }
  ret.hv[0]+=turn;
  return ret;
}

int checkHash(State *b){
  HashVal hval=getHashVal(b);
  if(hval.key==b->hval.key && HASH_VAL_EQUAL(hval,b->hval)) return 1;
  else return 0;
}
