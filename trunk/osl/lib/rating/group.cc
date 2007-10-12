/* group.cc
 */
#include "osl/rating/group.h"
#include <boost/filesystem/path.hpp>
#include <boost/filesystem/operations.hpp>
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <cmath>

osl::rating::Group::~Group()
{
}

int osl::rating::Group::findMatch(const NumEffectState& state, Move m, const RatingEnv& env) const
{
  for (size_t j=0; j<size(); ++j) {
    if ((*this)[j].match(state, m, env)) 
      return j;
  }
  return -1;
}

void osl::rating::Group::saveResult(const std::string& directory, const range_t& range, 
				    const vector<double>& weights) const
{
  {
    boost::filesystem::path dir(directory);
    boost::filesystem::create_directory(dir);
  }
  
  std::string filename = directory + "/" + group_name + ".txt";
  std::ofstream os(filename.c_str());
  for (int i=range.first; i<range.second; ++i)
    os << std::setprecision(8) << weights[i] << "\n";
}

bool osl::rating::Group::load(const std::string& directory, const range_t& range, 
			      vector<double>& weights) const
{  
  std::string filename = directory + "/" + group_name + ".txt";
  std::ifstream is(filename.c_str());
  for (int i=range.first; i<range.second; ++i)
    is >> weights[i];
  return is;
}

void osl::rating::Group::show(std::ostream& os, int name_width, const range_t& range, 
			      const vector<double>& weights) const
{
  for (size_t f=0; f<size(); ++f) {
    os << std::setw(name_width) 
       << (*this)[f].name() 
       << "  " << 400*log10(weights[f+range.first]) << "\n";
  }
}

void osl::rating::Group::showAll(std::ostream& os, int name_width, const range_t& range, 
				 const vector<double>& weights) const
{
  showMinMax(os, name_width, range, weights);
  for (size_t i=0; i<size(); ++i) {
    os << " " << (*this)[i].name() << " " << 400*log10(weights[i+range.first]);
  }
  os << "\n";
}
void osl::rating::Group::showMinMax(std::ostream& os, int name_width, const range_t& range, 
				    const vector<double>& weights) const 
{
  double min = 10000000000.0, max = -min;
  for (size_t i=0; i<size(); ++i) {
    min = std::min(min, 400*log10(weights[i+range.first]));
    max = std::max(max, 400*log10(weights[i+range.first]));
  }
  os << std::setw(name_width) 
     << group_name
     << "  [" << min << " -- " << max << "] ";
}

void osl::rating::Group::showTopN(std::ostream& os, int name_width, const range_t& range, 
				  const vector<double>& weights, int n) const
{
  if ((int)weights.size() <= n*2)
    return showAll(os, name_width, range, weights);
  showMinMax(os, name_width, range, weights);
  vector<double> w;
  w.reserve(size());
  for (int i=range.first; i<range.second; ++i)
    w.push_back(weights[i]);
  std::sort(w.begin(), w.end());
  for (int i=0; i<n; ++i) {
    double value = w[size()-1-i];
    int j=range.first;
    for (; j<range.second; ++j)
      if (weights[j] == value)
	break;
    os << " " << (*this)[j-range.first].name() << " " << 400*log10(value);
  }
  os << " ... ";
  for (int i=0; i<n; ++i) {
    double value = w[n-1-i];
    int j=range.first;
    for (; j<range.second; ++j)
      if (weights[j] == value)
	break;
    os << " " << (*this)[j-range.first].name() << " " << 400*log10(value);
  }  
  os << "\n";
}

/* ------------------------------------------------------------------------- */

osl::rating::CaptureGroup::CaptureGroup() : Group("Capture")
{
  see_range.push_back(-Capture::INF);
  see_range.push_back(-1050);
  see_range.push_back(-850);
  see_range.push_back(-650);
  see_range.push_back(-450);
  see_range.push_back(-250);
  see_range.push_back(-50);
  see_range.push_back(51);
  see_range.push_back(251);
  see_range.push_back(451);
  see_range.push_back(651);
  see_range.push_back(851);
  see_range.push_back(1051);
  see_range.push_back(Capture::INF);
  for (size_t i=0; i<see_range.size()-1; ++i)
    push_back(new Capture(see_range[i],see_range[i+1]));
}

osl::rating::
RelativeKingXGroup::RelativeKingXGroup(bool a) : Group(a ? "KingRelAX" : "KingRelDX"), attack(a)
{
  for (int x=0; x<9; ++x) {
    for (int s=PTYPE_PIECE_MIN; s<=PTYPE_BASIC_MIN; ++s) { // we cannot drop KING 
      push_back(new RelativeKingX(x, a, static_cast<Ptype>(s), false));
    }
    for (int s=PTYPE_BASIC_MIN+1; s<=PTYPE_MAX; ++s) {
      push_back(new RelativeKingX(x, a, static_cast<Ptype>(s), false));
      push_back(new RelativeKingX(x, a, static_cast<Ptype>(s), true));
    }
  }
}

osl::rating::PositionXGroup::PositionXGroup() : Group("PositionX")
{
  for (int x=1; x<=5; ++x) {
    for (int s=PTYPE_PIECE_MIN; s<=PTYPE_BASIC_MIN; ++s) { // we cannot drop KING 
      push_back(new PositionX(x, static_cast<Ptype>(s), false));
    }
    for (int s=PTYPE_BASIC_MIN+1; s<=PTYPE_MAX; ++s) {
      push_back(new PositionX(x, static_cast<Ptype>(s), false));
      push_back(new PositionX(x, static_cast<Ptype>(s), true));
    }
  }
}

osl::rating::PositionYGroup::PositionYGroup() : Group("PositionY")
{
  for (int y=1; y<=9; ++y) {
    for (int s=PTYPE_PIECE_MIN; s<=PTYPE_BASIC_MIN; ++s) { // we cannot drop KING 
      push_back(new PositionY(y, static_cast<Ptype>(s), false));
    }
    for (int s=PTYPE_BASIC_MIN+1; s<=PTYPE_MAX; ++s) {
      push_back(new PositionY(y, static_cast<Ptype>(s), false));
      push_back(new PositionY(y, static_cast<Ptype>(s), true));
    }
  }
}

osl::rating::PatternGroup::PatternGroup(Direction d) : Group(name(d)), direction(d)
{
  for (int attack=0; attack<3; ++attack) {
    for (int defense=0; defense<3; ++defense) {
      for (int s=PTYPE_PIECE_MIN; s<= PTYPE_MAX; ++s) {
	for (int t=PTYPE_PIECE_MIN; t<= PTYPE_MAX; ++t) {
	  push_back(new Pattern(d, static_cast<Ptype>(s), static_cast<Ptype>(t), true, attack, defense));
	  push_back(new Pattern(d, static_cast<Ptype>(s), static_cast<Ptype>(t), false, attack, defense));
	}
	push_back(new Pattern(d, static_cast<Ptype>(s), PTYPE_EMPTY, true, attack, defense));
	push_back(new Pattern(d, static_cast<Ptype>(s), PTYPE_EDGE, true, attack, defense)); // redundant
      }
    }
  }
}

int osl::rating::PatternGroup::findMatch(const NumEffectState& state, Move move, const RatingEnv& env) const
{
  const Ptype self = move.ptype();
  const Position position = Board_Table.nextPosition(move.player(), move.to(), direction);
  const Piece p = (position == move.from()) ? Piece::EMPTY() : state.getPieceAt(position);
  const Ptype target = p.ptype();
  const int base = CountEffect2::index(state, position) 
    * (PTYPE_MAX+1-PTYPE_PIECE_MIN) * ((PTYPE_MAX+1 - PTYPE_PIECE_MIN)*2 +2);

  int index = base + (self - PTYPE_PIECE_MIN)*((PTYPE_MAX+1 - PTYPE_PIECE_MIN)*2 +2);
  if (!isPiece(target)) {
    index += (PTYPE_MAX+1-PTYPE_PIECE_MIN)*2 + (target == PTYPE_EMPTY ? 0 : 1);
  }
  else {
    index += (target - PTYPE_PIECE_MIN)*2 + (p.owner() != move.player());
  }
  assert((*this)[index].match(state, move, env));
  return index;
}

std::string osl::rating::PatternGroup::name(Direction direction) 
{
  std::ostringstream ss;
  ss << "Pattern" << direction;
  return ss.str();
}

const osl::CArray<osl::Direction,4> osl::rating::PatternLongGroup::rook_direction4 = {{ U, L, D, R }};
const osl::CArray<osl::Direction,4> osl::rating::PatternLongGroup::bishop_direction4 = {{ UL, DL, DR, UR }};

std::string osl::rating::PatternLongGroup::name(int direction_id)
{
  std::ostringstream ss;
  ss << "PatLong" << direction_id;
  return ss.str();
}

osl::rating::PatternLongGroup::PatternLongGroup(int d) 
  : Group(name(d)), direction_id(d)
{
  const CArray<Ptype,5> self_list = {{ ROOK, PROOK, BISHOP, PBISHOP, LANCE }};
  for (int s=0; s<((d == 0) ? 5 : 4); ++s) {
    const Ptype self = self_list[s];
    const Direction direction = makeDirection(self);
    for (int attack=0; attack<3; ++attack) {
      for (int defense=0; defense<3; ++defense) {
	for (int t=PTYPE_PIECE_MIN; t<= PTYPE_MAX; ++t) {
	  push_back(new PatternLong(direction, self, LongTarget(static_cast<Ptype>(t), true,  true, attack, defense)));
	  push_back(new PatternLong(direction, self, LongTarget(static_cast<Ptype>(t), true,  false, attack, defense)));
	  push_back(new PatternLong(direction, self, LongTarget(static_cast<Ptype>(t), false, true, attack, defense)));
	  push_back(new PatternLong(direction, self, LongTarget(static_cast<Ptype>(t), false, false, attack, defense)));
	}
	push_back(new PatternLong(direction, self, LongTarget(PTYPE_EMPTY, true,  true, attack, defense)));
	push_back(new PatternLong(direction, self, LongTarget(PTYPE_EMPTY, false,  true, attack, defense)));
      }
    }
    push_back(new PatternLong(direction, self, LongTarget(PTYPE_EDGE, true, true, 0, 0)));
  }
}

int osl::rating::PatternLongGroup::findMatch(const NumEffectState& state, Move move, const RatingEnv& env) const
{  
  const size_t unit = ((PTYPE_MAX+1-PTYPE_PIECE_MIN)*4+2)*9+1;
  const Ptype self = move.ptype();
  int base = 0;
  switch (self) {
  case ROOK:
    break;
  case PROOK:
    base += unit; break;
  case BISHOP:
    base += unit*2; break;
  case PBISHOP:
    base += unit*3; break;
  case LANCE:
    if (direction_id != 0)
      return -1;
    base += unit*4; break;
  default:
    return -1;
  }
  const Direction direction = makeDirection(self);
  const PiecePosition pp = PatternLong::find(state, move, direction);

  int index = base;
  if (pp.first.isEdge()) {
    index += unit - 1;
  } else {
    index += ((PTYPE_MAX+1-PTYPE_PIECE_MIN)*4+2)*CountEffect2::index(state, pp.second);
    if (pp.first.isEmpty()) {
      index += (PTYPE_MAX+1-PTYPE_PIECE_MIN)*4;
      index += ! LongTarget::isPromotable(move, pp.second);
    }
    else {
      assert(pp.first.isPiece());
      index += (pp.first.ptype()-PTYPE_PIECE_MIN)*4;
      index += (! LongTarget::isPromotable(move, pp.second))*2;
      index += (pp.first.owner() != move.player());
    }
  }
  assert((*this)[index].match(state, move, env));
  return index;
}

std::string osl::rating::PatternLongGroup2::name(int direction_id)
{
  std::ostringstream ss;
  ss << "PatLong2" << direction_id;
  return ss.str();
}

osl::rating::PatternLongGroup2::PatternLongGroup2(int d) 
  : Group(name(d)), direction_id(d)
{
  const CArray<Ptype,5> self_list = {{ ROOK, PROOK, BISHOP, PBISHOP, LANCE }};
  for (int s=0; s<((d == 0) ? 5 : 4); ++s) {
    const Ptype self = self_list[s];
    const Direction direction = makeDirection(self);
    for (int t=PTYPE_PIECE_MIN; t<= PTYPE_MAX; ++t) {
      push_back(new PatternLong2(direction, self, LongTarget2(static_cast<Ptype>(t), true)));
      push_back(new PatternLong2(direction, self, LongTarget2(static_cast<Ptype>(t), false)));
    }
    push_back(new PatternLong2(direction, self, LongTarget2(PTYPE_EDGE, true)));
  }
}

int osl::rating::PatternLongGroup2::findMatch(const NumEffectState& state, Move move, const RatingEnv& env) const
{  
  const size_t unit = (PTYPE_MAX+1-PTYPE_PIECE_MIN)*2+1;
  const Ptype self = move.ptype();
  int base = 0;
  switch (self) {
  case ROOK:
    break;
  case PROOK:
    base += unit; break;
  case BISHOP:
    base += unit*2; break;
  case PBISHOP:
    base += unit*3; break;
  case LANCE:
    if (direction_id != 0)
      return -1;
    base += unit*4; break;
  default:
    return -1;
  }
  const Direction direction = makeDirection(self);
  const Piece p = PatternLong2::find(state, move, direction);

  int index = base;
  if (! p.isPiece()) {
    index += unit - 1;
  } else {
    assert(p.isPiece());
    index += (p.ptype()-PTYPE_PIECE_MIN)*2;
    index += (p.owner() != move.player());
  }
  assert((*this)[index].match(state, move, env));
  return index;
}

std::string osl::rating::BigramAttackGroup::name(bool same, bool focus_x)
{
  std::ostringstream ss;
  ss << "BigramA" << (same ? '=' : '!') << (focus_x ? 'X' : 'Y');
  return ss.str();
}

osl::rating::BigramAttackGroup::BigramAttackGroup(bool s, bool f) 
  : Group(name(s, f)), same(s), focus_x(f)
{
  for (int x=-2; x<=2; ++x) {
    for (int y=-2; y<=2; ++y) {
      for (int x2=-2; x2<=2; ++x2) {
	for (int y2=-2; y2<=2; ++y2) {
	  for (int king=0; king<5; ++king) {
	    push_back(new BigramAttack(x, y, x2, y2, king, same, focus_x));
	  }
	}
      }
    }
  }
}

int osl::rating::BigramAttackGroup::findMatch(const NumEffectState& state, Move move, const RatingEnv& env) const
{
  const int index = BigramAttack::index(state, move, env, same, focus_x);
  if (index >= 0)
    assert((*this)[index].match(state, move, env));
  return index;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
