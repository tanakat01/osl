#ifndef _GENERATER_ADD_EFFECT_WITH_EFFECT_TCC
#define _GENERATER_ADD_EFFECT_WITH_EFFECT_TCC

#include "osl/move_generator/addEffectWithEffect.h"
#include "osl/move_generator/addEffect_.h"
#include "osl/move_generator/addEffect_.tcc"
#include "osl/move_generator/open.h"
#include "osl/move_generator/open.tcc"
#include "osl/move_generator/open.h"
#include "osl/checkmate/king8Info.h"

//#define GENERATE_PAWNDROP_CHECKMATE

namespace osl
{
  namespace move_generator
  {
    namespace detail
    {
      /**
       * あるマスに利きを持つ駒をそこに移動する手を生成する．
       * そのマスに今ある駒も引数に渡す．
       * ptypeMaskで指定されたptypeになる場合以外は手を生成しない．
       * @param state - 盤面
       * @param p - 利きを持つコマ
       * @param to - 目的のマス
       * @param toP - 目的のマスに現在ある駒(又は空白)
       * @param action - 手生成のaction(典型的にはstoreかfilterつきstore)
       * @param ptypeMask - 移動後の駒のptypeに対応するbitが1なら手を生成する
       */
      template<osl::Player P,class Action>
      void generateMovePiecePtypeMask(const NumEffectState& state,Piece p,Position to,Piece toP,Action& action,unsigned int ptypeMask)
      {
	assert(p.isOnBoardByOwner<P>());
	assert(toP==state.getPieceAt(to));
	Ptype ptype=p.ptype();
	Position from=p.position();
//	std::cerr << "generateMovePiecePtypeMask(p=" << p << ",position=" << to << ",toP=" << toP << ",ptypeMask=" << ptypeMask << std::endl;
	if(canPromote(ptype) &&
	   (to.canPromote<P>() || from.canPromote<P>())){
	  Ptype pptype=osl::promote(ptype);
	  if(((1<<pptype)&ptypeMask)!=0)
	    action.unknownMove(from,to,toP,pptype,true,P);
	}
	if(((1<<ptype)&ptypeMask)!=0)
	  action.unknownMove(p.position(),to,toP,ptype,false,P);
      }
      /**
       * あるマスに利きを持つすべての駒の中で，
       * ptypeMaskで指定されたptypeになる場合は移動する手を生成する
       * @param state - 盤面
       * @param to - 目的のマス
       * @param toP - 目的のマスに現在ある駒(又は空白)
       * @param action - 手生成のaction(典型的にはstoreかfilterつきstore)
       * @param ptypeMask - 移動後の駒のptypeに対応するbitが1なら手を生成する
       * 移動する手が少なくとも1手はある状況で呼ばれる
       */
      template<osl::Player P,class Action>
      void generateMoveToPtypeMask(const NumEffectState& state,Position to,Piece toP,Action& action,unsigned int ptypeMask,PieceMask const& pieceMask)
      {
#if OSL_WORDSIZE == 64
	mask_t mask=pieceMask.getMask(0);
	assert(mask.any());
	do
	{
	  const int num=mask.takeOneBit();
	  generateMovePiecePtypeMask<P,Action>(state,state.getPieceOf(num),to,toP,action,ptypeMask);
	} while (mask.any());
#elif OSL_WORDSIZE == 32
	assert(pieces.getMask(0).any() || pieces.getMask(1).any());
	mask_t mask0=pieceMask.getMask(0);
	while (mask0.any())
	{
	  const int num=mask0.takeOneBit();
	  generateMovePiecePtypeMask<P,Action>(state,state.getPieceOf(num),to,toP,action,ptypeMask);
	}
	mask_t mask1=pieces.getMask(1);
	while (mask1.any())
	{
	  const int num=mask1.takeOneBit()+32;
	  generateMovePiecePtypeMask<P,Action>(state,state.getPieceOf(num),to,toP,action,ptypeMask);
	}
#endif
      }
      template<osl::Player P,class Action>
      void generateMoveToPtypeMask(const NumEffectState& state,Position to,Piece toP,Action& action,unsigned int ptypeMask)
      {
	const PieceMask pieceMask=state.getOnBoardMask(P)&state.getEffect(to);
	generateMoveToPtypeMask<P,Action>(state,to,toP,action,ptypeMask,pieceMask);
      }
#ifndef GENERATE_PAWNDROP_CHECKMATE
      /**
       * 敵玉の前に歩を置いた場合に遮った利きで敵玉にlibertyが生まれるかどうか?
       */
      template<osl::Player P>
      bool blockingU(const NumEffectState& state,Position pos)
      {
	const osl::Player altP=PlayerTraits<P>::opponent;
	NumBitmapEffect effect=state.getEffect(pos);
	mask_t mask=(effect.getMask(1)& NumBitmapEffect::longEffectMask());
	mask&=state.getOnBoardMask(P).getMask(1)<<8; // ROOK, BISHOPの利きのみのはず
	while(mask.any()){
	  int num=mask.takeOneBit()+NumBitmapEffect::longToNumOffset;
	  Position from=state.getPieceOf(num).position();
	  if( (P==BLACK ? from.y()>=pos.y() : pos.y()>=from.y()) ){
	    Position shadowPos=pos+Board_Table.getShortOffset(Offset32(pos,from));
	    assert((P==BLACK ? shadowPos.y()<=pos.y() : pos.y()<=shadowPos.y()) );
	    Piece p=state.getPieceAt(shadowPos);
	    if(p.canMoveOn<altP>() && !state.hasMultipleEffectBy(P,shadowPos)){
	      return true;
	    }
	  }
	}
	return false;
      }
#endif
      /**
       * int DirType : 0  - U
       *               1  - LRD
       *               2  - UL,UR,DL,DR
       * dirOffset = DirectionPlayerTraits<Dir,P>::offset()
       */
      template<osl::Player P,int DirType,class Action>
      void generateDir(const NumEffectState& state,Position target,Action& action,bool& hasPawnCheckmate,Offset dirOffset,Direction Dir,Direction primDir,int ptypeMaskNotKing)
      {
	const Player altP=PlayerTraits<P>::opponent;
	Position pos=target-dirOffset;
	if(!pos.isOnBoard()) return;
	Piece p=state.getPieceAt(pos);
	if(p.isOnBoardByOwner<P>()){
	  if(state.pinOrOpen(altP).test(p.number())){
	    if(DirType==0){
	      if(p.ptype()==KNIGHT)
		Open<P>::template generateMoveNotDir<Action,KNIGHT,U>(state,p,action,target);
	      else
		Open<P>::template generateMoveNotDir<Action,BISHOP,U>(state,p,action,target);
	    }
	    else{
	      Open<P>::template generate<Action>(state,p,action,target,primDir);
	    }
	  }
	  return;
	}
	if((state.Iking8Info(altP)&(1ull<<(40+Dir)))!=0){
	  // - posに利きがある
	  generateMoveToPtypeMask<P,Action>(state,pos,p,action,
					    ptypeMaskNotKing);
	}
	if(p.isEmpty()){
	  Position pos1=state.kingMobilityOfPlayer(altP,Dir);
	  Piece p1=state.getPieceAt(pos1);
	  if(p1.isOnBoardByOwner<P>()){
	    if(state.pinOrOpen(altP).test(p1.number()))
	      Open<P>::template generate<Action>(state,p1,action,target,primDir);
	  }
	  else if(p1.isOnBoardByOwner<altP>()){
	    if(DirType==0){
	      mask_t lance_mask=state.selectLong<LANCE>(pos1,P);
	      if(lance_mask.any()){
		assert(!lance_mask.hasMultipleBit());
		int num=lance_mask.bsf()+PtypeFuns<LANCE>::indexNum*32;
		Piece p2=state.getPieceOf(num);
		action.unknownMove(p2.position(),pos1,p1,LANCE,false,P);
	      }
	    }
	    if(DirType <= 1){
	      mask_t rook_mask=state.effectBit<ROOK>(P,pos1);
	      while(rook_mask.any()){
		int num=rook_mask.takeOneBit()+PtypeFuns<ROOK>::indexNum*32;
		Piece p2=state.getPieceOf(num);
		if(p2.isPromoted())
		  action.unknownMove(p2.position(),pos1,p1,PROOK,false,P);
		else{
		  Position from=p2.position();
		  if(pos1.canPromote<P>() || from.canPromote<P>())
		    action.unknownMove(p2.position(),pos1,p1,PROOK,true,P);
		  action.unknownMove(p2.position(),pos1,p1,ROOK,false,P);
		}
	      }
	    }
	    if(DirType==2){
	      mask_t bishop_mask=state.effectBit<BISHOP>(P,pos1);
	      // 利きをチェックする必要あり
	      while(bishop_mask.any()){
		int num=bishop_mask.takeOneBit()+PtypeFuns<BISHOP>::indexNum*32;
		Piece p2=state.getPieceOf(num);
		if(p2.isPromoted())
		  action.unknownMove(p2.position(),pos1,p1,PBISHOP,false,P);
		else{
		  Position from=p2.position();
		  if(pos1.canPromote<P>() || from.canPromote<P>())
		    action.unknownMove(p2.position(),pos1,p1,PBISHOP,true,P);
		  action.unknownMove(p2.position(),pos1,p1,BISHOP,false,P);
		}
	      }
	    }
	  }
	  // - PAWN, LANCEはここで調べる?
	  //  + ただしPAWNはつみは禁止
	  if(DirType==0){
	    if(! state.isPawnMaskSet<P>(target.x()) &&
	       state.hasPieceOnStand<PAWN>(P)){
	      // 利きをさえぎるパターンの検証
#ifndef GENERATE_PAWNDROP_CHECKMATE
	      if(((state.Iking8Info(altP)&(0xff00ull|(1ull<<(U+24))))^(1ull<<(U+24)))!=0 || blockingU<P>(state,pos))
		action.dropMove(pos,PAWN,P);
	      else
		hasPawnCheckmate=true;
#else
	      action.dropMove(pos,PAWN,P);
#endif
	    }
	    if(state.hasPieceOnStand<LANCE>(P)){
	      action.dropMove(pos,LANCE,P);
	      for(pos-=DirectionPlayerTraits<U,P>::offset();
		  pos!=pos1;pos-=DirectionPlayerTraits<U,P>::offset()){
		action.dropMove(pos,LANCE,P);
	      }
	    }
	  }
	}
      }
      /**
       * int DirType : 0  - U
       *               1  - LRD
       *               2  - UL,UR,DL,DR
       * dirOffset = DirectionPlayerTraits<Dir,P>::offset()
       */
      template<osl::Player P,int DirType,class Action>
      void generateDirNotKing(const NumEffectState& state,Position target,Action& action,CArray<unsigned char,8>& pieceMobility, int& spaces, PieceMask const& notPieceMask,Offset dirOffset,Direction Dir,Direction primDir,int ptypeMask,Direction dirByBlack
)
      {
	const Player altP=PlayerTraits<P>::opponent;
	Position pos=target-dirOffset;
	if(!pos.isOnBoard()){
	  pieceMobility[dirByBlack]=pos.uintValue();
	  return;
	}
	Piece p=state.getPieceAt(pos);
	if(p.canMoveOn<P>()){
	  // - posに利きがある
	  const PieceMask pieceMask=state.getOnBoardMask(P)&state.getEffect(pos)&notPieceMask;
	  if(pieceMask.any())
	    generateMoveToPtypeMask<P,Action>(state,pos,p,action,
					      ptypeMask,pieceMask);
	}
	Position nextPosition=pos;
	if(p.isEmpty()){
	  spaces|=(1u<<Dir);
	  if(DirType==0 && ! state.isPawnMaskSet<P>(target.x()) &&
	     state.hasPieceOnStand<PAWN>(P))
	    action.dropMove(pos,PAWN,P);
	  do{
	    pos-=dirOffset;
	    p=state.getPieceAt(pos);
	  } while(p.isEmpty());
	}
	if(p.isOnBoardByOwner<P>() && state.hasEffectByPiece(p,target)){
	  for(;;){
	    Piece p1=state.longEffectOfDirection(P,p,inverse(Dir));
	    if(!p1.isOnBoardByOwner<P>()){
	      break;
	    }
	    p=p1;
	  } 
	  pos=p.position()-dirOffset;
	  while((p=state.getPieceAt(pos)).isEmpty())
	    pos-=dirOffset;
	}
	else if (p.isOnBoardByOwner<altP>() && state.hasEffectByPiece(p,target)){
	  // shadowは1つだけ見る
	  Piece p1=state.longEffectOfDirection(altP,p,Dir);
//	  std::cerr << "taret=" << target << ",p=" << p << ",p1=" << p1 << std::endl;
	  if(p1.isOnBoardByOwner<P>()){
	    if(pos!=nextPosition){
	      Position from=p1.position();
	      if(p1.isPromoted())
		action.unknownMove(from,pos,p,p1.ptype(),false,P);
	      else{
		if(from.canPromote<P>() || pos.canPromote<P>())
		  action.unknownMove(from,pos,p,promote(p1.ptype()),true,P);
		action.unknownMove(from,pos,p,p1.ptype(),false,P);
	      }
	    }
	    pos=p1.position();
	    p=p1;
	  }
	  else{
	    pos=p.position()-dirOffset;
	    while((p=state.getPieceAt(pos)).isEmpty())
	      pos-=dirOffset;
	  }
	}
      	pieceMobility[dirByBlack]=pos.uintValue();
	if(p.isOnBoardByOwner<P>()){
	  Piece p1=state.longEffectOfDirection(P,p,inverse(Dir));
	  if(p1.isOnBoardByOwner<P>()){
	    Open<P>::template generate<Action>(state,p,action,target,primDir);
	  }
	}
	else if(p.isOnBoardByOwner<altP>() && pos!=nextPosition){
	  if(DirType==0){
	    mask_t lance_mask=state.selectLong<LANCE>(pos,P);
	    if(lance_mask.any()){
	      assert(!lance_mask.hasMultipleBit());
	      int num=lance_mask.bsf()+PtypeFuns<LANCE>::indexNum*32;
	      Piece p2=state.getPieceOf(num);
	      action.unknownMove(p2.position(),pos,p,LANCE,false,P);
	    }
	  }
	  if(DirType <= 1){
	    mask_t rook_mask=state.effectBit<ROOK>(P,pos);
	    while(rook_mask.any()){
	      int num=rook_mask.takeOneBit()+PtypeFuns<ROOK>::indexNum*32;
	      Piece p2=state.getPieceOf(num);
	      if(p2.position()==target) continue;
	      if(p2.isPromoted())
		action.unknownMove(p2.position(),pos,p,PROOK,false,P);
	      else{
		Position from=p2.position();
		if(pos.canPromote<P>() || from.canPromote<P>())
		  action.unknownMove(p2.position(),pos,p,PROOK,true,P);
		action.unknownMove(p2.position(),pos,p,ROOK,false,P);
	      }
	    }
	  }
	  if(DirType == 2){
	    mask_t bishop_mask=state.effectBit<BISHOP>(P,pos);
	    // 利きをチェックする必要あり
	    while(bishop_mask.any()){
	      int num=bishop_mask.takeOneBit()+PtypeFuns<BISHOP>::indexNum*32;
	      Piece p2=state.getPieceOf(num);
	      if(p2.position()==target) continue;
//	      std::cerr << "target=" << target << ",p=" << p << ",p2=" << p2 << std::endl;
	      if(p2.isPromoted())
		action.unknownMove(p2.position(),pos,p,PBISHOP,false,P);
	      else{
		Position from=p2.position();
		if(pos.canPromote<P>() || from.canPromote<P>())
		  action.unknownMove(p2.position(),pos,p,PBISHOP,true,P);
		action.unknownMove(p2.position(),pos,p,BISHOP,false,P);
	      }
	    }
	  }
	}
	// - PAWN, LANCEはここで調べる?
	//  + ただしPAWNはつみは禁止
	if(DirType == 0){
	  if(state.hasPieceOnStand<LANCE>(P)){
	    for(pos+=DirectionPlayerTraits<U,P>::offset();
		pos!=target;pos+=DirectionPlayerTraits<U,P>::offset()){
	      if(state.getPieceAt(pos).isEmpty())
		action.dropMove(pos,LANCE,P);
	    }
	  }
	}
      }

      template<osl::Player P,osl::Direction Dir,class Action,bool hasKnight>
      void generateKnight(const NumEffectState& state,Position target,Action& action)
      {
	Position pos=target-DirectionPlayerTraits<Dir,P>::offset();
	if(!pos.isOnBoard()) return;
	Piece p=state.getPieceAt(pos);
	if(!p.canMoveOn<P>()) return;
	mask_t mask=state.effectBit<KNIGHT>(P, pos);
	mask &= ~state.promotedPieces().getMask<KNIGHT>();
	while(mask.any()){
	  const int num = mask.takeOneBit()+PtypeFuns<KNIGHT>::indexNum*32;
	  Piece p1=state.getPieceOf(num);
	  action.unknownMove(p1.position(),pos,p,KNIGHT,false,P);
	}
	if(hasKnight && p.isEmpty()){
	  action.dropMove(pos,KNIGHT,P);
	}
      }
      template <osl::Player P,class Action>
      void generateDrop(const NumEffectState& state,Position target,Action& action,int spaceMask,osl::Ptype T,int dirMask,Offset offset)
      {
	if((spaceMask&dirMask)!=0){
	  Position pos=target-offset;
	  action.dropMove(pos,T,P);
	}
      }
      template<osl::Player P,class Action>
      void generateRookLongMove(const NumEffectState& state,Position target,Action& action)
      {
	const Player altP=PlayerTraits<P>::opponent;
	for(int num=PtypeTraits<ROOK>::indexMin;num<PtypeTraits<ROOK>::indexLimit;num++){
	  Piece p=state.getPieceOf(num);
	  if(!p.isOnBoardByOwner<P>()) continue;
	  if(target.isULRD(p.position())){
	    continue;
	  }
	  int target_x=target.x();
	  int target_y=target.y();
	  int rook_x=p.position().x();
	  int rook_y=p.position().y();
	  if(p.isPromoted()){
	    if((unsigned int)(target_x-rook_x+1)>2u){ // abs(target_x-rook_x)>1
	      if((unsigned int)(target_y-rook_y+1)>2u){ // abs(target_y-rook_y)>1
		{
		  Position pos(rook_x,target_y);
		  Piece p1=state.getPieceAt(pos);
		  if(state.kingMobilityAbs(altP,R).uintValue() > pos.uintValue() &&
		     pos.uintValue() > state.kingMobilityAbs(altP,L).uintValue() &&
		     state.getEffect(pos).test(num)
		    ){
		    action.simpleMove(p.position(),pos,PROOK,false,P);
		  }
		}
		{
		  Position pos(target_x,rook_y);
		  Piece p1=state.getPieceAt(pos);
		  if(state.kingMobilityAbs(altP,U).uintValue() > pos.uintValue() &&
		     pos.uintValue() > state.kingMobilityAbs(altP,D).uintValue() &&
		     state.getEffect(pos).test(num)
		    ){
		    action.simpleMove(p.position(),pos,PROOK,false,P);
		  }
		}
	      }
	      else{ // (abs(target_x-rook_x)>1 && abs(target_y-rook_y)==1
		int min_x=state.kingMobilityAbs(altP,L).x()+1;
		int max_x=state.kingMobilityAbs(altP,R).x()-1;
		if(target_x>rook_x) max_x=target_x-2;
		else min_x=target_x+2;
		min_x=std::max(min_x,rook_x-1);
		max_x=std::min(max_x,rook_x+1);
		for(int x=min_x;x<=max_x;x++){
		  Position pos=Position::makeNoCheck(x,target_y);
		  Piece p1=state.getPieceAt(pos);
		  if(p1.canMoveOn<P>())
		    action.unknownMove(p.position(),pos,p1,PROOK,false,P);
		}
	      }
	    }
	    else if((unsigned int)(target_y-rook_y+1)>2u){ // abs(target_y-rook_y)>1, abs(target_x-rook_x)==1
	      int min_y=state.kingMobilityAbs(altP,D).y()+1;
	      int max_y=state.kingMobilityAbs(altP,U).y()-1;
	      if(target_y>rook_y) max_y=target_y-2;
	      else min_y=target_y+2;
	      min_y=std::max(min_y,rook_y-1);
	      max_y=std::min(max_y,rook_y+1);
	      for(int y=min_y;y<=max_y;y++){
		Position pos=Position::makeNoCheck(target_x,y);
		Piece p1=state.getPieceAt(pos);
		if(p1.canMoveOn<P>())
		  action.unknownMove(p.position(),pos,p1,PROOK,false,P);
	      }
	    }
	  }
	  else{ // ROOK
	    // vertical move
	    if((unsigned int)(target_x-rook_x+1)>2u){ // abs(target_x-rook_x)>1
	      Position pos(rook_x,target_y);
	      if(state.kingMobilityAbs(altP,R).uintValue() > pos.uintValue() &&
		 pos.uintValue() > state.kingMobilityAbs(altP,L).uintValue() &&
		 state.getEffect(pos).test(num)
		){
		if(Position::canPromoteY<P>(rook_y) || Position::canPromoteY<P>(target_y)){
		  action.simpleMove(p.position(),pos,PROOK,true,P);
		}
		action.simpleMove(p.position(),pos,ROOK,false,P);
	      }
	    }
	    // horizontal move
	    if((unsigned int)(target_y-rook_y+1)>2u){ // abs(target_y-rook_y)>1
	      Position pos(target_x,rook_y);
	      if(state.kingMobilityAbs(altP,U).uintValue() > pos.uintValue() &&
		 pos.uintValue() > state.kingMobilityAbs(altP,D).uintValue() &&
		 state.getEffect(pos).test(num)
		){
		if(Position::canPromoteY<P>(rook_y)){
		  action.simpleMove(p.position(),pos,PROOK,true,P);
		}
		action.simpleMove(p.position(),pos,ROOK,false,P);
	      }
	    }
	  }
	}
      }
      template<osl::Player P,class Action>
      void generateRookLongMoveNotKing(const NumEffectState& state,Position target,Action& action,CArray<unsigned char,8> const& pieceMobility)
      {
	for(int num=PtypeTraits<ROOK>::indexMin;num<PtypeTraits<ROOK>::indexLimit;num++){
	  Piece p=state.getPieceOf(num);
	  if(!p.isOnBoardByOwner<P>()) continue;
	  if(target.isULRD(p.position())){
	    continue;
	  }
	  int target_x=target.x();
	  int target_y=target.y();
	  int rook_x=p.position().x();
	  int rook_y=p.position().y();
	  if(p.isPromoted()){
	    if((unsigned int)(target_x-rook_x+1)>2u){ // abs(target_x-rook_x)>1
	      if((unsigned int)(target_y-rook_y+1)>2u){ // abs(target_y-rook_y)>1
		{
		  Position pos(rook_x,target_y);
		  Piece p1=state.getPieceAt(pos);
		  if(p1.canMoveOn<P>() &&
		     pieceMobility[R] > pos.uintValue() &&
		     pos.uintValue() > pieceMobility[L] &&
		     state.getEffect(pos).test(num)
		    ){
		    action.unknownMove(p.position(),pos,p1,PROOK,false,P);
		  }
		}
		{
		  Position pos(target_x,rook_y);
		  Piece p1=state.getPieceAt(pos);
		  if(p1.canMoveOn<P>() &&
		     pieceMobility[U] > pos.uintValue() &&
		     pos.uintValue() > pieceMobility[D] &&
		     state.getEffect(pos).test(num)){
		    action.unknownMove(p.position(),pos,p1,PROOK,false,P);
		  }
		}
	      }
	      else{ // (abs(target_x-rook_x)>1 && abs(target_y-rook_y)==1
		int min_x=Position::makeDirect(pieceMobility[L]).x()+1;
		int max_x=Position::makeDirect(pieceMobility[R]).x()-1;
		if(target_x>rook_x) max_x=target_x-2;
		else min_x=target_x+2;
		min_x=std::max(min_x,rook_x-1);
		max_x=std::min(max_x,rook_x+1);
		for(int x=min_x;x<=max_x;x++){
		  Position pos=Position::makeNoCheck(x,target_y);
		  Piece p1=state.getPieceAt(pos);
		  if(p1.canMoveOn<P>())
		    action.unknownMove(p.position(),pos,p1,PROOK,false,P);
		}
	      }
	    }
	    else if((unsigned int)(target_y-rook_y+1)>2u){ // abs(target_y-rook_y)>1, abs(target_x-rook_x)==1
	      int min_y=Position::makeDirect(pieceMobility[D]).y()+1;
	      int max_y=Position::makeDirect(pieceMobility[U]).y()-1;
	      if(target_y>rook_y) max_y=target_y-2;
	      else min_y=target_y+2;
	      min_y=std::max(min_y,rook_y-1);
	      max_y=std::min(max_y,rook_y+1);
	      for(int y=min_y;y<=max_y;y++){
		Position pos=Position::makeNoCheck(target_x,y);
		Piece p1=state.getPieceAt(pos);
		if(p1.canMoveOn<P>())
		  action.unknownMove(p.position(),pos,p1,PROOK,false,P);
	      }
	    }
	  }
	  else{ // ROOK
	    // vertical move
	    if((unsigned int)(target_x-rook_x+1)>2u){ // abs(target_x-rook_x)>1
	      Position pos(rook_x,target_y);
	      Piece p1=state.getPieceAt(pos);
	      if(p1.canMoveOn<P>() &&
		 pieceMobility[R] > pos.uintValue() &&
		 pos.uintValue() > pieceMobility[L] &&
		 state.getEffect(pos).test(num)
		){
		if(Position::canPromoteY<P>(rook_y) || Position::canPromoteY<P>(target_y)){
		  action.unknownMove(p.position(),pos,p1,PROOK,true,P);
		}
		action.unknownMove(p.position(),pos,p1,ROOK,false,P);
	      }
	    }
	    // horizontal move
	    if((unsigned int)(target_y-rook_y+1)>2u){ // abs(target_y-rook_y)>1
	      Position pos(target_x,rook_y);
	      Piece p1=state.getPieceAt(pos);
	      if(p1.template canMoveOn<P>() &&
		 pieceMobility[U] > pos.uintValue() &&
		 pos.uintValue() > pieceMobility[D] &&
		 state.getEffect(pos).test(num)
		){
		if(Position::canPromoteY<P>(rook_y)){
		  action.unknownMove(p.position(),pos,p1,PROOK,true,P);
		}
		action.unknownMove(p.position(),pos,p1,ROOK,false,P);
	      }
	    }
	  }
	}
      }
      template<osl::Player P,class Action>
      void generateBishopLongMove(const NumEffectState& state,Position target,Action& action)
      {
	const Player altP=PlayerTraits<P>::opponent;
	for(int num=PtypeTraits<BISHOP>::indexMin;num<PtypeTraits<BISHOP>::indexLimit;num++){
	  Piece p=state.getPieceOf(num);
	  if(!p.isOnBoardByOwner<P>()) continue;
	  int target_x=target.x();
	  int target_y=target.y();
	  int target_xPy=target_x+target_y;
	  int target_xMy=target_x-target_y;
	  int bishop_x=p.position().x();
	  int bishop_y=p.position().y();
	  int bishop_xPy=bishop_x+bishop_y;
	  int bishop_xMy=bishop_x-bishop_y;
	  if(p.isPromoted()){
	    // 市松模様のparityの違う場合も，隣ならOK?
	    if(((target_xPy^bishop_xPy)&1)!=0){
	      if((unsigned int)(target_xPy-bishop_xPy+1)<=2u){ // abs(target_xPy-bishop_xPy)==1
		Position ul=state.kingMobilityAbs(altP,UL);
		Position dr=state.kingMobilityAbs(altP,DR);
		int min_xMy=ul.x()-ul.y()+2;
		int max_xMy=dr.x()-dr.y()-2;
		if(target_xMy>bishop_xMy) max_xMy=target_xMy-4;
		else min_xMy=target_xMy+4;
		min_xMy=std::max(min_xMy,bishop_xMy-1);
		max_xMy=std::min(max_xMy,bishop_xMy+1);
		for(int xMy=min_xMy;xMy<=max_xMy;xMy+=2){
		  int pos_x=(target_xPy+xMy)>>1;
		  int pos_y=(target_xPy-xMy)>>1;
		  Position pos=Position::makeNoCheck(pos_x,pos_y);
		  action.simpleMove(p.position(),pos,PBISHOP,false,P);
		}
		continue;
	      }
	      else if((unsigned int)(target_xMy-bishop_xMy+1)<=2u){ // abs(target_xMy-bishop_xMy)==1
		Position dl=state.kingMobilityAbs(altP,DL);
		Position ur=state.kingMobilityAbs(altP,UR);
		int min_xPy=dl.x()+dl.y()+2;
		int max_xPy=ur.x()+ur.y()-2;
		if(target_xPy>bishop_xPy) max_xPy=target_xPy-4;
		else min_xPy=target_xPy+4;
		min_xPy=std::max(min_xPy,bishop_xPy-1);
		max_xPy=std::min(max_xPy,bishop_xPy+1);
		for(int xPy=min_xPy;xPy<=max_xPy;xPy+=2){
		  int pos_x=(xPy+target_xMy)>>1;
		  int pos_y=(xPy-target_xMy)>>1;
		  Position pos=Position::makeNoCheck(pos_x,pos_y);
		  action.simpleMove(p.position(),pos,PBISHOP,false,P);
		}
		continue;
	      }
	      continue;
	    }
	    //  / 方向(dx==dy)から王手をかける
	    if((unsigned int)(target_xPy-bishop_xPy+2)>4u){ // abs(target_xPy-bishop_xPy)>2
	      int pos_x=(bishop_xPy+target_xMy)>>1;
	      int pos_y=(bishop_xPy-target_xMy)>>1;
	      Position pos=Position::makeNoCheck(pos_x,pos_y);
	      if(pos.isOnBoard()){
		if(state.kingMobilityAbs(altP,UR).uintValue() > pos.uintValue() &&
		   pos.uintValue() > state.kingMobilityAbs(altP,DL).uintValue() &&
		   state.getEffect(pos).test(num)
		  ){
		  action.simpleMove(p.position(),pos,PBISHOP,false,P);
		}
	      }
	    }
	    //  \ 方向(dx== -dy)から王手をかける
	    if((unsigned int)(target_xMy-bishop_xMy+2)>4u){ // abs(target_xMy-bishop_xMy)>2
	      int pos_x=(target_xPy+bishop_xMy)>>1;
	      int pos_y=(target_xPy-bishop_xMy)>>1;
	      Position pos=Position::makeNoCheck(pos_x,pos_y);
	      if(pos.isOnBoard()){
		if(state.kingMobilityAbs(altP,DR).uintValue() > pos.uintValue() &&
		   pos.uintValue() > state.kingMobilityAbs(altP,UL).uintValue() &&
		   state.getEffect(pos).test(num)
		  ){
		  action.simpleMove(p.position(),pos,PBISHOP,false,P);
		}
	      }
	    }
	  }
	  else{ // BISHOP
	    // 市松模様のparityの違う場合は王手できない
	    if(((target_xPy^bishop_xPy)&1)!=0) continue;
	    //  / 方向(dx==dy)から王手をかける
	    if((unsigned int)(target_xPy-bishop_xPy+2)>4u){ // abs(target_xPy-bishop_xPy)>2
	      int pos_x=(bishop_xPy+target_xMy)>>1;
	      int pos_y=(bishop_xPy-target_xMy)>>1;
	      Position pos=Position::makeNoCheck(pos_x,pos_y);
	      if(pos.isOnBoard()){
		if(state.kingMobilityAbs(altP,UR).uintValue() > pos.uintValue() &&
		   pos.uintValue() > state.kingMobilityAbs(altP,DL).uintValue() &&
		   state.getEffect(pos).test(num)
		  ){
		  if(p.position().canPromote<P>() || pos.canPromote<P>())
		    action.simpleMove(p.position(),pos,PBISHOP,true,P);
		  action.simpleMove(p.position(),pos,BISHOP,false,P);
		}
	      }
	    }
	    //  \ 方向(dx== -dy)から王手をかける
	    if((unsigned int)(target_xMy-bishop_xMy+2)>4u){ // abs(target_xMy-bishop_xMy)>2
	      int pos_x=(target_xPy+bishop_xMy)>>1;
	      int pos_y=(target_xPy-bishop_xMy)>>1;
	      Position pos=Position::makeNoCheck(pos_x,pos_y);
	      if(pos.isOnBoard()){
		if(state.kingMobilityAbs(altP,DR).uintValue() > pos.uintValue() &&
		   pos.uintValue() > state.kingMobilityAbs(altP,UL).uintValue() &&
		   state.getEffect(pos).test(num)
		  ){
		  if(p.position().canPromote<P>() || pos.canPromote<P>())
		    action.simpleMove(p.position(),pos,PBISHOP,true,P);
		  action.simpleMove(p.position(),pos,BISHOP,false,P);
		}
	      }
	    }

	  }
	}
      }
      template<osl::Player P,class Action>
      void generateBishopLongMoveNotKing(const NumEffectState& state,Position target,Action& action,CArray<unsigned char,8> const& pieceMobility)
      {
	for(int num=PtypeTraits<BISHOP>::indexMin;num<PtypeTraits<BISHOP>::indexLimit;num++){
	  Piece p=state.getPieceOf(num);
	  if(!p.isOnBoardByOwner<P>()) continue;
	  int target_x=target.x();
	  int target_y=target.y();
	  int target_xPy=target_x+target_y;
	  int target_xMy=target_x-target_y;
	  int bishop_x=p.position().x();
	  int bishop_y=p.position().y();
	  int bishop_xPy=bishop_x+bishop_y;
	  int bishop_xMy=bishop_x-bishop_y;
	  if(p.isPromoted()){
	    // 市松模様のparityの違う場合も，隣ならOK?
	    if(((target_xPy^bishop_xPy)&1)!=0){
	      if((unsigned int)(target_xPy-bishop_xPy+1)<=2u){ // abs(target_xPy-bishop_xPy)==1
		Position ul=Position::makeDirect(pieceMobility[UL]);
		Position dr=Position::makeDirect(pieceMobility[DR]);
		int min_xMy=ul.x()-ul.y()+2;
		int max_xMy=dr.x()-dr.y()-2;
		if(target_xMy>bishop_xMy) max_xMy=target_xMy-4;
		else min_xMy=target_xMy+4;
		min_xMy=std::max(min_xMy,bishop_xMy-1);
		max_xMy=std::min(max_xMy,bishop_xMy+1);
		for(int xMy=min_xMy;xMy<=max_xMy;xMy+=2){
		  int pos_x=(target_xPy+xMy)>>1;
		  int pos_y=(target_xPy-xMy)>>1;
		  Position pos=Position::makeNoCheck(pos_x,pos_y);
		  Piece p1=state.getPieceAt(pos);
		  if(p1.canMoveOn<P>())
		    action.unknownMove(p.position(),pos,p1,PBISHOP,false,P);
		}
		continue;
	      }
	      else if((unsigned int)(target_xMy-bishop_xMy+1)<=2u){ // abs(target_xMy-bishop_xMy)==1
		Position dl=Position::makeDirect(pieceMobility[DL]);
		Position ur=Position::makeDirect(pieceMobility[UR]);
		int min_xPy=dl.x()+dl.y()+2;
		int max_xPy=ur.x()+ur.y()-2;
		if(target_xPy>bishop_xPy) max_xPy=target_xPy-4;
		else min_xPy=target_xPy+4;
		min_xPy=std::max(min_xPy,bishop_xPy-1);
		max_xPy=std::min(max_xPy,bishop_xPy+1);
		for(int xPy=min_xPy;xPy<=max_xPy;xPy+=2){
		  int pos_x=(xPy+target_xMy)>>1;
		  int pos_y=(xPy-target_xMy)>>1;
		  Position pos=Position::makeNoCheck(pos_x,pos_y);
		  Piece p1=state.getPieceAt(pos);
		  if(p1.canMoveOn<P>())
		    action.unknownMove(p.position(),pos,p1,PBISHOP,false,P);
		}
		continue;
	      }
	      continue;
	    }
	    //  / 方向(dx==dy)から王手をかける
	    if((unsigned int)(target_xPy-bishop_xPy+2)>4u){ // abs(target_xPy-bishop_xPy)>2
	      int pos_x=(bishop_xPy+target_xMy)>>1;
	      int pos_y=(bishop_xPy-target_xMy)>>1;
	      Position pos=Position::makeNoCheck(pos_x,pos_y);
	      if(pos.isOnBoard()){
		if(pieceMobility[UR] > pos.uintValue() &&
		   pos.uintValue() > pieceMobility[DL] &&
		   state.getEffect(pos).test(num)){
		  Piece p1=state.getPieceAt(pos);
//		  std::cerr << "dx==dy : from=" << p.position() << ",to=" << pos << ",capture=" << p1 << std::endl;
		  if(p1.canMoveOn<P>())
		    action.unknownMove(p.position(),pos,p1,PBISHOP,false,P);
		}
	      }
	    }
	    //  \ 方向(dx== -dy)から王手をかける
	    if((unsigned int)(target_xMy-bishop_xMy+2)>4u){ // abs(target_xMy-bishop_xMy)>2
	      int pos_x=(target_xPy+bishop_xMy)>>1;
	      int pos_y=(target_xPy-bishop_xMy)>>1;
	      Position pos=Position::makeNoCheck(pos_x,pos_y);
	      if(pos.isOnBoard()){
		if(pieceMobility[DR] > pos.uintValue() &&
		   pos.uintValue() > pieceMobility[UL] &&
		   state.getEffect(pos).test(num)
		  ){
		  Piece p1=state.getPieceAt(pos);
//		  std::cerr << "dx==-dy : from=" << p.position() << ",to=" << pos << ",capture=" << p1 << std::endl;
		  if(p1.canMoveOn<P>())
		    action.unknownMove(p.position(),pos,p1,PBISHOP,false,P);
		}
	      }
	    }
	  }
	  else{ // BISHOP
	    // 市松模様のparityの違う場合は王手できない
	    if(((target_xPy^bishop_xPy)&1)!=0) continue;
	    //  / 方向(dx==dy)から王手をかける
	    if((unsigned int)(target_xPy-bishop_xPy+2)>4u){ // abs(target_xPy-bishop_xPy)>2
	      int pos_x=(bishop_xPy+target_xMy)>>1;
	      int pos_y=(bishop_xPy-target_xMy)>>1;
	      Position pos=Position::makeNoCheck(pos_x,pos_y);
	      if(pos.isOnBoard()){
//		std::cerr << "dr=" << Position::makeDirect(pieceMobility[DR]) << ",pos=" << pos << ",ul=" << Position::makeDirect(pieceMobility[UL]) <<std::endl;
		if(pieceMobility[UR] > pos.uintValue() &&
		   pos.uintValue() > pieceMobility[DL] &&
		   state.getEffect(pos).test(num)
		  ){
		  Piece p1=state.getPieceAt(pos);
		  if(p1.canMoveOn<P>()){
		    
		    if(p.position().canPromote<P>() || pos.canPromote<P>())
		      action.unknownMove(p.position(),pos,p1,PBISHOP,true,P);
		    action.unknownMove(p.position(),pos,p1,BISHOP,false,P);
		  }
		}
	      }
	    }
	    //  \ 方向(dx== -dy)から王手をかける
	    if((unsigned int)(target_xMy-bishop_xMy+2)>4u){ // abs(target_xMy-bishop_xMy)>2
	      int pos_x=(target_xPy+bishop_xMy)>>1;
	      int pos_y=(target_xPy-bishop_xMy)>>1;
	      Position pos=Position::makeNoCheck(pos_x,pos_y);
	      if(pos.isOnBoard()){
		if(pieceMobility[DR] > pos.uintValue() &&
		   pos.uintValue() > pieceMobility[UL] &&
		   state.getEffect(pos).test(num)
		  ){
		  Piece p1=state.getPieceAt(pos);
		  if(p1.canMoveOn<P>()){
		    if(p.position().canPromote<P>() || pos.canPromote<P>())
		      action.unknownMove(p.position(),pos,p1,PBISHOP,true,P);
		    action.unknownMove(p.position(),pos,p1,BISHOP,false,P);
		  }
		}
	      }
	    }
	  }
	}
      }
      template<osl::Player P,class Action>
      void generateNotKing(const NumEffectState& state,Position target,Action& action)
      {
      }
    }

    template <osl::Player P,bool isAttackToKing>
    template <class Action>
    void osl::move_generator::AddEffectWithEffect<P,isAttackToKing>::
    generate(const NumEffectState& state,Position target,Action& action,bool &hasPawnCheckmate)
    {
      const Player altP=PlayerTraits<P>::opponent;
      if(!isAttackToKing){
	int spaces=0;
	CArray<unsigned char,8> pieceMobility;
	PieceMask notPieceMask;
	notPieceMask.setAll();
	int num=state.getPieceAt(target).number();
	if(num != EMPTY_NUM){
	  notPieceMask.reset(num);
	}
	detail::generateDirNotKing<P,0,Action>(state,target,action,pieceMobility,spaces,notPieceMask,
					       DirectionPlayerTraits<U,P>::offset(),U,DirectionTraits<U>::primDir,DirectionTraits<U>::ptypeMask,DirectionPlayerTraits<U,P>::directionByBlack
	  );
	if(state.hasPieceOnStand<KNIGHT>(P)){
	  detail::generateKnight<P,UUL,Action,true>(state,target,action);
	  detail::generateKnight<P,UUR,Action,true>(state,target,action);
	}
	else{
	  detail::generateKnight<P,UUL,Action,false>(state,target,action);
	  detail::generateKnight<P,UUR,Action,false>(state,target,action);
	}
	detail::generateDirNotKing<P,2,Action>(state,target,action,pieceMobility,spaces,notPieceMask,
					       DirectionPlayerTraits<UL,P>::offset(),UL,DirectionTraits<UL>::primDir,DirectionTraits<UL>::ptypeMask,DirectionPlayerTraits<UL,P>::directionByBlack
	  );
	detail::generateDirNotKing<P,2,Action>(state,target,action,pieceMobility,spaces,notPieceMask,
					       DirectionPlayerTraits<UR,P>::offset(),UR,DirectionTraits<UR>::primDir,DirectionTraits<UR>::ptypeMask,DirectionPlayerTraits<UR,P>::directionByBlack
	  );
	detail::generateDirNotKing<P,1,Action>(state,target,action,pieceMobility,spaces,notPieceMask,
					       DirectionPlayerTraits<L,P>::offset(),L,DirectionTraits<L>::primDir,DirectionTraits<L>::ptypeMask,DirectionPlayerTraits<L,P>::directionByBlack
	  );
	detail::generateDirNotKing<P,1,Action>(state,target,action,pieceMobility,spaces,notPieceMask,
					       DirectionPlayerTraits<R,P>::offset(),R,DirectionTraits<R>::primDir,DirectionTraits<R>::ptypeMask,DirectionPlayerTraits<R,P>::directionByBlack
	  );
	detail::generateDirNotKing<P,1,Action>(state,target,action,pieceMobility,spaces,notPieceMask,
					       DirectionPlayerTraits<D,P>::offset(),D,DirectionTraits<D>::primDir,DirectionTraits<D>::ptypeMask,DirectionPlayerTraits<D,P>::directionByBlack
	  );
	detail::generateDirNotKing<P,2,Action>(state,target,action,pieceMobility,spaces,notPieceMask,
					       DirectionPlayerTraits<DL,P>::offset(),DL,DirectionTraits<DL>::primDir,DirectionTraits<DL>::ptypeMask,DirectionPlayerTraits<DL,P>::directionByBlack
	  );
	detail::generateDirNotKing<P,2,Action>(state,target,action,pieceMobility,spaces,notPieceMask,
					       DirectionPlayerTraits<DR,P>::offset(),DR,DirectionTraits<DR>::primDir,DirectionTraits<DR>::ptypeMask,DirectionPlayerTraits<DR,P>::directionByBlack
	  );
	detail::generateRookLongMoveNotKing<P,Action>(state,target,action,pieceMobility);
	detail::generateBishopLongMoveNotKing<P,Action>(state,target,action,pieceMobility);
	{ // gold drop
	  unsigned int gold_mask=spaces&((1<<U)|(1<<UR)|(1<<UL)|(1<<L)|(1<<R)|(1<<D));
	  if(gold_mask !=0){
	    if(state.hasPieceOnStand<GOLD>(P)){
	      detail::generateDrop<P,Action>(state,target,action,gold_mask,
					     GOLD,(1<<U),DirectionPlayerTraits<U,P>::offset()
		);
	      detail::generateDrop<P,Action>(state,target,action,gold_mask,
					     GOLD,(1<<UL),DirectionPlayerTraits<UL,P>::offset()
		);
	      detail::generateDrop<P,Action>(state,target,action,gold_mask,
					     GOLD,(1<<UR),DirectionPlayerTraits<UR,P>::offset()
		);
	      detail::generateDrop<P,Action>(state,target,action,gold_mask,
					     GOLD,(1<<L),DirectionPlayerTraits<L,P>::offset()
		);
	      detail::generateDrop<P,Action>(state,target,action,gold_mask,
					     GOLD,(1<<R),DirectionPlayerTraits<R,P>::offset()
		);
	      detail::generateDrop<P,Action>(state,target,action,gold_mask,
					     GOLD,(1<<D),DirectionPlayerTraits<D,P>::offset()
		);
	    }
	  }
	}
	{ // silver drop
	  unsigned int silver_mask=spaces&((1<<U)|(1<<UR)|(1<<UL)|(1<<DL)|(1<<DR));
	  if(silver_mask !=0){
	    if(state.hasPieceOnStand<SILVER>(P)){
	      detail::generateDrop<P,Action>(state,target,action,silver_mask,
					     SILVER,(1<<DL),DirectionPlayerTraits<DL,P>::offset()
		);
	      detail::generateDrop<P,Action>(state,target,action,silver_mask,
					     SILVER,(1<<DR),DirectionPlayerTraits<DR,P>::offset()
		);
	      detail::generateDrop<P,Action>(state,target,action,silver_mask,
					     SILVER,(1<<U),DirectionPlayerTraits<U,P>::offset()
		);
	      detail::generateDrop<P,Action>(state,target,action,silver_mask,
					     SILVER,(1<<UL),DirectionPlayerTraits<UL,P>::offset()
		);
	      detail::generateDrop<P,Action>(state,target,action,silver_mask,
					     SILVER,(1<<UR),DirectionPlayerTraits<UR,P>::offset()
		);
	    }
	  }
	}
	{ // bishop
//	unsigned int bishop_mask=spaces&((1<<UL)|(1<<UR)|(1<<DL)|(1<<DR));
	  if(state.hasPieceOnStand<BISHOP>(P)){
	    Position ul,dr,dl,ur;
	    ul=Position::makeDirect(pieceMobility[P==BLACK ? UL : DR]);
	    dr=Position::makeDirect(pieceMobility[P==BLACK ? DR : UL]);
	    ur=Position::makeDirect(pieceMobility[P==BLACK ? UR : DL]);
	    dl=Position::makeDirect(pieceMobility[P==BLACK ? DL : UR]);
//	  std::cerr << "ul=" << ul << ",dr=" << dr << ",ur=" << ur << ",dl=" << dl << std::endl;
	    for(Position pos=dl+DirectionPlayerTraits<DL,P>::offset();
		pos!=target;pos+=DirectionPlayerTraits<DL,P>::offset())
	      if(state.getPieceAt(pos).isEmpty())
		action.dropMove(pos,BISHOP,P);
	    for(Position pos=dr-DirectionPlayerTraits<UL,P>::offset();
		pos!=target;pos-=DirectionPlayerTraits<UL,P>::offset())
	      if(state.getPieceAt(pos).isEmpty())
		action.dropMove(pos,BISHOP,P);
	    for(Position pos=ul+DirectionPlayerTraits<UL,P>::offset();
		pos!=target;pos+=DirectionPlayerTraits<UL,P>::offset())
	      if(state.getPieceAt(pos).isEmpty())
		action.dropMove(pos,BISHOP,P);
	    for(Position pos=ur-DirectionPlayerTraits<DL,P>::offset();
		pos!=target;pos-=DirectionPlayerTraits<DL,P>::offset())
	      if(state.getPieceAt(pos).isEmpty())
		action.dropMove(pos,BISHOP,P);
	  }
	}
	{
//	unsigned int rook_mask=spaces&((1<<U)|(1<<L)|(1<<R)|(1<<D));
	  if(state.hasPieceOnStand<ROOK>(P)){
	    Position l,r,d,u;
	    l=Position::makeDirect(pieceMobility[P==BLACK ? L : R]);
	    r=Position::makeDirect(pieceMobility[P==BLACK ? R : L]);
	    d=Position::makeDirect(pieceMobility[P==BLACK ? D : U]);
	    u=Position::makeDirect(pieceMobility[P==BLACK ? U : D]);
	    for(Position pos=u-DirectionPlayerTraits<D,P>::offset();
		pos!=target;pos-=DirectionPlayerTraits<D,P>::offset())
	      if(state.getPieceAt(pos).isEmpty())
		action.dropMove(pos,ROOK,P);
	    for(Position pos=l+DirectionPlayerTraits<L,P>::offset();
		pos!=target;pos+=DirectionPlayerTraits<L,P>::offset())
	      if(state.getPieceAt(pos).isEmpty())
		action.dropMove(pos,ROOK,P);
	    for(Position pos=r-DirectionPlayerTraits<L,P>::offset();
		pos!=target;pos-=DirectionPlayerTraits<L,P>::offset())
	      if(state.getPieceAt(pos).isEmpty())
		action.dropMove(pos,ROOK,P);
	    for(Position pos=d+DirectionPlayerTraits<D,P>::offset();
		pos!=target;pos+=DirectionPlayerTraits<D,P>::offset())
	      if(state.getPieceAt(pos).isEmpty())
		action.dropMove(pos,ROOK,P);
	  }
	}
      }
      else{
	assert(target==state.getKingPosition(altP));
	detail::generateDir<P,0,Action>(state,target,action,hasPawnCheckmate,
					DirectionPlayerTraits<U,P>::offset(),U,DirectionTraits<U>::primDir,DirectionTraits<U>::ptypeMaskNotKing
	  );
	if(state.hasPieceOnStand<KNIGHT>(P)){
	  detail::generateKnight<P,UUL,Action,true>(state,target,action);
	  detail::generateKnight<P,UUR,Action,true>(state,target,action);
	}
	else{
	  detail::generateKnight<P,UUL,Action,false>(state,target,action);
	  detail::generateKnight<P,UUR,Action,false>(state,target,action);
	}
	detail::generateDir<P,2,Action>(state,target,action,hasPawnCheckmate,
					DirectionPlayerTraits<UL,P>::offset(),UL,DirectionTraits<UL>::primDir,DirectionTraits<UL>::ptypeMaskNotKing
	  );
	detail::generateDir<P,2,Action>(state,target,action,hasPawnCheckmate,
					DirectionPlayerTraits<UR,P>::offset(),UR,DirectionTraits<UR>::primDir,DirectionTraits<UR>::ptypeMaskNotKing

	  );
	detail::generateDir<P,1,Action>(state,target,action,hasPawnCheckmate,
					DirectionPlayerTraits<L,P>::offset(),L,DirectionTraits<L>::primDir,DirectionTraits<L>::ptypeMaskNotKing

	  );
	detail::generateDir<P,1,Action>(state,target,action,hasPawnCheckmate,
					DirectionPlayerTraits<R,P>::offset(),R,DirectionTraits<R>::primDir,DirectionTraits<R>::ptypeMaskNotKing
	  );
	detail::generateDir<P,1,Action>(state,target,action,hasPawnCheckmate,
					DirectionPlayerTraits<D,P>::offset(),D,DirectionTraits<D>::primDir,DirectionTraits<D>::ptypeMaskNotKing
	  );
	detail::generateDir<P,2,Action>(state,target,action,hasPawnCheckmate,
					DirectionPlayerTraits<DL,P>::offset(),DL,DirectionTraits<DL>::primDir,DirectionTraits<DL>::ptypeMaskNotKing
	  );
	detail::generateDir<P,2,Action>(state,target,action,hasPawnCheckmate,
					DirectionPlayerTraits<DR,P>::offset(),DR,DirectionTraits<DR>::primDir,DirectionTraits<DR>::ptypeMaskNotKing
	  );
	detail::generateRookLongMove<P,Action>(state,target,action);
	detail::generateBishopLongMove<P,Action>(state,target,action);
	int spaces=King8Info(state.Iking8Info(altP)).spaces();
	{ // gold drop
	  unsigned int gold_mask=spaces&((1<<U)|(1<<UR)|(1<<UL)|(1<<L)|(1<<R)|(1<<D));
	  if(gold_mask !=0){
	    if(state.hasPieceOnStand<GOLD>(P)){
	      detail::generateDrop<P,Action>(state,target,action,gold_mask,
					     GOLD,(1<<U),DirectionPlayerTraits<U,P>::offset()
		);
	      detail::generateDrop<P,Action>(state,target,action,gold_mask,
					     GOLD,(1<<UL),DirectionPlayerTraits<UL,P>::offset()
		);
	      detail::generateDrop<P,Action>(state,target,action,gold_mask,
					     GOLD,(1<<UR),DirectionPlayerTraits<UR,P>::offset()
		);
	      detail::generateDrop<P,Action>(state,target,action,gold_mask,
					     GOLD,(1<<L),DirectionPlayerTraits<L,P>::offset()
		);
	      detail::generateDrop<P,Action>(state,target,action,gold_mask,
					     GOLD,(1<<R),DirectionPlayerTraits<R,P>::offset()
		);
	      detail::generateDrop<P,Action>(state,target,action,gold_mask,
					     GOLD,(1<<D),DirectionPlayerTraits<D,P>::offset()
		);
	    }
	  }
	}
	{ // silver drop
	  unsigned int silver_mask=spaces&((1<<U)|(1<<UR)|(1<<UL)|(1<<DL)|(1<<DR));
	  if(silver_mask !=0){
	    if(state.hasPieceOnStand<SILVER>(P)){
	      detail::generateDrop<P,Action>(state,target,action,silver_mask,
					     SILVER,(1<<DL),DirectionPlayerTraits<DL,P>::offset()
		);
	      detail::generateDrop<P,Action>(state,target,action,silver_mask,
					     SILVER,(1<<DR),DirectionPlayerTraits<DR,P>::offset()
		);
	      detail::generateDrop<P,Action>(state,target,action,silver_mask,
					     SILVER,(1<<U),DirectionPlayerTraits<U,P>::offset()
		);
	      detail::generateDrop<P,Action>(state,target,action,silver_mask,
					     SILVER,(1<<UL),DirectionPlayerTraits<UL,P>::offset()
		);
	      detail::generateDrop<P,Action>(state,target,action,silver_mask,
					     SILVER,(1<<UR),DirectionPlayerTraits<UR,P>::offset()
		);
	    }
	  }
	}
	{ // bishop
//	unsigned int bishop_mask=spaces&((1<<UL)|(1<<UR)|(1<<DL)|(1<<DR));
	  if(state.hasPieceOnStand<BISHOP>(P)){
	    Position ul,dr,dl,ur;
	    ul=state.kingMobilityOfPlayer(altP,UL);
	    dr=state.kingMobilityOfPlayer(altP,DR);
	    ur=state.kingMobilityOfPlayer(altP,UR);
	    dl=state.kingMobilityOfPlayer(altP,DL);
	    for(Position pos=dl+DirectionPlayerTraits<DL,P>::offset();
		pos!=target;pos+=DirectionPlayerTraits<DL,P>::offset())
	      action.dropMove(pos,BISHOP,P);
	    for(Position pos=dr-DirectionPlayerTraits<UL,P>::offset();
		pos!=target;pos-=DirectionPlayerTraits<UL,P>::offset())
	      action.dropMove(pos,BISHOP,P);
	    for(Position pos=ul+DirectionPlayerTraits<UL,P>::offset();
		pos!=target;pos+=DirectionPlayerTraits<UL,P>::offset())
	      action.dropMove(pos,BISHOP,P);
	    for(Position pos=ur-DirectionPlayerTraits<DL,P>::offset();
		pos!=target;pos-=DirectionPlayerTraits<DL,P>::offset())
	      action.dropMove(pos,BISHOP,P);
	  }
	}
	{
//	unsigned int rook_mask=spaces&((1<<U)|(1<<L)|(1<<R)|(1<<D));
	  if(state.hasPieceOnStand<ROOK>(P)){
	    Position l,r,d,u;
	    l=state.kingMobilityOfPlayer(altP,L);
	    r=state.kingMobilityOfPlayer(altP,R);
	    d=state.kingMobilityOfPlayer(altP,D);
	    u=state.kingMobilityOfPlayer(altP,U);
	    for(Position pos=u-DirectionPlayerTraits<D,P>::offset();
		pos!=target;pos-=DirectionPlayerTraits<D,P>::offset())
	      action.dropMove(pos,ROOK,P);
	    for(Position pos=l+DirectionPlayerTraits<L,P>::offset();
		pos!=target;pos+=DirectionPlayerTraits<L,P>::offset())
	      action.dropMove(pos,ROOK,P);
	    for(Position pos=r-DirectionPlayerTraits<L,P>::offset();
		pos!=target;pos-=DirectionPlayerTraits<L,P>::offset())
	      action.dropMove(pos,ROOK,P);
	    for(Position pos=d+DirectionPlayerTraits<D,P>::offset();
		pos!=target;pos+=DirectionPlayerTraits<D,P>::offset())
	      action.dropMove(pos,ROOK,P);
	  }
	}
      }
    }
    template<bool isAttackToKing>
    void osl::move_generator::GenerateAddEffectWithEffect<isAttackToKing>::
    generate(Player player, const NumEffectState& state, Position target, 
	     move_action::Store& store)
    {
      using namespace osl::move_action;
      bool dummy;
      if(player==BLACK){
	SafeFilter<BLACK,Store> filter(state, store);
	AddEffectWithEffect<BLACK,isAttackToKing>::generate(state,target,filter,dummy);
      }
      else{
	SafeFilter<WHITE,Store> filter(state, store);
	AddEffectWithEffect<WHITE,isAttackToKing>::generate(state,target,filter,dummy);
      }
    }

  } // namespace move_generator
} // namespace osl
#endif /* _GENERATER_ADD_EFFECT_WITH_EFFECT_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
