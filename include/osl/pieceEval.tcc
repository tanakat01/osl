/* pieceEval.tcc
 */
#ifndef _PIECEEVAL_TCC
#define _PIECEEVAL_TCC
#include "osl/effect_action/storePtypeOPosition.h"
#include "osl/move_classifier/kingOpenMove.h"
#include "osl/ptype.h"
#include "osl/pieceEval.h"
#include "osl/pieceVector.h"
#include "osl/applyMove.h"
namespace osl 
{
  /**
   * 安全な指手を選ぶ.
   * 単純な素抜きは考慮するが正確ではない
   * @param P 指手を指すプレイヤ
   */
  template <Player P>
  struct SelectSafePieces
  {
    template <class State>
    static void select(const State& state, Position target,
		       const PtypeOPositionVector& src,
		       PtypeOPositionVector& out)
    {
      for (size_t i=0; i<src.size(); ++i)
      {
	assert(P == getOwner(src[i].first));
	const Ptype ptype = getPtype(src[i].first);
	const Position from = src[i].second;
	if ((ptype == KING)	// 王は無条件でいれておく
	    || (! move_classifier::KingOpenMove<P>::
		isMember(state,ptype,from,target)))
	{
	  out.push_back(src[i]);
	}
      }
    }
    /**
     * @param exceptFor ここからの利きは除外
     */
    template <class State>
    static void select(const State& state, Position target,
		       const PtypeOPositionVector& src,
		       PtypeOPositionVector& out, Position exceptFor)
    {
      for (size_t i=0; i<src.size(); ++i)
      {
	assert(P == getOwner(src[i].first));
	const Ptype ptype = getPtype(src[i].first);
	const Position from = src[i].second;
	if ((ptype == KING)	// 王は無条件でいれておく
	    || (! move_classifier::KingOpenMove<P>::
		isMember(state,ptype,from,target,exceptFor)))
	{
	  out.push_back(src[i]);
	}
      }
    }
  };
  
  struct TakeBackValue
  {
    /** effectTo に利きのある駒を全て集める */
    template <class State, Player P>
    static void findEffectPieces(const State& state, Position effectTo,
				 PtypeOPositionVector& myPieces, 
				 PtypeOPositionVector& oppPieces)
    {
      typedef effect_action::StorePtypeOPosition store_t;
      store_t oppPiecesStore(&oppPieces, effectTo);
      state.template forEachEffect<PlayerTraits<P>::opponent,store_t>
	(effectTo, oppPiecesStore);
      if (! oppPieces.empty())
      {
	store_t myPiecesStore(&myPieces, effectTo);
	state.template forEachEffect<P,store_t>(effectTo, myPiecesStore);
      }
    }
    /** move 後に getTo(move) に利きのある駒を全て集める */
    template <class State, Player P>
    static void findEffectPiecesAfterMove(const State& state, Move move, 
					  PtypeOPositionVector& myPieces, 
					  PtypeOPositionVector& oppPieces)
    {
      using namespace effect_action;
      
      const Position from=getFrom(move);
      const Position to=getTo(move);
      const Player Opponent = PlayerTraits<P>::opponent;
      StorePtypeOPosition myPiecesStore(&myPieces, to);
      StorePtypeOPosition oppPiecesStore(&oppPieces, to);
      {
	// moveの結果目的のマスの利きが変わるのを調節
	/** この部分は effectの種類によっては高速に求まるかもしれない */
	/** offsetからshortを求める */
	/** knight moveは0にしたいが，directionTableには対応するものはない */
	Offset shortOffset=directionTable.getShortOffsetNotKnight(positionDiff(to,from));
	// knightの場合は変わらない
	if (shortOffset!=OFFSET_ZERO){
	  Piece p;
	  for (Position pos=from-shortOffset;isEmpty(p=state.getPieceAt(pos));
	       pos-=shortOffset)
	    ;
	  if (isOnBoardByOwner<P>(p)){
	    // 利きあり
	    const int moveMask=ptypeTable.getMoveMask(getPtype(p));
	    Direction dir=directionTable.getLongDirection<P>(positionDiff(to,from));
	    if ((moveMask&dirToMask(dir))!=0){
	      myPiecesStore.store(p);
	    }
	  }
	  else if (isOnBoardByOwner<Opponent>(p)){
	    // 利きあり
	    const int moveMask=ptypeTable.getMoveMask(getPtype(p));
	    Direction dir=directionTable.getLongDirection<P>(positionDiff(from,to));
	    if ((moveMask&dirToMask(dir))!=0){
	      oppPiecesStore.store(p);
	    }
	  }
	}
      }
      state.template forEachEffect<PlayerTraits<P>::opponent,StorePtypeOPosition>
	(to, oppPiecesStore);
      if (! oppPieces.empty())
      {
	const Piece movePiece=state.getPieceAt(from);
	state.template forEachEffectNotBy<P,StorePtypeOPosition>
	  (to, movePiece,myPiecesStore);
      }
    }
    
    /**
     * PtypeOPositionVector をもとに取り返し値を計算する
     * 
     * FIXME: 利きを延ばすコードを入れる前に PtypeOPositionVector を 
     * PtypeO,Position のベクタに変更する必要がある． 
     * computeDiffAfterMoveMulti などで駒を動かさずに，
     * move 後の取り合いを考えている時に，getPosition(piece) が必ずしも
     * 取り合いのためのposition ではないため．
     *
     * @param P alt(P) からの取り返し
     * @param target ここに関する取り返し
     * @param ptypeo target にあると想定される駒
     */
    template <Player P>
    static int computeValue(Position target, PtypeO ptypeO, 
			    const PtypeOPositionVector& myPieces, 
			    const PtypeOPositionVector& oppPieces)
    {
      int val = 0;
      CArray<int,PIECE_SIZE> vals;
      const Player Opponent = PlayerTraits<P>::opponent;
      size_t i;
      for (i=0;i<oppPieces.size();i++)
      {
	vals[i*2]=val;
	// opponentMove
	val+=ptypeEvalTable.getCaptureVal(ptypeO);
	{
	  ptypeO = oppPieces[i].first;
	  const bool promotable = canPromote(ptypeO) 
	    && (canPromotePosition<Opponent>(target) 
		|| canPromotePosition<Opponent>(oppPieces[i].second));
	  if (promotable)
	  {
	    ptypeO=promote(ptypeO);
	    val+=ptypeEvalTable.getPromoteVal(ptypeO);
	  }
	}
	vals[i*2+1]=val;
	// myMove
	if (i>=myPieces.size()){
	  break;
	}
	val+=ptypeEvalTable.getCaptureVal(ptypeO);
	{
	  ptypeO=myPieces[i].first;
	  const bool promotable = canPromote(ptypeO) 
	    && (canPromotePosition<P>(target) 
		|| canPromotePosition<P>(myPieces[i].second));
	  if (promotable)
	  {
	    ptypeO=promote(ptypeO);
	    val+=ptypeEvalTable.getPromoteVal(ptypeO);
	  }
	}
      }
      for (int j=i-1;j>=0;j--)
      {
	val=EvalTraits<P>::max(val,vals[j*2+1]);
	val=EvalTraits<Opponent>::max(val,vals[j*2]);
      }
      return val;
    }
  };

  /** P が PTYPE の駒を取った時の値 */
  template <Ptype PTYPE> inline int captureVal(Player P)
  {
    // unpromote(PTYPE) を定数で求められれば即値に出来る
    return ptypeEvalTable.getCaptureVal(newPtypeO(alt(P),PTYPE));
  }
} // namespace osl

template<class State, osl::Player P>
int osl::PieceEval::
computeDiffAfterTakeBackLimited(const State& state, Position focus)
{
  const Piece target = state.getPieceOnBoard(focus);
  assert(isPiece(target));
  assert(P == getOwner(target));

  PtypeOPositionVector myPieces,oppPieces;
  TakeBackValue::findEffectPieces<State,P>(state, focus, 
					   myPieces, oppPieces);

  if (oppPieces.empty())
    return 0;

  PtypeOPositionVector mySafePieces, oppSafePieces;
  SelectSafePieces<P>::
    select(state, focus, myPieces, mySafePieces);
  SelectSafePieces<PlayerTraits<P>::opponent>::
    select(state, focus, oppPieces, oppSafePieces);
  
  mySafePieces.sort();
  oppSafePieces.sort();

  return TakeBackValue::computeValue<P>(focus, getPtypeO(target), 
					mySafePieces, oppSafePieces);
}

template<class State, osl::Player P>
int osl::PieceEval::
computeDiffAfterMove(const State& state, Move move)
{
  assert(P == state.getTurn());
  assert(state.isAlmostValidMove(move));

  /** getTo(move) に利きのある駒を集める */
  PtypeOPositionVector myPieces,oppPieces;
  /**
   * moveの結果, 延びる効きがあるか
   */ 
  const Position from=getFrom(move);
  const Position to=getTo(move);
  int val=0; 
  /**
   * 現状で自分を除くすべての駒
   */
  if (isOffBoard(from)) // drop moveは簡単
  {
    TakeBackValue::findEffectPieces<State,P>(state, to, 
					     myPieces, oppPieces);
  }
  else
  {
    val+=diffWithMove(state,move);
    TakeBackValue::
      findEffectPiecesAfterMove<State,P>(state, move, myPieces, oppPieces);
  }

  if (oppPieces.empty())
    return val;

  PtypeOPositionVector mySafePieces, oppSafePieces;
  if (isOffBoard(from))
  {
    SelectSafePieces<P>::
      select(state, to, myPieces, mySafePieces);
    SelectSafePieces<PlayerTraits<P>::opponent>::
      select(state, to, oppPieces, oppSafePieces);
  }
  else
  {
    SelectSafePieces<P>::
      select(state, to, myPieces, mySafePieces, from);
    SelectSafePieces<PlayerTraits<P>::opponent>::
      select(state, to, oppPieces, oppSafePieces, from);
  }
  
  mySafePieces.sort();
  oppSafePieces.sort();

  return val + TakeBackValue::
    computeValue<P>(to, getPtypeO(move), mySafePieces, oppSafePieces);
}

namespace osl
{
  /**
   * ある指手後の取り返し値を評価する
   * P の駒を探してそこでの取り合いが
   * alt(P) の視点で良い手なら result を更新する．
   */
  template <class State,Player P>
  struct UpdateTakeBackAfterMove
  {
    const State& state;
    int& bestValue;
    const Position moveTo, moveFrom;
    const Piece captured;
    const PtypeO movedType;
    UpdateTakeBackAfterMove(const State& s, Move m, int &v) 
      : state(s), bestValue(v), moveTo(getTo(m)), moveFrom(getFrom(m)),
	captured(s.getPieceAt(moveTo)), movedType(getPtypeO(m))
    {
    }
    void operator()(Piece targetPiece)
    {
      using namespace effect_action;
      
      if (getPosition(targetPiece) == moveFrom)	// 既に動いた後
	return;
      const Position target = getPosition(targetPiece);
      PtypeOPositionVector myPieces, oppPieces;
      StorePtypeOPosition myPiecesStore(&myPieces, target), 
	oppPiecesStore(&oppPieces, target);

      if (isPiece(captured))
	state.template forEachEffectNotBy<PlayerTraits<P>::opponent,StorePtypeOPosition>
	  (target, captured, oppPiecesStore);
      else
	state.template forEachEffect<PlayerTraits<P>::opponent,StorePtypeOPosition>
	  (target, oppPiecesStore);

      if (oppPieces.empty())
	return;

      if (isOffBoard(moveFrom))
	state.template forEachEffect<P,StorePtypeOPosition>
	  (target, myPiecesStore);
      else
	state.template forEachEffectNotBy<P,StorePtypeOPosition>
	  (target, state.getPieceAt(moveFrom), myPiecesStore);

      if (state.hasEffectFromTo(movedType, moveTo, target))
      {
	myPieces.push_back(std::make_pair(movedType, moveTo));
      }
      // CAVEAT: この辺動いた後だと，素抜きの計算を変更する必要がある
      PtypeOPositionVector mySafePieces, oppSafePieces;
      SelectSafePieces<P>::
	select(state, target, myPieces, mySafePieces);
      SelectSafePieces<PlayerTraits<P>::opponent>::
	select(state, target, oppPieces, oppSafePieces);
  
      mySafePieces.sort();
      oppSafePieces.sort();

      const int cur
	= TakeBackValue::computeValue<P>
	(target, getPtypeO(targetPiece), mySafePieces, oppSafePieces);

      if (EvalTraits<PlayerTraits<P>::opponent>::betterThan(cur, bestValue))
	bestValue = cur;
    }
  };
} // namespace osl

template<class State, osl::Player P>
int osl::PieceEval::computeDiffAfterMoveMulti(const State& state,Move move)
{
  assert(P == state.getTurn());
  assert(P == getPlayer(move));
  assert(state.isAlmostValidMove(move));

  const Player Opp = PlayerTraits<P>::opponent;
  int bestValue = computeDiffAfterMove<State,P>(state, move);
  // computeDiffAfterMove と2回呼んでいて無駄だがコードの重複は避ける
  const int directDiff = diffWithMove(state,move);
  bestValue -= directDiff;
  
  // この辺の if 分は動く駒の promotion がからむと正確でない
  if (EvalTraits<Opp>::notLessThan(bestValue, captureVal<PROOK>(Opp)))
    return bestValue+directDiff;
  typedef UpdateTakeBackAfterMove<State,P> updator_t;
  updator_t updator(state, move, bestValue);
  state.template forEachOnBoard<P,ROOK,updator_t>(updator);
  if (EvalTraits<Opp>::notLessThan(bestValue, captureVal<PBISHOP>(Opp)))
    return bestValue+directDiff;
  state.template forEachOnBoard<P,BISHOP,updator_t>(updator);
  if (EvalTraits<Opp>::notLessThan(bestValue, captureVal<GOLD>(Opp)))
    return bestValue+directDiff;
  state.template forEachOnBoard<P,GOLD,updator_t>(updator);
  // 成った駒は金と同じ価値 だが どうせいい加減なので枝刈優先
  if (EvalTraits<Opp>::notLessThan(bestValue, captureVal<SILVER>(Opp)))
    return bestValue+directDiff;
  state.template forEachOnBoard<P,SILVER,updator_t>(updator);
  if (EvalTraits<Opp>::notLessThan(bestValue, captureVal<KNIGHT>(Opp)))
    return bestValue+directDiff;
  state.template forEachOnBoard<P,KNIGHT,updator_t>(updator);
  if (EvalTraits<Opp>::notLessThan(bestValue, captureVal<LANCE>(Opp)))
    return bestValue+directDiff;
  state.template forEachOnBoard<P,LANCE,updator_t>(updator);
  if (EvalTraits<Opp>::notLessThan(bestValue, captureVal<PAWN>(Opp)))
    return bestValue+directDiff;
  state.template forEachOnBoard<P,PAWN,updator_t>(updator);
  return bestValue+directDiff;
}

namespace osl
{
  /**
   * P の駒を探してそこでの取り合いが
   * alt(P) の視点で良い手なら result を更新する．
   */
  template <class State,Player P>
  struct UpdateTakeBack
  {
    const State& state;
    int& bestValue;
    UpdateTakeBack(const State& s, int &v) 
      : state(s), bestValue(v)
    {
    }
    void operator()(Piece target)
    {
      const int cur = PieceEval::
	computeDiffAfterTakeBackLimited<State,P>(state, getPosition(target));

      if (EvalTraits<PlayerTraits<P>::opponent>::betterThan(cur, bestValue))
	bestValue = cur;
    }
  };
} // namespace osl

template<class State, osl::Player P>
int osl::PieceEval::computeDiffAfterTakeBackMulti(const State& state)
{
  const Player Opp = PlayerTraits<P>::opponent;
  int bestValue = 0;
  
  // この辺の if 分は動く駒の promotion がからむと正確でない
  if (EvalTraits<Opp>::notLessThan(bestValue, captureVal<PROOK>(Opp)))
    return bestValue;
  typedef UpdateTakeBack<State,P> updator_t;
  updator_t updator(state, bestValue);
  state.template forEachOnBoard<P,ROOK,updator_t>(updator);
  if (EvalTraits<Opp>::notLessThan(bestValue, captureVal<PBISHOP>(Opp)))
    return bestValue;
  state.template forEachOnBoard<P,BISHOP,updator_t>(updator);
  if (EvalTraits<Opp>::notLessThan(bestValue, captureVal<GOLD>(Opp)))
    return bestValue;
  state.template forEachOnBoard<P,GOLD,updator_t>(updator);
  // 成った駒は金と同じ価値 だが どうせいい加減なので枝刈優先
  if (EvalTraits<Opp>::notLessThan(bestValue, captureVal<SILVER>(Opp)))
    return bestValue;
  state.template forEachOnBoard<P,SILVER,updator_t>(updator);
  if (EvalTraits<Opp>::notLessThan(bestValue, captureVal<KNIGHT>(Opp)))
    return bestValue;
  state.template forEachOnBoard<P,KNIGHT,updator_t>(updator);
  if (EvalTraits<Opp>::notLessThan(bestValue, captureVal<LANCE>(Opp)))
    return bestValue;
  state.template forEachOnBoard<P,LANCE,updator_t>(updator);
  if (EvalTraits<Opp>::notLessThan(bestValue, captureVal<PAWN>(Opp)))
    return bestValue;
  state.template forEachOnBoard<P,PAWN,updator_t>(updator);
  return bestValue;
}

#endif /* _PIECEEVAL_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
