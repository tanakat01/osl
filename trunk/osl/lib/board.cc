/* ボード関連 */
#include "shogi.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

void initState(State *b,const char *initString)
{
  int p,num,x,y;
  int c,index;
  int owner;
  Ptype ptype;
  PtypeO ptypeo;
  Piece piece;

  char *cptr;

  ASSERT(b->turn==0 || b->turn==1);
  for(num=0;num<40;num++)
    b->pieces[num]=PIECE_EMPTY;
  for(p=0;p<EBOARD_SIZE;p++)
    b->board[p]=PIECE_EDGE;
  b->ownerMask.effect[0]=b->ownerMask.effect[1]=0;
  b->promoteMask.effect[0]=b->promoteMask.effect[1]=0;
  b->mochigomaMask.effect[0]=b->mochigomaMask.effect[1]=0;
#ifdef OWN_INDEX
  memcpy(b->ptypeoOwnIndices,initPtypeoOwnIndices,sizeof(b->ptypeoOwnIndices));
#endif
  memset(b->pawnMask,0,sizeof(b->pawnMask));
  for(index=0,y=1;y<=9;y++)
    for(x=1;x<=9;x++){
      p=NEW_POSITION(x,y);
      c=initString[index++];
      if((cptr=strchr(pieceChars,c))==NULL){
	b->board[p]=PIECE_EMPTY;
      }
      else{
	ptypeo=static_cast<PtypeO>((cptr-pieceChars)-PTYPEO_OFFSET);
	ptype=PTYPEO_GET_PTYPE(ptypeo);
	owner=PTYPEO_GET_OWNER(ptypeo);
	if(ptype==KING){
	  if(owner==0) num=30;
	  else num=31;
	  ASSERT(b->pieces[num]==PIECE_EMPTY);
	}
	else{
	  for(num=0;num<40;num++){
	    if(initNumToPtypes[num]==PTYPE_UNPROMOTE(ptype) && b->pieces[num]==PIECE_EMPTY) break;
	  }
	  if(num==40){
	    fatal("initState: too many pieces");
	  }
	}
	piece=NEW_PIECE(ptypeo,num,p);
	b->board[p]=b->pieces[num]=piece;
	if(ptype==PAWN){
	  b->pawnMask[owner]|=POSITION_XMASK(p);
	}
	if(PTYPE_IS_PROMOTED(ptype)){
	  b->promoteMask.effect[(num>>5)]|=(1<<(num&31));
	}
	if(owner==1){
	  b->ownerMask.effect[(num>>5)]|=(1<<(num&31));
	}
      }
   }
  while((c=initString[index++])!='\0'){
    if((cptr=strchr(pieceChars,c))==NULL){
      fatal("fatal error in initState\n");
    }
    ptypeo=static_cast<PtypeO>((cptr-pieceChars)-PTYPEO_OFFSET);
    ptype=PTYPEO_GET_PTYPE(ptypeo);
    owner=PTYPEO_GET_OWNER(ptypeo);
    for(num=0;num<40;num++){
      if(initNumToPtypes[num]==PTYPE_UNPROMOTE(ptype) && b->pieces[num]==0) break;
    }
    if(num==40){
      fatal("initState: too many pieces");
    }
    b->mochigomaMask.effect[num>>5]|=(1<<(num&31));
    if(owner==1){
      b->ownerMask.effect[num>>5]|=(1<<(num&31));
    }
    piece=NEW_PIECE(ptypeo,num,0);
#ifdef OWN_INDEX
    b->board[PTYPEO_OWN_INDEX(b,ptypeo)++]=b->pieces[num]=piece;
#else
    b->pieces[num]=piece;
#endif
  }
  for(num=0;num<40;num++)
    if(b->pieces[num]==0) break;
  if(num!=40){
    fatal("initState: too little pieces");
  }
  b->hval=getHashVal(b);
  initEffect(b);
}

/* pawnが正しくアップデートされているかのチェック */

void pawnCheck(State *b){
  int x,y,owner;
  int pawnCount[2][10];
  int pos;
  Ptype ptype;
  Piece piece;

  memset(pawnCount,0,sizeof(pawnCount));
  for(x=1;x<=9;x++){
    for(y=1;y<=9;y++){
      pos=NEW_POSITION(x,y);
      piece=b->board[pos];
      ptype=PIECE_GET_PTYPE(piece);
      owner=PIECE_GET_OWNER(piece);
      if(ptype==PAWN){
	pawnCount[owner][x]++;
      }
    } 
    for(owner=0;owner<=1;owner++)
      switch(pawnCount[owner][x]){
      case 0:
	if((b->pawnMask[owner]&(1<<x))!=0)
	  fatal("inconsistent");
	break;
      case 1:
	if((b->pawnMask[owner]&(1<<x))==0)
	  fatal("inconsistent");
	break;
      default:
	fatal("2 fu"); 
      }
  }
}

void stateCheck(State *b){
  int num,num1;
  Piece piece,piece1;
  int pos;
  PtypeO ptypeo;
  Ptype ptype;
  int owner;
#ifdef OWN_INDEX
  int i,oi;
#endif


  for(pos=0;pos<EBOARD_SIZE;pos++){
    piece=b->board[pos];
    if(pos>0){
      ptypeo=PIECE_GET_PTYPEO(piece);
      if(b->longTransparency[pos]!=PTYPEO_LONG_TRANSPARENCY(ptypeo)){
	fatal("longTransparency inconsistent");
      }
    }
  }
  for(num=0;num<40;num++){
    piece=b->pieces[num];
    pos=PIECE_GET_POSITION(piece);
    ptypeo=PIECE_GET_PTYPEO(piece);
    ptype=PTYPEO_GET_PTYPE(ptypeo);
    num1=PIECE_GET_NUM(piece);
    if(num!=num1)
      fatal("num inconsistent");
    if(ptype!=initNumToPtypes[num] && ptype!=PTYPE_PROMOTE(initNumToPtypes[num]))
      fatal("num inconsistent");
    /* promoteMaskのチェック */
    if(PTYPE_IS_PROMOTED(ptype)){
      if((b->promoteMask.effect[num>>5] &(1<<(num&31)))==0) fatal("mochigoma");
    }
    else{
      if((b->promoteMask.effect[num>>5] &(1<<(num&31)))!=0) fatal("mochigoma");
    }
    owner=PTYPEO_GET_OWNER(ptypeo);
    if(((b->ownerMask.effect[num>>5]>>(num&31)) & 1) != owner) fatal("effect");
    if(pos!=0){
      piece1=b->board[pos];
      if(piece1!=piece)
	fatal("inconsistent");
      if((b->mochigomaMask.effect[num>>5] &(1<<(num&31)))!=0) fatal("mochigoma");
    }
    else{
#ifdef OWN_INDEX
      oi=PTYPEO_OWN_INDEX(b,ptypeo);
      i=INIT_PTYPEO_OWN_INDEX(ptypeo);
      ASSERT(i<=oi && oi<EBOARD_SIZE);
      for(;i<oi;i++){
	if(b->board[i]==piece) break;
      }
      ASSERT(i!=oi);
#endif
      if((b->mochigomaMask.effect[num>>5] &(1<<(num&31)))==0) fatal("mochigoma");
    }
  }
#ifdef OWN_INDEX 
  for(ptypeo=PTYPEO_MIN;ptypeo<=PTYPEO_MAX;ptypeo++){
    oi=PTYPEO_OWN_INDEX(b,ptypeo);
    i=INIT_PTYPEO_OWN_INDEX(ptypeo);
    ASSERT(i<=oi && oi<EBOARD_SIZE);
    for(;i<oi;i++){
      piece=b->board[i];
      if(b->pieces[PIECE_GET_NUM(piece)]!=piece) 
	fatal("inconsistent");
    }
  }
#endif
  effectCheck(b);
  pawnCheck(b);
}

#if 1
void showState(State *b)
{
  int i,j,position,c;
  Piece p;
  PtypeO ptypeo;
  int num;
  Piece p1;

  printf("+---------+\n");
  for(j=1;j<=9;j++){
    putchar('|');
    for(i=1;i<=9;i++){
      position=NEW_POSITION(i,j);
      p=b->board[position];
      if(PIECE_IS_EMPTY(p))
	putchar(' ');
      else{
	ptypeo=PIECE_GET_PTYPEO(p);
	c=PIECE_CHARS(ptypeo);
	putchar(c);
	if(!PIECE_IS_EMPTY(p)){
	  num=PIECE_GET_NUM(p);
	  p1=b->pieces[num];
	  if(p!=p1) {
	    abort();
	  }
	  if(PIECE_GET_POSITION(p1)!=position){
	    abort();
	  }
        }
      }
    }
    printf("|\n");
  }
  printf("+---------+\n");
  for(num=0;num<40;num++){
    int pos;
    p=b->pieces[num];
    if((pos=PIECE_GET_POSITION(p))==0){
      printf("%c",PIECE_CHARS(PIECE_GET_PTYPEO(p)));
    }
#if 0
    else if(pos>99){
      printf("%c",PIECE_GET_PTYPEO(p));
      printf("(pos=%d)\n",pos);
    }
#endif
    else if(b->board[pos]!=p){
      printf("piece[%d]=",num); showPiece(p);
      printf("board[%d]=",pos); showPiece(b->board[pos]);
    }
  }
  printf("\n");
}
#endif

void showPiece(Piece piece){
  Ptype ptype=PIECE_GET_PTYPE(piece);
  int owner=PIECE_GET_OWNER(piece);
  int pos=PIECE_GET_POSITION(piece);
  int num=PIECE_GET_NUM(piece);
  printf("%d:%s(%d:%d) ",pos2nn(pos),jnames[ptype],owner,num);
}

#if 0
void showState(Piece *board){
  int i;
  for(i=0;i<=99;i++){
    printf("%02d ",i);
    showPiece(board[i]);
    printf("\n");
  }
}
#endif
