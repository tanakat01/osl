#include "shogi.h"
#include <stdio.h>

void mybreak(){
  printf("mybreak\n");
}

int doMoveCount;
int undoMoveCount;
#ifdef OLDMOVE
void doMove(State *b,Move move){
  int from, to, ptypeo, owner, capturePtype, capturePtypeO,ptype;
  int promotep,piece,num,newPiece,newPiece1,newCapturePtypeO;
  int piece0,num0,oldPtypeO;
#ifdef OWN_INDEX
  int oi;
#endif

  CHECK( stateCheck(b) ); 
  ASSERT(checkHash(b)!=0);
  from=MOVE_GET_FROM(move);
  to=MOVE_GET_TO(move);
  ptypeo=MOVE_GET_PTYPEO(move);
  ptype=PTYPEO_GET_PTYPE(ptypeo);
  owner=PTYPEO_GET_OWNER(ptypeo);
  promotep=MOVE_GET_PROMOTEP(move);
  capturePtype=MOVE_GET_CAPTURE_PTYPE(move);
  capturePtypeO=NEW_PTYPEO(capturePtype,1-owner);
  ASSERT(VALID_PTYPEO(capturePtypeO));
  /* KINGを取る moveはないはず */
  ASSERT(PTYPEO_GET_PTYPE(capturePtypeO)!=KING);
  /* 盤台から打つ時 */
  if(from==0){
#ifdef OWN_INDEX
    ASSERT(PTYPEO_OWN_SIZE(b,ptypeo)>0);
    oi=PTYPEO_OWN_INDEX(b,ptypeo)-1;
    PTYPEO_OWN_INDEX(b,ptypeo)=oi;
    piece=b->board[oi];
    num=PIECE_GET_NUM(piece);
    newPiece=PIECE_ADD_POSITION(piece,to);
#else
    { /* このコードは後でなくすので良い */
      int index=ptypeNumIndex[ptype];
      ASSERT(index==0 || index==1);
      int mask= b->mochigomaMask.effect[index] & (b->ownerMask.effect[index] ^ (owner-1)) & ptypeIndexMask[ptype];
      ASSERT(mask!=0);
      num=bsf(mask)+index*32;
      ASSERT(PIECE_GET_POSITION(b->pieces[num])==0);
      newPiece=NEW_PIECE(ptypeo,num,to);
    }
#endif
    b->pieces[num]=b->board[to]=newPiece;
    b->longTransparency[to]=PTYPEO_LONG_TRANSPARENCY(ptypeo);
    /* 持ち駒のマスクの変更 */
    b->mochigomaMask.effect[num>>5]&= ~(1<<(num&31));
    HASH_ADD(b->hval,HASH_SEED(to,ptypeo));
    HASH_SUB(b->hval,HASH_SEED(0,ptypeo));
    /* 歩を打つと pawnMaskが変わる */
    if(PTYPEO_GET_PTYPE(ptypeo)==PAWN){
      ASSERT((b->pawnMask[owner]&POSITION_XMASK(to))==0);
      b->pawnMask[owner]|=POSITION_XMASK(to);
    }
    changeEffect(b,ptypeo,num,to);
    /* LONG_EFFECTを計算し直す */
    recalcLongEffect(b,to,ptypeo);
  }
  else {
    /* oldptypeo にたいして行うべし */
    /* 移動 */
    piece=b->board[from];
    ASSERT(piece!=0);
    num=PIECE_GET_NUM(piece);
    ASSERT(VALID_NUM(num));
    oldPtypeO=PIECE_GET_PTYPEO(piece);
    if(capturePtypeO!=0){
      newCapturePtypeO=PTYPEO_CAPTURED(capturePtypeO);
#ifdef OWN_INDEX
      oi=PTYPEO_OWN_INDEX(b,newCapturePtypeO);
#endif
      piece0=b->board[to];
      ASSERT(capturePtypeO==PIECE_GET_PTYPEO(piece0));
      num0=PIECE_GET_NUM(piece0);
      b->ownerMask.effect[num0>>5] ^= (1<<(num0&31));
      /* 持ち駒のマスクの変更 */
      b->mochigomaMask.effect[num0>>5]|= (1<<(num0&31));
      /* promote Maskの変更 */
      b->promoteMask.effect[num0>>5]&= ~(1<<(num0&31));
      changeEffect(b,oldPtypeO,num,from);
      changeEffect(b,capturePtypeO,num0,to);
      /* 相手のhidden effectを止める */
#ifdef OWN_INDEX
      b->pieces[num0]=b->board[oi]=PIECE_CAPTURED(piece0,-to);
#else
      b->pieces[num0]=PIECE_CAPTURED(piece0,-to);
#endif
      HASH_ADD(b->hval,HASH_SEED(0,newCapturePtypeO));
      HASH_SUB(b->hval,HASH_SEED(to,capturePtypeO));
#ifdef OWN_INDEX
      PTYPEO_OWN_INDEX(b,newCapturePtypeO)=oi+1;
#endif
      if(PTYPEO_GET_PTYPE(capturePtypeO)==PAWN){
	b->pawnMask[1-owner]&= ~POSITION_XMASK(to);
      }
    }
    else{
      changeEffect(b,oldPtypeO,num,from);
      /* LONG_EFFECTを伸ばす */
    }
    newPiece1=PIECE_ADD_POSITION(piece,to-from);
    newPiece=PIECE_CHECK_PROMOTE(newPiece1,promotep);
    /* promote Maskの変更 */
    b->promoteMask.effect[num>>5]|= (promotep<<(num&31));
    b->pieces[num]=b->board[to]=newPiece;
    b->longTransparency[to]=PTYPEO_LONG_TRANSPARENCY(ptypeo);
    b->board[from]=PIECE_EMPTY;
    b->longTransparency[from]= -1;
    HASH_ADD(b->hval,HASH_SEED(to,ptypeo));
    HASH_SUB(b->hval,HASH_SEED(from,oldPtypeO));
    if(ptype==PPAWN && promotep!=0){
      b->pawnMask[owner]&= ~POSITION_XMASK(to);
    }
    /* LONG_EFFECTを止める */
    recalcLongEffect(b,from,0);
    changeEffect(b,ptypeo,num,to);
    recalcLongEffect(b,to,ptypeo);
  }
  HASH_CHANGE_TURN(b->hval,b->turn);
  b->turn= 1-b->turn;
  CHECK( stateCheck(b) ); 
  ASSERT(checkHash(b)!=0);
#if 0
  CHECK( checkEffect() );
#endif
}
#else /* OLDMOVE */
void doMove(State *b,Move move){
  doMoveCount++;
  CHECK( stateCheck(b) ); 
  ASSERT(checkHash(b)!=0);
  int from=MOVE_GET_FROM(move);
  int to=MOVE_GET_TO(move);
  ASSERT(VALID_POSITION(from) && VALID_POSITION(to));
#if 0
  int num=MOVE_GET_FROMNUM(move);
  ASSERT(VALID_NUM(num));
  Piece piece=b->pieces[num];
#else
  int num;
  Piece piece;
#endif
  Piece newPiece,capturePiece;
  PtypeO ptypeo,oldPtypeO,capturePtypeO;
  Ptype ptype;
  int numIndex,numMask,owner,captureNum;
  int promotep;
  if(from==0){
    num=MOVE_GET_FROMNUM(move);
    piece=b->pieces[num];
    numIndex= num>>5;
    owner=b->turn;
    /* 置こうとした駒が盤上の駒の場合は慌てて修正 */
#if 1
    if(PIECE_GET_POSITION(piece)!=0 || PIECE_GET_OWNER(piece)!=owner)
#endif
      {
      int mask=b->mochigomaMask.effect[numIndex]&(b->ownerMask.effect[numIndex]^(owner-1))&numToIndexMask[num];
      ASSERT(mask!=0);
      num=bsf(mask)+numIndex*32;
      piece=b->pieces[num];
		
    }
    ASSERT(MOVE_GET_CAPTURENUM(move)==NUM_EMPTY && MOVE_GET_PROMOTEP(move)==0 && MOVE_GET_CAPTURE_PROMOTEP(move)==0);
    ASSERT(PIECE_GET_POSITION(piece)==0);
    /* 1から作っても良いが ptype を取って来る手間を考えれば同じ */
    newPiece=PIECE_ADD_POSITION(b->pieces[num],to);
    b->pieces[num]=b->board[to]=newPiece;
    ptypeo=PIECE_GET_PTYPEO(newPiece);
    b->longTransparency[to]=PTYPEO_LONG_TRANSPARENCY(ptypeo);
    /* 持ち駒のマスクの変更 */
    numMask=(1<<(num&31));
    ASSERT((b->mochigomaMask.effect[numIndex]&numMask)!=0);
    b->mochigomaMask.effect[numIndex] &= ~numMask;
    owner=PIECE_GET_OWNER(newPiece);
    /* ハッシュ値の変更 */
    HASH_ADD(b->hval,HASH_SEED(to,ptypeo));
    HASH_SUB(b->hval,HASH_SEED(0,ptypeo));
    /* 歩を打つと pawnMaskが変わる */
    if(num<18){
      ASSERT((b->pawnMask[owner]&POSITION_XMASK(to))==0);
      b->pawnMask[owner]|=POSITION_XMASK(to);
    }
    changeEffect(b,ptypeo,num,to);
    /* LONG_EFFECTを計算し直す */
    recalcLongEffect(b,to,ptypeo);
  }
  else {
    piece=b->board[from];
    num=PIECE_GET_NUM(piece);
    /* 移動 */
    ASSERT(piece!=0);
    owner=PIECE_GET_OWNER(piece);
    num=PIECE_GET_NUM(piece);
    ASSERT(VALID_NUM(num));
    oldPtypeO=PIECE_GET_PTYPEO(piece);
    captureNum=MOVE_GET_CAPTURENUM(move);
    if(captureNum!=NUM_EMPTY){
#if 0
      capturePiece=b->pieces[captureNum];
      ASSERT(PIECE_GET_POSITION(capturePiece)==to);
#else
      capturePiece=b->board[to];
      captureNum=PIECE_GET_NUM(capturePiece);
#endif
      capturePtypeO=PIECE_GET_PTYPEO(capturePiece);
      numIndex=captureNum>>5;
      numMask=(1<<(captureNum&31));
      /* 所有者のマスクの変更 */
      b->ownerMask.effect[numIndex] ^= numMask;
      /* 持ち駒のマスクの変更 */
      b->mochigomaMask.effect[numIndex]|= numMask;
      /* promote Maskの変更 */
      b->promoteMask.effect[numIndex]&= ~numMask;
      changeEffect(b,oldPtypeO,num,from);
      changeEffect(b,capturePtypeO,captureNum,to);
      /* 相手のhidden effectを止める */
      b->pieces[captureNum]=PIECE_CAPTURED(capturePiece,-to);
      HASH_ADD(b->hval,HASH_SEED(0,PTYPEO_CAPTURED(capturePtypeO)));
      HASH_SUB(b->hval,HASH_SEED(to,capturePtypeO));
      if(PTYPEO_GET_PTYPE(capturePtypeO)==PAWN){
	b->pawnMask[1-owner]&= ~POSITION_XMASK(to);
      }
    }
    else{
      changeEffect(b,oldPtypeO,num,from);
      /* LONG_EFFECTを伸ばす */
    }
    promotep=MOVE_GET_PROMOTEP(move);
    newPiece=PIECE_ADD_POSITION(piece,to-from);
    newPiece=PIECE_CHECK_PROMOTE(newPiece,promotep);
    ptypeo=PIECE_GET_PTYPEO(newPiece);
    ptype=PTYPEO_GET_PTYPE(ptypeo);
    /* promote Maskの変更 */
    b->promoteMask.effect[num>>5]|= (promotep<<(num&31));
    b->pieces[num]=b->board[to]=newPiece;
    b->longTransparency[to]=PTYPEO_LONG_TRANSPARENCY(ptypeo);
    b->board[from]=PIECE_EMPTY;
    b->longTransparency[from]= -1;
    HASH_ADD(b->hval,HASH_SEED(to,ptypeo));
    HASH_SUB(b->hval,HASH_SEED(from,oldPtypeO));
    if(ptype==PPAWN && promotep!=0){
      b->pawnMask[owner]&= ~POSITION_XMASK(to);
    }
    /* LONG_EFFECTを止める */
    recalcLongEffect(b,from,static_cast<PtypeO>(0));
    changeEffect(b,ptypeo,num,to);
    recalcLongEffect(b,to,ptypeo);
  }
  HASH_CHANGE_TURN(b->hval,b->turn);
  b->turn= 1-b->turn;
  CHECK( stateCheck(b) ); 
  ASSERT(checkHash(b)!=0);
#if 0
  CHECK( checkEffect() );
#endif
}
#endif /* OLDMOVE */

#ifdef OLDMOVE
void undoMove(State *b,Move move){
  PtypeO ptypeo,capturePtypeO,newCapturePtypeO;
  Ptype ptype,capturePtype;
  int from, to, owner, promotep;
  Piece piece,oldPiece,piece0,oldPtypeO;
  int num,num0;
#ifdef OWN_INDEX
  int oi;
  Piece piece1;
#endif

  CHECK( stateCheck(b) );
  ASSERT(checkHash(b)!=0);
#if 0
  CHECK( checkEffect() );
#endif
#if 0
  printf("undoMove(%d)\n",move);
#endif
  promotep=MOVE_GET_PROMOTEP(move);
  from=MOVE_GET_FROM(move);
  to=MOVE_GET_TO(move);
  ptypeo=MOVE_GET_PTYPEO(move);
  ptype=PTYPEO_GET_PTYPE(ptypeo);
  owner=PTYPEO_GET_OWNER(ptypeo);
  capturePtype=MOVE_GET_CAPTURE_PTYPE(move);
  capturePtypeO=NEW_PTYPEO(capturePtype,1-owner);
  ASSERT(VALID_PTYPEO(capturePtypeO));
  if(from==0){
#ifdef OWN_INDEX
    oi=PTYPEO_OWN_INDEX(b,ptypeo);
    PTYPEO_OWN_INDEX(b,ptypeo)=oi+1;
#endif
    /* 歩を打つと pawnMaskが変わる */
    if(ptype==PAWN){
      b->pawnMask[owner]&= ~POSITION_XMASK(to);
    }
    piece=b->board[to];
    num=PIECE_GET_NUM(piece);
    oldPiece=PIECE_ADD_POSITION(piece,-to);
#ifdef OWN_INDEX
    b->pieces[num]=b->board[oi]=oldPiece;
#else
    b->pieces[num]=oldPiece;
#endif
    /* 持ち駒のマスクの変更 */
    b->mochigomaMask.effect[num>>5]|= (1<<(num&31));
    b->board[to]=PIECE_EMPTY;
    b->longTransparency[to]= -1;
    HASH_SUB(b->hval,HASH_SEED(to,ptypeo));
    HASH_ADD(b->hval,HASH_SEED(0,ptypeo));
    changeEffect(b,ptypeo,num,to);
    /* LONG_EFFECTを計算し直す */
    recalcLongEffect(b,to,0);
  }
  else{
    piece=b->board[to];
    num=PIECE_GET_NUM(piece);
    oldPiece=PIECE_ADD_POSITION(piece,from-to);
    oldPiece=PIECE_CHECK_UNPROMOTE(oldPiece,promotep);
    oldPtypeO=PIECE_GET_PTYPEO(oldPiece);
    b->pieces[num]=b->board[from]=oldPiece;
    b->longTransparency[from]=PTYPEO_LONG_TRANSPARENCY(oldPtypeO);
    HASH_SUB(b->hval,HASH_SEED(to,ptypeo));
    HASH_ADD(b->hval,HASH_SEED(from,PIECE_GET_PTYPEO(oldPiece)));
    if(capturePtype!=0){
      newCapturePtypeO=NEW_PTYPEO(PTYPE_UNPROMOTE(capturePtype),owner);
#ifdef OWN_INDEX
      oi=PTYPEO_OWN_INDEX(b,newCapturePtypeO)-1;
      piece1=b->board[oi];
      piece0=PIECE_UNDO_CAPTURED(piece1,to,capturePtype);
      num0=PIECE_GET_NUM(piece0);
#else
      { /* このコードは後でなくすので良い */
	int index=ptypeNumIndex[capturePtype];
	int mask= b->mochigomaMask.effect[index] & (b->ownerMask.effect[index] ^ (owner-1)) & ptypeIndexMask[capturePtype];
	ASSERT(mask!=0);
	num0=bsf(mask)+index*32;
	ASSERT(PIECE_GET_POSITION(b->pieces[num0])==0);
	piece0=NEW_PIECE(capturePtypeO,num0,to);
      }
#endif
      changeEffect(b,ptypeo,num,to);
      changeEffect(b,capturePtypeO,num0,to);
      b->pieces[num0]=b->board[to]=piece0;
      b->longTransparency[to]=PTYPEO_LONG_TRANSPARENCY(capturePtypeO);
      b->ownerMask.effect[num0>>5] ^= (1<<(num0&31));
      /* promote Maskの変更 */
      if(PTYPE_IS_PROMOTED(capturePtype)){
	b->promoteMask.effect[num0>>5]|= (1<<(num0&31));
      }
      /* 持ち駒のマスクの変更 */
      b->mochigomaMask.effect[num0>>5]&= ~(1<<(num0&31));
#ifdef OWN_INDEX
      PTYPEO_OWN_INDEX(b,newCapturePtypeO)=oi;
#endif
      HASH_SUB(b->hval,HASH_SEED(0,newCapturePtypeO));
      HASH_ADD(b->hval,HASH_SEED(to,capturePtypeO));
      if(capturePtype==PAWN){
	b->pawnMask[1-owner]|= POSITION_XMASK(to);
      }
#if 0
      addEffect(to,capturePtypeO);
#endif
    }
    else{
      b->board[to]=PIECE_EMPTY;
      b->longTransparency[to]= -1;
      changeEffect(b,ptypeo,num,to);
    }
    /* promote Maskの変更 */
    b->promoteMask.effect[num>>5]&= ~(promotep<<(num&31));
    if(promotep!=0 && ptype==PPAWN){
      b->pawnMask[owner]|= POSITION_XMASK(to);
    }
    recalcLongEffect(b,to,capturePtypeO);
    changeEffect(b,oldPtypeO,num,from);
    recalcLongEffect(b,from,oldPtypeO);
  }
  HASH_CHANGE_TURN(b->hval,b->turn);
  b->turn= 1-b->turn;
  /* pawnMaskのupdateが未 */
  CHECK( stateCheck(b) );
  ASSERT(checkHash(b)!=0);
#if 0
  CHECK( checkEffect() );
#endif
}
#else /* OLDMOVE */
#ifdef USE_INDEX
 ERROR
#endif
void undoMove(State *b,Move move){
  undoMoveCount++;
  CHECK( stateCheck(b) );
  ASSERT(checkHash(b)!=0);
  int from=MOVE_GET_FROM(move);
  int to=MOVE_GET_TO(move);
  Piece piece=b->board[to];
  int num=PIECE_GET_NUM(piece);
  int owner=PIECE_GET_OWNER(piece);
  PtypeO ptypeo=PIECE_GET_PTYPEO(piece);
  PtypeO capturePtypeO, oldPtypeO,newCapturePtypeO;
  Ptype ptype,capturePtype;
  Piece oldPiece,capturePiece,oldCapturePiece;
  int promotep, captureNum;
  int capturePromoteP;
  int numIndex, numMask;
#if 0
  if((unsigned int)move==0xff269669){
    printf("break");
  }
#endif
  if(from==0){
    ptype=PTYPEO_GET_PTYPE(ptypeo);
    /* 歩を打つと pawnMaskが変わる */
    if(ptype==PAWN){
      b->pawnMask[owner]&= ~POSITION_XMASK(to);
    }
    oldPiece=PIECE_ADD_POSITION(piece,-to);
    b->pieces[num]=oldPiece;
    /* 持ち駒のマスクの変更 */
    b->mochigomaMask.effect[num>>5]|= (1<<(num&31));
    b->board[to]=PIECE_EMPTY;
    b->longTransparency[to]= -1;
    HASH_SUB(b->hval,HASH_SEED(to,ptypeo));
    HASH_ADD(b->hval,HASH_SEED(0,ptypeo));
    changeEffect(b,ptypeo,num,to);
    /* LONG_EFFECTを計算し直す */
    recalcLongEffect(b,to,static_cast<PtypeO>(0));
    capturePtypeO=static_cast<PtypeO>(0);
  }
  else{
    oldPiece=PIECE_ADD_POSITION(piece,from-to);
    promotep=MOVE_GET_PROMOTEP(move);
    captureNum=MOVE_GET_CAPTURENUM(move);
    oldPiece=PIECE_CHECK_UNPROMOTE(oldPiece,promotep);
    oldPtypeO=PIECE_GET_PTYPEO(oldPiece);
    b->pieces[num]=b->board[from]=oldPiece;
    b->longTransparency[from]= PTYPEO_LONG_TRANSPARENCY(oldPtypeO);
    HASH_SUB(b->hval,HASH_SEED(to,ptypeo));
    HASH_ADD(b->hval,HASH_SEED(from,oldPtypeO));
    if(captureNum!=NUM_EMPTY){
      capturePromoteP=MOVE_GET_CAPTURE_PROMOTEP(move);
      capturePiece=b->pieces[captureNum];
      numIndex=captureNum>>5;
#if 1
      if(PIECE_GET_POSITION(capturePiece)!=0 || PIECE_GET_OWNER(capturePiece)!=owner)
#endif
	{
	int mask=b->mochigomaMask.effect[numIndex]&(b->ownerMask.effect[numIndex]^(owner-1))&numToIndexMask[captureNum];
	ASSERT(mask!=0);
	captureNum=bsf(mask)+numIndex*32;
	capturePiece=b->pieces[captureNum];
      }
      newCapturePtypeO=PIECE_GET_PTYPEO(capturePiece);
      oldCapturePiece=PIECE_UNDO_CAP(capturePiece,to,capturePromoteP);
      capturePtypeO=PIECE_GET_PTYPEO(oldCapturePiece);
      changeEffect(b,ptypeo,num,to);
      changeEffect(b,capturePtypeO,captureNum,to);
      b->pieces[captureNum]=b->board[to]=oldCapturePiece;
      b->longTransparency[to]= PTYPEO_LONG_TRANSPARENCY(capturePtypeO);
      numMask=(1<<(captureNum&31));
      b->ownerMask.effect[numIndex] ^= numMask;
      /* promote Maskの変更 */
      if(PTYPEO_IS_PROMOTED(capturePtypeO)){
	b->promoteMask.effect[numIndex]|= numMask;
      }
      /* 持ち駒のマスクの変更 */
      b->mochigomaMask.effect[numIndex]&= ~numMask;
      HASH_SUB(b->hval,HASH_SEED(0,newCapturePtypeO));
      HASH_ADD(b->hval,HASH_SEED(to,capturePtypeO));
      capturePtype=PIECE_GET_PTYPE(oldCapturePiece);
      if(capturePtype==PAWN){
	b->pawnMask[1-owner]|= POSITION_XMASK(to);
      }
    }
    else{
      b->board[to]=PIECE_EMPTY;
      b->longTransparency[to]= -1;
      changeEffect(b,ptypeo,num,to);
      capturePtypeO=static_cast<PtypeO>(0);
    }
    /* promote Maskの変更 */
    b->promoteMask.effect[num>>5]&= ~(promotep<<(num&31));
    if(promotep!=0 && PTYPEO_GET_PTYPE(ptypeo)==PPAWN){
      b->pawnMask[owner]|= POSITION_XMASK(to);
    }
    recalcLongEffect(b,to,capturePtypeO);
    changeEffect(b,oldPtypeO,num,from);
    recalcLongEffect(b,from,oldPtypeO);
  }
  HASH_CHANGE_TURN(b->hval,b->turn);
  b->turn= 1-b->turn;
  /* pawnMaskのupdateが未 */
  CHECK( stateCheck(b) );
  ASSERT(checkHash(b)!=0);
#if 0
  CHECK( checkEffect() );
#endif
}
#endif /* OLDMOVE */

void initMove(){
#if 0
  initMoveTable();
#endif
}

#ifdef OLDMOVE
/* デバッグ用 */
void showMove(State *b,Move move){
  Ptype capturePtype=MOVE_GET_CAPTURE_PTYPE(move);
  int promotep=MOVE_GET_PROMOTEP(move);
  int to=MOVE_GET_TO(move);
  int from=MOVE_GET_FROM(move);
  int ptypeo=MOVE_GET_PTYPEO(move);
  printf("%c%02d%02d%s : ","+-"[PTYPEO_GET_OWNER(ptypeo)],pos2nn(from),pos2nn(to),csaPtypeToName[PTYPEO_GET_PTYPE(ptypeo)]);
  printf("ptypeo=%d, from=%d, to=%d,promotep=%d,capture=%d\n",
	 ptypeo, from, to, promotep, capturePtype);
}
#else
/* デバッグ用 */
void showMove(State *b, Move move){
  int from=MOVE_GET_FROM(move);
  int to=MOVE_GET_TO(move);
  int num=MOVE_GET_FROMNUM(move);
  int captureNum=MOVE_GET_CAPTURENUM(move);
  int promoteP=MOVE_GET_PROMOTEP(move);
  int capturePromoteP=MOVE_GET_CAPTURE_PROMOTEP(move);
  Piece piece=b->pieces[num];
  Ptype ptype=PIECE_GET_PTYPE(piece);
  printf("%c%02d%02d%s : ","+-"[PIECE_GET_OWNER(piece)],pos2nn(from),pos2nn(to),csaPtypeToName[NEW_PTYPE(ptype,promoteP)]);
  printf("from=%d, to=%d, num=%d, captureNum=%d, promotep=%d, capturePromoteP=%d\n",
	 from,to,num,captureNum,promoteP,capturePromoteP);
}
#endif

void jShowMove(State *b,Move move){
  int to=MOVE_GET_TO(move);
  int from=MOVE_GET_FROM(move);
#ifdef OLDMOVE
  PtypeO ptypeo=MOVE_GET_PTYPEO(move);
  Ptype ptype=PTYPEO_GET_PTYPE(ptypeo);
#else
  int num=MOVE_GET_FROMNUM(move);
  Piece piece=b->pieces[num];
  Ptype ptype=PIECE_GET_PTYPE(piece);
  /* 害はない */
  if(MOVE_GET_PROMOTEP(move)) ptype=PTYPE_UNPROMOTE(ptype);
#endif
  printf("%02d-%02d %s ",pos2nn(from),pos2nn(to),jnames[ptype]);
}

