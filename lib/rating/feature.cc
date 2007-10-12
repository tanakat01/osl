/* feature.cc
 */
#include "osl/rating/feature.h"
#include "osl/apply_move/applyMove.h"
#include <sstream>

const int osl::rating::CountEffect2::Max;

std::string 
osl::rating::CountEffect2::name(int attack, int defense) 
{
  std::ostringstream ss;
  ss << attack << defense;
  return ss.str();
}

osl::rating::Feature::~Feature()
{
}

const std::string osl::rating::Capture::name(int first, int last) 
{
  std::ostringstream os;
  os << "(";
  if (first == -INF)
    os << "-inf";
  else
    os << first;
  os << " <= )";
  return os.str();
}

const osl::CArray<const char*,4> osl::rating::Check::check_property = {{ "Direct", "DirectOpen", "OpenCheck", "Both" }};
osl::rating::Check::Check(int p) : Feature(check_property[p]), property(p) 
{
}

struct osl::rating::Threatmate::Helper
{
  bool& result;
  NumEffectState& state;
  void operator()(Position) 
  {
    if (EffectUtil::isKingInCheck(state.getTurn(), state)
	|| EffectUtil::isKingInCheck(alt(state.getTurn()), state)) {
      result = false;
      return;
    }
    state.changeTurn();
    result = ImmediateCheckmate::hasCheckmateMove(state.getTurn(), state);
    state.changeTurn();
  }
};

bool osl::rating::Threatmate::match(const NumEffectState& cstate, Move move, const RatingEnv&) const
{
  NumEffectState& state = const_cast<NumEffectState&>(cstate);
  bool result = false;
  Helper helper = { result, state };
  ApplyMoveOfTurn::doUndoMove(state, move, helper);
  return result;
}

const std::string osl::rating::Open::name(int property)
{
  std::ostringstream os;
  os << "Open" << property / 4 << property % 4;
  return os.str();
}

const std::string osl::rating::RelativeKingX::name(int x, bool /*attack*/) 
{
  std::ostringstream os;
  os << "X" << x;
  return os.str();
}

const std::string osl::rating::RelativeKingY::name(int y, bool /*attack*/) 
{
  std::ostringstream os;
  os << "Y" << y;
  return os.str();
}

const std::string osl::rating::PositionX::name(int x) 
{
  std::ostringstream os;
  os << "PX" << x << "-";
  return os.str();
}
const std::string osl::rating::PositionY::name(int y) 
{
  std::ostringstream os;
  os << "PY" << y << "-";
  return os.str();
}

const std::string osl::rating::Pattern::name(Direction d, Ptype self, Ptype target, bool same) 
{
  std::ostringstream os;
  os << d << "-" << Ptype_Table.getCsaName(self) << "-" 
     << Ptype_Table.getCsaName(target) << (same ? "=" : "!");
  return os.str();
}

const std::string osl::rating::LongTarget::name() const
{
  std::ostringstream os;
  os << Ptype_Table.getCsaName(target)
     << (same ? "=" : "!") << (promotable ? "p" : "-");
  return os.str() + CountEffect2::name(attack, defense);
}
const std::string osl::rating::LongTarget2::name() const
{
  std::ostringstream os;
  os << Ptype_Table.getCsaName(target)
     << (same ? "=" : "!");
  return os.str();
}

osl::rating::
PatternLong::PatternLong(Direction d, Ptype s, LongTarget t) 
  : Feature(name(d, s)+"-"+t.name()), direction(d), self(s), target(t)
{
  assert(unpromote(s) == LANCE || unpromote(s) == BISHOP || unpromote(s) == ROOK);
}

const osl::rating::PiecePosition osl::rating::
PatternLong::nextPieceOrEnd(const SimpleState& state, Position start, Player player, Direction direction) 
{
  Position cur = start;
  assert(cur.isOnBoard());
  const Offset diff = Board_Table.getOffset(player, direction);
  assert(! diff.zero());
  cur += diff;
  while (state.getPieceAt(cur) == Piece::EMPTY())
    cur += diff;
  const Piece p = state.getPieceAt(cur);
  if (! p.isEdge())
    return std::make_pair(p, cur);
  cur -= diff;
  assert(cur.isOnBoard());
  if (cur == start)
    return std::make_pair(p, cur); // EDGE
  return std::make_pair(state.getPieceOnBoard(cur), cur); // EMPTY
}

const osl::rating::PiecePosition osl::rating::
PatternLong::find(const NumEffectState& state, Move move, Direction direction) 
{
  PiecePosition p = nextPieceOrEnd(state, move.to(), move.player(), direction);
  if (p.second == move.from())
    p = nextPieceOrEnd(state, p.second, move.player(), direction);
  return p;
}

const std::string osl::rating::PatternLong::name(Direction d, Ptype self)
{
  std::ostringstream os;
  os << d << "-" << Ptype_Table.getCsaName(self);
  return os.str();
}


osl::rating::
PatternLong2::PatternLong2(Direction d, Ptype s, LongTarget2 t2) 
  : Feature(name(d, s)+"--"+t2.name()), direction(d), self(s), target2(t2)
{
  assert(unpromote(s) == LANCE || unpromote(s) == BISHOP || unpromote(s) == ROOK);
}

const std::string osl::rating::
PatternLong2::name(Direction d, Ptype self)
{
  std::ostringstream os;
  os << d << "-" << Ptype_Table.getCsaName(self);
  return os.str();
}

const std::string osl::rating::
BigramAttack::name(int x1, int y1, int x2, int y2, int king_index, bool same, bool focus_x)
{
  std::ostringstream os;
  os << "BA(" << x1 << "," << y1 << ")(" << x2 << "," << y2 << ")" << (same ? "=" : "!")
     << (focus_x ? "X" : "Y") << king_index;
  return os.str();

}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
