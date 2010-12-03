#if 0
#ifndef _MOVE_GENERATER_ADD_EFFECT_WITH_EFFECT_H
#define _MOVE_GENERATER_ADD_EFFECT_WITH_EFFECT_H
#include "osl/misc/loki.h"
#include "osl/effect_action/simpleNoPromote.h"
#include "osl/effect_action/noPromote.h"
#include "osl/effect_action/simplePromote.h"
#include "osl/effect_action/promote.h"
#include "osl/effect_action/simpleMove.h"
#include "osl/effect_action/alwaysMove.h"
#include "osl/effect_action/betterToPromote.h"
#include "osl/effect_action/simpleBetterToPromote.h"
#include "osl/move_action/concept.h"
#include <boost/static_assert.hpp>

// AddEffectWithEffect<NumEffectState, StoreMoveAction> 以外の組み合わせで使うときは
// generateAddEffectWithEffectMoves.tcc もinclude すること (但しコンパイル時間がかかるので推奨しない)

namespace osl
{
  namespace move_generator
  {
    using namespace effect_action;
    /**
     * 利きをつける手を生成 利きを持つstateでしか使えない.
     * AddEffectよりも遅いので今となっては意味はない．
     * アルゴリズム:
     * \li 利きをつけたいマスから8近傍方向(長い利きも)，桂馬近傍の自分の利きをチェック
     * \li 自分の利きがあった時に，そこに移動したら問題のマスに利きをつけられる駒の種類かをチェックする
     * 特徴:
     * \li 相手玉の自由度が小さく，近傍に自分の利きがない時は高速に判定
     * \li 平均的にはAddEffectには速度では及ばない
     */
    template<class Action>
    class AddEffectWithEffect
    {
      BOOST_CLASS_REQUIRE(Action,osl::move_action,Concept);
    public:
      /**
       * @param 最初のInt2Type : DirectionにTypeが利きを持つか
       * @param 次のInt2Type ; pawnかどうか
       */
      template<Player P>
      static void generateDropSub(const NumEffectState& state,Position pos,Ptype ptype,Action& action,Int2Type<false>,Int2Type<true>){
      }
      template<Player P>
      static void generateDropSub(const NumEffectState& state,Position pos,Ptype ptype,Action& action,Int2Type<false>,Int2Type<false>){
      }
      template<Player P>
      static void generateDropSub(const NumEffectState& state,Position pos,Ptype ptype,Action& action,Int2Type<true>,Int2Type<true>){
	if(!state.isPawnMaskSet(P,pos.x()) &&
	   state.template hasPieceInStand<P,PAWN>())
	  action.dropMove(pos,PAWN,P);
      }
      template<Player P>
      static void generateDropSub(const NumEffectState& state,Position pos,Ptype ptype,Action& action,Int2Type<true>,Int2Type<false>){
	if(state.hasPieceInStand(P,ptype))
	  action.dropMove(pos,ptype,P);
      }
      template<Player P,Direction Dir,Ptype Type>
      static void generateDrop(const NumEffectState& state,Position pos,Action& action){
	generateDropSub<P>(state,pos,Type,action,Int2Type<PtypeDirectionTraits<Type,Dir>::canMove>(),Int2Type<Type==PAWN>());
      }
      // simple moves
      template<Player P,Ptype Type,MoveType mt>
      static void generateSimpleMovesToSub(const NumEffectState& state,Position from,Action& action,Int2Type<mt>);

      template<Player P,Ptype Type>
      static void generateSimpleMovesToSub(const NumEffectState& state,Position from,Action& action,Int2Type<CannotMove>){
      }

      template<Player P,Ptype Type>
      static void generateSimpleMovesToSub(const NumEffectState& state,Position from,Action& action,Int2Type<NoConstraint>){
	SimpleMove<Action> ac(action);
	state.template forEachEffectPtype<P,Type,SimpleMove<Action>  >(from,ac);
      }

      template<Player P,Ptype Type>
      static void generateSimpleMovesToSub(const NumEffectState& state,Position from,Action& action,Int2Type<OnlyPromoted>){
	SimplePromote<Action> ac(action);
	state.template forEachEffectPtype<P,Type,SimplePromote<Action>  >(from,ac);
      }

      template<Player P,Ptype Type>
      static void generateSimpleMovesToSub(const NumEffectState& state,Position from,Action& action,Int2Type<OnlyBasic>){
	SimpleNoPromote<Action> ac(action);
	state.template forEachEffectPtype<P,Type,SimpleNoPromote<Action>  >(from,ac);
      }

      template<Player P,Direction Dir,Ptype Type>
      static void generateSimpleMovesTo(const NumEffectState& state,Position from,Action& action);

      // capture moves
      template<Player P,Ptype Type,MoveType mt>
      static void generateCaptureMovesToSub(const NumEffectState& state,Position from,Action& action,Int2Type<mt>);

      template<Player P,Ptype Type>
      static void generateCaptureMovesToSub(const NumEffectState& state,Position from,Action& action,Int2Type<noMove>){
      }

      template<Player P,Ptype Type>
      static void generateCaptureMovesToSub(const NumEffectState& state,Position from,Action& action,Int2Type<alwaysMove>){
	AlwaysMove<Action> ac(state, action);
	state.template forEachEffectPtype<P,Type,AlwaysMove<Action>  >(from,ac);
      }

      template<Player P,Ptype Type>
      static void generateCaptureMovesToSub(const NumEffectState& state,Position from,Action& action,Int2Type<promoteMove>){
	Promote<Action> ac(state, action);
	state.template forEachEffectPtype<P,Type,Promote<Action>  >(from,ac);
      }

      template<Player P,Ptype Type>
      static void generateCaptureMovesToSub(const NumEffectState& state,Position from,Action& action,Int2Type<noPromoteMove>){
	NoPromote<Action> ac(state, action);
	state.template forEachEffectPtype<P,Type,NoPromote<Action>  >(from,ac);
      }


      template<Player P,Direction Dir,Ptype Type>
      static void generateCaptureMovesTo(const NumEffectState& state,Position from,Action& action);

      /** including unpromoted knights*/
      template<Player P,Direction Dir>
      static void generateEffectDir(const NumEffectState& state,Position pos,Action& action);
      /** unpomoted knights only 
       *  (1,1)に後手の桂馬の利きがあるかをチェックする際に，Position::STAND()のposition
       の升目をチェックします．この升目はPIECE_EDGEが書かれていることが想定さ
       れています．
      */
      template<Player P,Direction Dir>
      static void generateEffectDirKnight(const NumEffectState& state,Position pos,Action & action){
	Position pos1=pos-DirectionPlayerTraits<Dir,P>::offset();
	Piece p=state.getPieceAt(pos1);
	if(p.isEmpty()){
	  // shortで置く手を生成する
	  generateDrop<P,Dir,KNIGHT>(state,pos1,action);
	  // Knightの利きがあるかどうか
	  // かつpromoteしていないかどうか
	  SimpleNoPromote<Action> ac(action);
	  state.template forEachEffectPtype<P,KNIGHT,SimpleNoPromote<Action>  >(pos1,ac);
	}
	else if(canMoveOn<P>(p)){ 
	  NoPromote<Action> ac(state, action);
	  state.template forEachEffectPtype<P,KNIGHT,NoPromote<Action>  >(pos1,ac);
	}
      }
      template<Player P>
      static void generateMoves(const NumEffectState& state,Position pos,Action& action);
      static void generateMoves(Player p, const NumEffectState& state, Position pos, Action& action)
      {
	if (p == BLACK)
	  generateMoves<BLACK>(state, pos, action);
	else
	  generateMoves<WHITE>(state, pos, action);
      }
    };				// AddEffectWithEffect

    template<class Action>
    template<Player P,Direction Dir,Ptype Type>
    inline
    void AddEffectWithEffect<Action>::generateSimpleMovesTo(const NumEffectState& state,Position from,Action& action){
      // promote済みなら利くがpromoteなしでは利かない
      // 動ければ利く
      // promote済みなら利かないがpromoteすると利かない
      // どちらでも利かない
      generateSimpleMovesToSub<P,Type>(state,from,action,Int2Type<PtypeDirectionTraits<Type,Dir>::moveType >());
    }
    template<class Action>
    template<Player P,Direction Dir,Ptype Type>
    inline
    void AddEffectWithEffect<Action>::generateCaptureMovesTo(const NumEffectState& state,Position from,Action& action){
      // promote済みなら利くがpromoteなしでは利かない
      // 動ければ利く
      // promote済みなら利かないがpromoteすると利かない
      // どちらでも利かない
      generateCaptureMovesToSub<P,Type>
	(state,from,action,
	 Int2Type<PtypeDirectionTraits<Type,Dir>::moveType >());
    }

  } // namespace move_generator
} // namespace osl
#endif /* _MOVE_GENERATER_ADD_EFFECT_WITH_EFFECT_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
#endif
