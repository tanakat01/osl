/* feature.h
 */
#ifndef _FEATURE_H
#define _FEATURE_H

#include "osl/rating/ratingEnv.h"
#include "osl/state/numEffectState.h"
#include <string>

// TODO いずれファイルに分割
#include "osl/eval/pieceEval.h"
#include "osl/effect_util/effectUtil.h"
#include "osl/checkmate/immediateCheckmate.h"
#include "osl/checkmate/checkmateIfCapture.h"
#include "osl/move_classifier/check_.h"
#include "osl/move_classifier/moveAdaptor.h"
#include "osl/effect_util/shadowEffect.h"
#include "osl/effect_util/additionalEffect.h"

namespace osl
{
  namespace rating
  {
    class Feature
    {
      std::string my_name;
    public:
      Feature(const std::string& name) : my_name(name)
      {
      }
      virtual ~Feature();
      virtual bool match(const NumEffectState& state, Move, const RatingEnv&) const =0;
      const std::string& name() const { return my_name; }
    };

    class TakeBack : public Feature
    {
    public:
      TakeBack() : Feature("TakeBack")
      {
      }
      bool match(const NumEffectState&, Move move, const RatingEnv& env) const
      {
	return env.history.hasLastMove() && move.to() == env.history.lastMove().to();
      }
    };

    class TakeBack2 : public Feature
    {
    public:
      TakeBack2() : Feature("TakeBack2")
      {
      }
      bool match(const NumEffectState&, Move move, const RatingEnv& env) const
      {
	return env.history.hasLastMove(2)
	  && move.to() == env.history.lastMove().to()
	  && move.to() == env.history.lastMove(2).to();
      }
    };

    class Capture : public Feature
    {
    public:
      enum { INF = 999999 };
    private:
      int first, last;
      static const std::string name(int first, int last);
    public:
      Capture(int f, int l) : Feature(name(f, l)), first(f), last(l) {}
      bool match(const NumEffectState& state, Move move, const RatingEnv&) const
      {
	int see = PieceEval::computeDiffAfterMoveForRP(state, move);
	see = see*100/128;
	return first <= see && see < last;
      }
    };

    class Check : public Feature
    {
      int property;
    public:
      Check(int p);
      static bool openLong(const NumEffectState& state, Move move) 
      {
	if (move.isDrop())
	  return false;
	return state.hasEffectByPtype<LANCE>(move.player(), move.from())
	  || state.hasEffectByPtype<BISHOP>(move.player(), move.from())
	  || state.hasEffectByPtype<ROOK>(move.player(), move.from());
      }
      bool match(const NumEffectState& state, Move move, const RatingEnv&) const
      {
	using namespace osl::move_classifier;
	if (property == 0 || property == 1) {
	  if (! (PlayerMoveAdaptor<osl::move_classifier::DirectCheck>::isMember(state, move)
		 && ! ConditionAdaptor<osl::move_classifier::OpenCheck>::isMember(state, move)))
	    return false;
	  return property == openLong(state, move);
	}
	if (property == 2)
	  return ! PlayerMoveAdaptor<osl::move_classifier::DirectCheck>::isMember(state, move)
	    && ConditionAdaptor<osl::move_classifier::OpenCheck>::isMember(state, move);
	return PlayerMoveAdaptor<osl::move_classifier::DirectCheck>::isMember(state, move)
	  && ConditionAdaptor<osl::move_classifier::OpenCheck>::isMember(state, move);
      }
      static const CArray<const char*,4> check_property;
    };

    class CheckmateIfCapture : public Feature
    {
    public:
      CheckmateIfCapture() : Feature("CheckmateCap") {}
      bool match(const NumEffectState& state, Move move, const RatingEnv&) const
      {
	return checkmate::CheckmateIfCapture::effectiveAttack
	  (const_cast<NumEffectState&>(state), move, 0); // XXX: evil cast
      }
    };

    class Threatmate : public Feature
    {
    public:
      Threatmate() : Feature("Threatmate") {}
      bool match(const NumEffectState& state, Move move, const RatingEnv&) const;
      struct Helper;
    };

    class SendOff : public Feature
    {
    public:
      SendOff() : Feature("SendOff") {}
      bool match(const NumEffectState& state, Move move, const RatingEnv& env) const
      {
	return env.sendoffs.isMember(move.to());
      }
    };

    struct CountEffect2
    {
      static const int Max = 2;
      int attack, defense;
      CountEffect2(int a, int d) : attack(a), defense(d)
      {
      }
      static std::pair<int,int> count(const NumEffectState& state, Position position) 
      {
	int attack = 0, defense = 0;
	if (position.isOnBoard()) {
	  assert(position.isOnBoard());
	  const Player turn = state.getTurn();
	  attack = std::min(Max, state.countEffect(turn, position));
	  defense = std::min(Max, state.countEffect(alt(turn), position));
	  if (attack && (attack < Max))
	    attack = std::min(Max, attack+AdditionalEffect::count2(state, position, turn));
	  if (defense && (defense < Max))
	    defense = std::min(Max, defense+AdditionalEffect::count2(state, position, alt(turn)));
	}
	return std::make_pair(attack, defense);
      }
      bool match(const NumEffectState& state, Position position) const
      {
	std::pair<int,int> ad = count(state, position);
	return attack == ad.first && defense == ad.second;
      }
      static std::string name(int attack, int defense);
      static int index(const NumEffectState& state, Position position) 
      {
	std::pair<int,int> ad = count(state, position);
	return ad.first*(Max+1)+ad.second;
      }
    };

    /** 移動元へのきき。attack defense は言葉の意味と逆で自分がattack */
    class FromEffect : public Feature, CountEffect2
    {
    public:
      FromEffect(int attack, int defense) 
	: Feature("FE"+CountEffect2::name(attack, defense)), CountEffect2(attack, defense) {}
      bool match(const NumEffectState& state, Move move, const RatingEnv&) const
      {
	return ! move.isDrop() && CountEffect2::match(state, move.from());
      }
    };

    class PtypeAttacked : public Feature
    {
      Ptype self, attack;
    public:
      PtypeAttacked(Ptype s, Ptype a) 
	: Feature(std::string(Ptype_Table.getCsaName(s))+"<"+Ptype_Table.getCsaName(a)), 
	  self(s), attack(a)
      {
      }
      bool match(const NumEffectState& state, Move move, const RatingEnv&) const
      {
	return move.oldPtype() == self
	  && ! move.isDrop()
	  && EffectUtil::cheapestPiece(alt(move.player()), state, move.from()).ptype()== attack;
      }
    };

    class ToSupported : public Feature
    {
    public:
      ToSupported() : Feature("ToSupported") {}
      bool match(const NumEffectState& state, Move move, const RatingEnv&) const
      {
	return state.hasEffectBy(move.player(), move.to());
      }
    };

    class ShadowEffect1 : public Feature
    {
    public:
      ShadowEffect1() : Feature("ShadowEffect1") {}
      bool match(const NumEffectState& state, Move move, const RatingEnv&) const
      {
	return ShadowEffect::count2(state, move.to(), move.player()) == 1;
      }
    };

    class ShadowEffect2 : public Feature
    {
    public:
      ShadowEffect2() : Feature("ShadowEffect2") {}
      bool match(const NumEffectState& state, Move move, const RatingEnv&) const
      {
	return ShadowEffect::count2(state, move.to(), move.player()) == 2;
      }
    };

    class Block : public Feature
    {
      int property;
    public:
      Block(int p) : Feature((p == 0 ? "Block" : (p == 1 ? "BlockSelf" : "BlockBoth"))), property(p) {}
      bool match(const NumEffectState& state, Move move, const RatingEnv&) const
      {
	const bool block = state.hasEffectByPtype<LANCE>(alt(move.player()), move.to())
	  || state.hasEffectByPtype<BISHOP>(alt(move.player()), move.to())
	  || state.hasEffectByPtype<ROOK>(alt(move.player()), move.to());
	const bool block_self = state.hasEffectByPtype<LANCE>(move.player(), move.to())
	  || state.hasEffectByPtype<BISHOP>(move.player(), move.to())
	  || state.hasEffectByPtype<ROOK>(move.player(), move.to());
	if (property == 0)
	  return block && !block_self;
	if (property == 1)
	  return !block && block_self;
	return block && block_self;
      }
    };

    // { none, tate, naname, both }
    struct CountOpen
    {
      static int index(const NumEffectState& state, Player player, Position from) 
      {
	if (from.isPieceStand())
	  return -1;
	const bool vertical = state.hasEffectByPtype<LANCE>(player, from)
	  || state.hasEffectByPtype<ROOK>(player, from);
	const bool diagonal = state.hasEffectByPtype<BISHOP>(player, from);
	return diagonal*2+vertical;
      }
    };
    // { none, tate, naname, both } * { none, tate, naname, both }
    class Open : public Feature
    {
      int property;
    public:
      Open(int p) : Feature(name(p)), property(p) {}
      static int index(const NumEffectState& state, Move move)
      {
	if (move.isDrop())
	  return -1;
	return CountOpen::index(state, move.player(), move.from())*4
	  + CountOpen::index(state, alt(move.player()), move.from());
      }
      bool match(const NumEffectState& state, Move move, const RatingEnv&) const
      {
	return index(state, move) == property;
      }
      static const std::string name(int property);
    };

    class ContinueCapture : public Feature
    {
    public:
      ContinueCapture() : Feature("Cont.Capture") {}
      bool match(const NumEffectState& state, Move move, const RatingEnv& env) const
      {
	return env.history.hasLastMove(2) && env.history.lastMove(2).to() == move.from();
      }
    };

    class AttackPin : public Feature
    {
      bool attack;
    public:
      AttackPin(bool a) : Feature(a ? "PinAttack" : "PinDefense") {}
      bool match(const NumEffectState& state, Move move, const RatingEnv& env) const
      {
	if (isMajor(move.ptype()))
	  return false;
	PieceMask pins = (attack ? env.op_pin : env.my_pin);
	while (pins.any()) {
	  const Piece p = state.getPieceOf(pins.takeOneBit());
	  if (state.hasEffectFromTo(move.ptypeO(), move.to(), p.position()))
	    return true;
	}
	return false;
      }
    };

    class Karanari : public Feature
    {
    public:
      Karanari() : Feature("Karanari") {}
      bool match(const NumEffectState& state, Move move, const RatingEnv&) const
      {
	return move.isPromote() && move.capturePtype() == PTYPE_EMPTY
	  && isMajorBasic(move.oldPtype()) && move.from().canPromote(move.player())
	  && move.to().canPromote(move.player());
      }
    };

    class RookDefense : public Feature
    {
    public:
      RookDefense() : Feature("RookDefense") 
      {
      }
      bool match(const NumEffectState& state, Move move, const RatingEnv&) const
      {
	if (move.isDrop())
	  return false;
	Piece rook1 = state.getPieceOf(PtypeTraits<ROOK>::indexMin);
	Piece rook2 = state.getPieceOf(PtypeTraits<ROOK>::indexMin + 1);
	if (move.from() == rook2.position()) 
	  std::swap(rook1, rook2);
	if (move.from() != rook1.position() 
	    || rook2.position().isPieceStand()
	    || rook2.owner() == move.player()
	    || rook2.position().x() != move.to().x())
	  return false;
	return (move.to().y() - rook2.position().y())*playerToMul(move.player()) > 0;
      }
    };

    class BadLance : public Feature
    {
    public:
      BadLance() : Feature("BadLance") 
      {
      }
      bool match(const NumEffectState& state, Move move, const RatingEnv&) const
      {
	if (! (move.isDrop() && move.ptype() == LANCE))
	  return false;
	const Position front = Board_Table.nextPosition(move.player(), move.to(), U);
	return state.hasEffectBy(alt(move.player()), front)
	  && state.hasPieceOnStand(alt(move.player()), PAWN)
	  && !state.isPawnMaskSet(alt(move.player()), front.x());
      }
    };

    struct DropPtype
    {
      Ptype ptype;
      bool drop;
      DropPtype(Ptype p, bool d) : ptype(p), drop(d)
      {
      }
      bool match(Move m) const
      {
	return (m.ptype() == ptype) && (m.isDrop() == drop);
      }
      static std::string name(Ptype ptype, bool drop) 
      {
	return std::string(Ptype_Table.getCsaName(ptype)) + (drop ? "d" : "m");
      }
      enum { UNIT = PTYPE_MAX+1-PTYPE_PIECE_MIN + (PTYPE_MAX+1 - (PTYPE_BASIC_MIN+1)) };
      static int index(Move move) 
      {
	const Ptype ptype = move.ptype();
	int index;
	if (! isBasic(ptype) || ptype == KING)
	  index = ptype - PTYPE_PIECE_MIN;
	else
	  index = (PTYPE_BASIC_MIN+1-PTYPE_PIECE_MIN) + (ptype - (PTYPE_BASIC_MIN+1))*2 + move.isDrop();
	return index;
      }
    };

    class RelativeKingX : public Feature, DropPtype
    {
      int x;
      bool attack;
    public:
      static const std::string name(int x, bool /*attack*/);
      RelativeKingX(int ix, bool a, Ptype ptype, bool drop) 
	: Feature(name(ix,a)+DropPtype::name(ptype, drop)), DropPtype(ptype, drop), x(ix), attack(a) {}
      static int makeX(bool attack, const NumEffectState& state, Move move) 
      {
	const Position king = state.getKingPosition(attack ? alt(move.player()) : move.player());
	return abs(move.to().x() - king.x());
      }
      bool match(const NumEffectState& state, Move move, const RatingEnv&) const
      {
	if (! DropPtype::match(move))
	  return false;
	return makeX(attack, state, move) == x;
      }
    };

    class RelativeKingY : public Feature, DropPtype
    {
      int y;
      bool attack;
    public:
      static const std::string name(int y, bool /*attack*/);
      RelativeKingY(int iy, bool a, Ptype ptype, bool drop) 
	: Feature(name(iy,a)+DropPtype::name(ptype, drop)), DropPtype(ptype, drop), y(iy), attack(a) {}
      static int makeY(bool attack, const NumEffectState& state, Move move)
      {
	const Position king = state.getKingPosition(attack ? alt(move.player()) : move.player());
	int diff = move.to().y() - king.y();
	if (move.player() == WHITE)
	  diff = -diff;
	return diff;
      }
      bool match(const NumEffectState& state, Move move, const RatingEnv&) const
      {
	if (! DropPtype::match(move))
	  return false;
	return makeY(attack, state, move) == y;
      }
    };

    class PositionX : public Feature, DropPtype
    {
      int x;
      static const std::string name(int x);
    public:
      PositionX(int ix, Ptype ptype, bool drop) 
	: Feature(name(ix)+DropPtype::name(ptype, drop)), DropPtype(ptype, drop), x(ix) {}
      static int makeX(Move move)
      {
	int mx = move.to().x();
	if (mx > 5)
	  mx = 10-mx;
	return mx;
      }
      bool match(const NumEffectState& state, Move move, const RatingEnv&) const
      {
	if (! DropPtype::match(move))
	  return false;
	return x == makeX(move);
      }
    };

    class PositionY : public Feature, DropPtype
    {
      int y;
      static const std::string name(int y);
    public:
      PositionY(int iy, Ptype ptype, bool drop) 
	: Feature(name(iy)+DropPtype::name(ptype, drop)), DropPtype(ptype, drop), y(iy) {}
      static int makeY(Move move) 
      {
	int my = move.to().y();
	if (move.player() == WHITE)
	  my = 10 - my;
	return my;
      }
      bool match(const NumEffectState& state, Move move, const RatingEnv&) const
      {
	if (! DropPtype::match(move))
	  return false;
	return y == makeY(move);
      }
    };

    class Pattern : public Feature, CountEffect2
    {
      Direction direction;
      Ptype self, target;
      bool same;
      static const std::string name(Direction d, Ptype self, Ptype target, bool same);
    public:
      Pattern(Direction d, Ptype s, Ptype t, bool ss, int attack, int defense) 
	: Feature(name(d, s, t, ss)+CountEffect2::name(attack, defense)), CountEffect2(attack, defense),
	  direction(d), self(s), target(t), same(ss)
      {
      }
      bool match(const NumEffectState& state, Move move, const RatingEnv&) const
      {
	if (move.ptype() != self)
	  return false;
	const Position position = Board_Table.nextPosition(move.player(), move.to(), direction);
	const Piece p = (position == move.from()) ? Piece::EMPTY() : state.getPieceAt(position);
	if (p.ptype() != target)
	  return false;
	if (! CountEffect2::match(state, position))
	  return false;
	if (!isPiece(target))
	  return true;
	return same == (p.owner() == move.player());
      }
    };

    typedef std::pair<Piece,Position> PiecePosition;
    struct LongTarget : CountEffect2
    {
      Ptype target;
      bool promotable, same;
      LongTarget(Ptype t, bool p, bool s, int attack, int defense)
	: CountEffect2(attack, defense), target(t), promotable(p), same(s)
      {
      }
      static bool isPromotable(Move move, Position position) 
      {
	assert(position.isOnBoard());
	return position.canPromote(move.player()) || (! move.isDrop() && move.to().canPromote(move.player()));
      }
      bool match(const NumEffectState& state, Move move, PiecePosition p) const
      {
	if (p.first.ptype() != target)
	  return false;
	if (target == PTYPE_EDGE)
	  return true;
	if (isPromotable(move, p.second) != promotable)
	  return false;
	if (! CountEffect2::match(state, p.second))
	  return false;
	if (! p.first.isPiece())
	  return true;
	return same == (p.first.owner() == move.player());
      }
      const std::string name() const;
    };

    struct LongTarget2
    {
      Ptype target;
      bool same;
      LongTarget2(Ptype t, bool s) : target(t), same(s)
      {
      }
      bool match(const NumEffectState& state, Move move, Piece p) const
      {
	if (p.ptype() != target)
	  return false;
	assert(! p.isEmpty());
	if (! isPiece(target))
	  return true;
	return same == (p.owner() == move.player());
      }
      const std::string name() const;
    };

    class PatternLong : public Feature
    {
      Direction direction;
      Ptype self;
      LongTarget target;
      static const std::string name(Direction d, Ptype self);
    public:
      PatternLong(Direction d, Ptype s, LongTarget t);
      /**
       * direction方向に空白を進み、駒を探す
       * - 駒を発見 -> その駒
       * - 盤の外
       * -- その手前が空白 -> その空白
       * -- その手前がスタート地点 -> PTYPE_EDGE
       */
      static const PiecePosition nextPieceOrEnd(const SimpleState& state, Position start, Player player, Direction direction) ;
      static const PiecePosition find(const NumEffectState& state, Move move, Direction direction);
      bool match(const NumEffectState& state, Move move, const RatingEnv&) const
      {
	if (move.ptype() != self)
	  return false;
	PiecePosition pp = find(state, move, direction);
	return target.match(state, move, pp);
      }
    };

    class PatternLong2 : public Feature
    {
      Direction direction;
      Ptype self;
      LongTarget2 target2;
      static const std::string name(Direction d, Ptype self);
    public:
      PatternLong2(Direction d, Ptype s, LongTarget2 t2);
      static const Piece find(const NumEffectState& state, Move move, Direction direction) 
      {
	Piece p = state.nextPiece(move.to(), Board_Table.getOffset(move.player(), direction));
	if (p.isPiece() && p.position() == move.from())
	  p = state.nextPiece(move.to(), Board_Table.getOffset(move.player(), direction));
	return p;
      }
      bool match(const NumEffectState& state, Move move, const RatingEnv&) const
      {
	if (move.ptype() != self)
	  return false;
	const Piece p = find(state, move, direction);
	return target2.match(state, move, p);
      }
    };

    class BigramAttack : public Feature
    {
      int property;
      bool same, focus_x;
    public:
      static const std::string name(int x1, int y1, int x2, int y2, int king_index, bool s, bool f);
      BigramAttack(int x1, int y1, int x2, int y2, int king_index, bool s, bool f) 
	: Feature(name(x1,y1,x2,y2,king_index,s,f)), property((((x1+2)*5+y1+2)*25 + (x2+2)*5+y2+2)*5 + king_index), same(s), focus_x(f)
      {
      }
      // [0,4]
      static int indexKing(Player attack, Position king, bool focus_x)
      {
	int x = focus_x ? king.x() : king.y();
	if (! focus_x && attack == WHITE)
	  x = 10 - x;
	if (x <= 3)
	  return x-1;
	if (x >= 7)
	  return x-5;
	return 2;
      }
      static int indexOfMove(Position king, Move move)
      {
	int x_diff = move.to().x() - king.x();
	if (abs(x_diff) > 2)
	  return -1;
	x_diff += 2;
	assert(x_diff >= 0 && x_diff <= 4);
	int y_diff = move.to().y() - king.y();
	if (abs(y_diff) > 2)
	  return -1;
	if (move.player() == WHITE)
	  y_diff = -y_diff;
	y_diff += 2;
	assert(y_diff >= 0 && y_diff <= 4);
	return x_diff * 5 + y_diff;
      }
      static int index(const NumEffectState& state, Move move, const RatingEnv& env, bool same, bool focus_x) 
      {
	if (! env.history.hasLastMove(same+1))
	  return -1;
	const Move prev = env.history.lastMove(same+1);
	if (! prev.isNormal())
	  return -1;
	const Position king = state.getKingPosition(alt(state.getTurn()));
	const int index1 = indexOfMove(king, prev);
	if (index1 < 0)
	  return -1;
	const int index2 = indexOfMove(king, move);
	if (index2 < 0)
	  return -1;
	return (index1 * 25 + index2) * 5 + indexKing(move.player(), king, focus_x);
      }
      bool match(const NumEffectState& state, Move move, const RatingEnv& env) const
      {
	int index = this->index(state, move, env, same, focus_x);
	return index == property;
      }
    };
  }
}


#endif /* _FEATURE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
