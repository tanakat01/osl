#ifndef _GENERATE_PIECE_MOVES_TCC
#define _GENERATE_PIECE_MOVES_TCC
#include "osl/move_generator/pieceOnBoard.h"
#include "osl/move_action/concept.h"
namespace osl
{
  namespace move_generator
  {
    template<Player P,Ptype Type,PromoteType CanP,Direction Dir>
    template<class Action>
    void bits::PieceOnBoardLong<P,Type,CanP,Dir>::
    generate(const SimpleState& state,Piece p,int num,Position pos, Action& action)
    {
      //BOOST_CLASS_REQUIRE(Action,osl::move_action,Concept);
      const Offset offset=DirectionPlayerTraits<Dir,P>::offset;
      //  assert(offset!=0);
      Position toPos=pos+offset;
      Piece p1=state.getPieceAt(toPos);
      while(isEmpty(p1)){
	if(CanP==CanPromoteType
	   || (CanP==CheckPromoteType  && canPromotePosition<P>(toPos))){
	  action.simpleMove(pos,toPos,PtypeFuns<Type>::promotePtype,true,P);
	  if(PtypePlayerTraits<Type,P>::canDropTo(toPos))
	    action.simpleMove(pos,toPos,Type,false,P);
	}
	else{
	  action.simpleMove(pos,toPos,Type,false,P);
	}
	toPos=toPos+offset;
	p1=state.getPieceAt(toPos);
      }
      if(canMoveOn<P>(p1)){
	if(CanP==CanPromoteType 
	   || (CanP==CheckPromoteType && canPromotePosition<P>(toPos))){
	  action.unknownMove(pos,toPos,p1,PtypeFuns<Type>::promotePtype,true,P);
	  if (PtypePlayerTraits<Type,P>::canDropTo(toPos))
	    action.unknownMove(pos,toPos,p1,Type,false,P);
	}
	else{
	  action.unknownMove(pos,toPos,p1,Type,false,P);
	}
      }
    }


    template<Player P,Ptype T,Ptype MoveT,PromoteType CanP>
    template<class Action>
    void PieceOnBoardTypePromotion<P,T,MoveT,CanP>::
    generate(const SimpleState& state,Piece p,int num,Position pos, 
	     Action& action)
    {
      PieceOnBoardDir<P,T,MoveT,CanP,UL>::generate(state,p,num,pos,action);
      PieceOnBoardDir<P,T,MoveT,CanP,U>::generate(state,p,num,pos,action);
      PieceOnBoardDir<P,T,MoveT,CanP,UR>::generate(state,p,num,pos,action);
      PieceOnBoardDir<P,T,MoveT,CanP,L>::generate(state,p,num,pos,action);
      PieceOnBoardDir<P,T,MoveT,CanP,R>::generate(state,p,num,pos,action);
      PieceOnBoardDir<P,T,MoveT,CanP,DL>::generate(state,p,num,pos,action);
      PieceOnBoardDir<P,T,MoveT,CanP,D>::generate(state,p,num,pos,action);
      PieceOnBoardDir<P,T,MoveT,CanP,DR>::generate(state,p,num,pos,action);
      PieceOnBoardDir<P,T,MoveT,CanP,UUL>::generate(state,p,num,pos,action);
      PieceOnBoardDir<P,T,MoveT,CanP,UUR>::generate(state,p,num,pos,action);
      PieceOnBoardDir<P,T,MoveT,CanP,LONG_UL>::generate(state,p,num,pos,action);
      PieceOnBoardDir<P,T,MoveT,CanP,LONG_U>::generate(state,p,num,pos,action);
      PieceOnBoardDir<P,T,MoveT,CanP,LONG_UR>::generate(state,p,num,pos,action);
      PieceOnBoardDir<P,T,MoveT,CanP,LONG_L>::generate(state,p,num,pos,action);
      PieceOnBoardDir<P,T,MoveT,CanP,LONG_R>::generate(state,p,num,pos,action);
      PieceOnBoardDir<P,T,MoveT,CanP,LONG_DL>::generate(state,p,num,pos,action);
      PieceOnBoardDir<P,T,MoveT,CanP,LONG_D>::generate(state,p,num,pos,action);
      PieceOnBoardDir<P,T,MoveT,CanP,LONG_DR>::generate(state,p,num,pos,action);
    }

  } // namespace move_generator
} // namespace osl

#endif /* _GENERATE_PIECE_MOVES_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:

