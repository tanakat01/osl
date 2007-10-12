/* group.h
 */
#ifndef _GROUP_H
#define _GROUP_H

#include "osl/rating/feature.h"
#include "osl/rating/range.h"
#include "osl/stl/vector.h"
#include <boost/ptr_container/ptr_vector.hpp>

namespace osl
{
  namespace rating
  {
    /** mutually exclusive set of features */
    struct Group : public boost::ptr_vector<Feature> 
    {
      std::string group_name;
  
      Group(const std::string& name) : group_name(name) {}
      Group(Feature *f) : group_name(f->name()) { push_back(f); }
      virtual ~Group();
      virtual void show(std::ostream&, int name_width, const range_t& range, 
			const vector<double>& weights) const;

      /** @return -1 if not found */
      virtual int findMatch(const NumEffectState& state, Move m, const RatingEnv& env) const;
      void showMinMax(std::ostream& os, int name_width, const range_t& range, 
		      const vector<double>& weights) const;
      void showAll(std::ostream& os, int name_width, const range_t& range, 
		   const vector<double>& weights) const;
      void showTopN(std::ostream& os, int name_width, const range_t& range, 
		    const vector<double>& weights, int n) const;
      void saveResult(const std::string& directory, const range_t& range, 
		      const vector<double>& weights) const;
      bool load(const std::string& directory, const range_t& range, 
		vector<double>& weights) const;
    };

    struct TakeBackGroup : public Group
    {
      TakeBackGroup() : Group("TakeBack")
      {
	push_back(new TakeBack());
	push_back(new TakeBack2());
      }
      void show(std::ostream& os, int name_width, const range_t& range, 
		const vector<double>& weights) const
      {
	showAll(os, name_width, range, weights);
      }
      int findMatch(const NumEffectState& state, Move move, const RatingEnv& env) const
      {
	const Position to = move.to();
	if (! env.history.hasLastMove() || env.history.lastMove().to() != to)
	  return -1;
	if (! env.history.hasLastMove(2) || env.history.lastMove(2).to() != to)
	  return 0;
	return 1;
      }
    };

    struct CaptureGroup : public Group
    {
      vector<int> see_range;
      CaptureGroup();
      void show(std::ostream& os, int name_width, const range_t& range, 
		const vector<double>& weights) const
      {
	showAll(os, name_width, range, weights);
      }
      int findMatch(const NumEffectState& state, Move move, const RatingEnv& env) const
      {
	int see = PieceEval::computeDiffAfterMoveForRP(state, move);
	see = see*100/128;
	for (size_t i=0; i<see_range.size()-1; ++i) {
	  if (see < see_range[i+1]) {
	    assert((*this)[i].match(state, move, env));
	    return i;
	  }
	}
	assert(0);
	abort();
      }
    };

    struct CheckGroup : public Group
    {
      CheckGroup() : Group("Check")
      {
	for (int i=0; i<4; ++i)
	  push_back(new Check(i));
      }
      void show(std::ostream& os, int name_width, const range_t& range, 
		const vector<double>& weights) const
      {
	showAll(os, name_width, range, weights);
      }
      int findMatch(const NumEffectState& state, Move move, const RatingEnv& env) const
      {
	using namespace osl::move_classifier;
	const bool direct = PlayerMoveAdaptor<osl::move_classifier::DirectCheck>::isMember(state, move);
	const bool open = ConditionAdaptor<osl::move_classifier::OpenCheck>::isMember(state, move);
	int index = -1;
	if (direct && !open)
	  index = Check::openLong(state, move);
	else if (open)
	  index = direct + 2;
	if (index >= 0)
	  assert((*this)[index].match(state, move, env));
	return index;
      }
    };

    struct FromEffectGroup : public Group
    {
      FromEffectGroup() : Group("FromEffect")
      {
	for (int a=0; a<3; ++a)
	  for (int d=0; d<3; ++d)
	    push_back(new FromEffect(a, d));
      }
      void show(std::ostream& os, int name_width, const range_t& range, 
		const vector<double>& weights) const
      {
	showAll(os, name_width, range, weights);
      }
      int findMatch(const NumEffectState& state, Move move, const RatingEnv& env) const
      {
	if (move.isDrop())
	  return -1;
	const int index = CountEffect2::index(state, move.from());
	assert((*this)[index].match(state, move, env));
	return index;    
      }
    };

    struct PtypeAttackedGroup : public Group
    {
      PtypeAttackedGroup() : Group("PtypeAttacked")
      {
	for (int s=PTYPE_PIECE_MIN; s<=PTYPE_MAX; ++s) {
	  for (int a=PTYPE_MIN; a<=PTYPE_MAX; ++a) {
	    push_back(new PtypeAttacked(static_cast<Ptype>(s), static_cast<Ptype>(a)));
	  }
	}
      }
      void show(std::ostream& os, int name_width, const range_t& range, 
		const vector<double>& weights) const
      {
	showTopN(os, name_width, range, weights, 3);
      }
      int findMatch(const NumEffectState& state, Move move, const RatingEnv& env) const
      {
	if (move.isDrop())
	  return -1;
	const Ptype self = move.oldPtype();
	const Ptype attack = EffectUtil::cheapestPiece(alt(move.player()), state, move.from()).ptype();
	const int index = (self-PTYPE_PIECE_MIN)*(PTYPE_MAX+1-PTYPE_MIN)+attack;
	assert((*this)[index].match(state, move, env));
	return index;    
      }
    };

    struct ShadowEffectGroup : public Group
    {
      ShadowEffectGroup() : Group("ShadowEffect")
      {
	push_back(new ShadowEffect1());
	push_back(new ShadowEffect2());
      }
      void show(std::ostream& os, int name_width, const range_t& range, 
		const vector<double>& weights) const
      {
	showAll(os, name_width, range, weights);
      }
      int findMatch(const NumEffectState& state, Move move, const RatingEnv&) const
      {
	return ShadowEffect::count2(state, move.to(), move.player()) -1;
      }
    };

    struct BlockGroup : public Group
    {
      BlockGroup() : Group("Block")
      {
	push_back(new Block(0));
	push_back(new Block(1));
	push_back(new Block(2));
      }
      void show(std::ostream& os, int name_width, const range_t& range, 
		const vector<double>& weights) const
      {
	showAll(os, name_width, range, weights);
      }
      int findMatch(const NumEffectState& state, Move move, const RatingEnv& env) const
      {
	const bool block = state.hasEffectByPtype<LANCE>(alt(move.player()), move.to())
	  || state.hasEffectByPtype<BISHOP>(alt(move.player()), move.to())
	  || state.hasEffectByPtype<ROOK>(alt(move.player()), move.to());
	const bool block_self = state.hasEffectByPtype<LANCE>(move.player(), move.to())
	  || state.hasEffectByPtype<BISHOP>(move.player(), move.to())
	  || state.hasEffectByPtype<ROOK>(move.player(), move.to());
	const int index = block + block_self*2 -1;
	if (index >= 0)
	  assert((*this)[index].match(state, move, env));
	return index;
      }
    };

    struct OpenGroup : public Group
    {
      OpenGroup() : Group("Open")
      {
	for (int i=0; i<16; ++i)
	  push_back(new Open(i));
      }
      void show(std::ostream& os, int name_width, const range_t& range, 
		const vector<double>& weights) const
      {
	showTopN(os, name_width, range, weights, 3);
      }
      int findMatch(const NumEffectState& state, Move move, const RatingEnv& env) const
      {
	const int index = Open::index(state, move);
	if (index >= 0)
	  assert((*this)[index].match(state, move, env));
	return index;
      }
    };

    struct RelativeKingXGroup : public Group
    {
      bool attack;
      RelativeKingXGroup(bool a);
      void show(std::ostream& os, int name_width, const range_t& range, 
		const vector<double>& weights) const
      {
	showTopN(os, name_width, range, weights, 3);
      }
      int findMatch(const NumEffectState& state, Move move, const RatingEnv& env) const
      {
	int index = DropPtype::UNIT*RelativeKingX::makeX(attack, state, move);
	index += DropPtype::index(move);
	assert((*this)[index].match(state, move, env));
	return index;    
      }  
    };

    struct RelativeKingYGroup : public Group
    {
      bool attack;
      RelativeKingYGroup(bool a) : Group(a ? "KingRelAY" : "KingRelDY"), attack(a)
      {
	for (int y=-8; y<9; ++y) {
	  for (int s=PTYPE_PIECE_MIN; s<=PTYPE_BASIC_MIN; ++s) { // we cannot drop KING 
	    push_back(new RelativeKingY(y, a, static_cast<Ptype>(s), false));
	  }
	  for (int s=PTYPE_BASIC_MIN+1; s<=PTYPE_MAX; ++s) {
	    push_back(new RelativeKingY(y, a, static_cast<Ptype>(s), false));
	    push_back(new RelativeKingY(y, a, static_cast<Ptype>(s), true));
	  }
	}
      }
      void show(std::ostream& os, int name_width, const range_t& range, 
		const vector<double>& weights) const
      {
	showTopN(os, name_width, range, weights, 3);
      }
      int findMatch(const NumEffectState& state, Move move, const RatingEnv& env) const
      {
	int index = DropPtype::UNIT * (RelativeKingY::makeY(attack, state, move)+8);
	index += DropPtype::index(move);
	assert((*this)[index].match(state, move, env));
	return index;
      }  
    };

    struct PositionXGroup : public Group
    {
      PositionXGroup();
      void show(std::ostream& os, int name_width, const range_t& range, 
		const vector<double>& weights) const
      {
	showTopN(os, name_width, range, weights, 3);
      }
      int findMatch(const NumEffectState& state, Move move, const RatingEnv& env) const
      {
	int index = DropPtype::UNIT*(PositionX::makeX(move)-1);
	index += DropPtype::index(move);
	assert((*this)[index].match(state, move, env));
	return index;    
      }
    };

    struct PositionYGroup : public Group
    {
      PositionYGroup();
      void show(std::ostream& os, int name_width, const range_t& range, 
		const vector<double>& weights) const
      {
	showTopN(os, name_width, range, weights, 3);
      }
      int findMatch(const NumEffectState& state, Move move, const RatingEnv& env) const
      {
	int index = DropPtype::UNIT*(PositionY::makeY(move)-1);
	index += DropPtype::index(move);
	assert((*this)[index].match(state, move, env));
	return index;    
      }
    };

    struct PatternGroup : public Group
    {
      static std::string name(Direction direction);
      Direction direction;
      PatternGroup(Direction d);
      void show(std::ostream& os, int name_width, const range_t& range, 
		const vector<double>& weights) const
      {
	showTopN(os, name_width, range, weights, 3);
      }
      int findMatch(const NumEffectState& state, Move m, const RatingEnv&) const;
    };


    class PatternLongGroup : public Group
    {
    public:
      static const CArray<Direction,4> rook_direction4;
      static const CArray<Direction,4> bishop_direction4;
    private:
      static std::string name(int direction_id);
      int direction_id;
    public:
      PatternLongGroup(int d);

      Direction makeDirection(Ptype ptype) const 
      {
	return (unpromote(ptype) == BISHOP) ? bishop_direction4[direction_id] : rook_direction4[direction_id];
      }
      void show(std::ostream& os, int name_width, const range_t& range, 
		const vector<double>& weights) const
      {
	showTopN(os, name_width, range, weights, 3);
      }
      int findMatch(const NumEffectState& state, Move m, const RatingEnv& env) const;
    };


    class PatternLongGroup2 : public Group
    {
      static std::string name(int direction_id);
      int direction_id;
    public:
      PatternLongGroup2(int d);

      Direction makeDirection(Ptype ptype) const 
      {
	return (unpromote(ptype) == BISHOP) 
	  ? PatternLongGroup::bishop_direction4[direction_id] 
	  : PatternLongGroup::rook_direction4[direction_id];
      }
      void show(std::ostream& os, int name_width, const range_t& range, 
		const vector<double>& weights) const
      {
	showTopN(os, name_width, range, weights, 3);
      }
      int findMatch(const NumEffectState& state, Move m, const RatingEnv& env) const;
    };

    class BigramAttackGroup : public Group
    {
      bool same, focus_x;
    public:
      static std::string name(bool same, bool focus_x);
      BigramAttackGroup(bool same, bool focus_x);

      void show(std::ostream& os, int name_width, const range_t& range, 
		const vector<double>& weights) const
      {
	showTopN(os, name_width, range, weights, 3);
      }
      int findMatch(const NumEffectState& state, Move m, const RatingEnv& env) const;
    };

  }
}

#endif /* _GROUP_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
