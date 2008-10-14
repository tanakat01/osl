/* usi.cc
 */
#include "osl/record/usi.h"
#include "osl/record/psn.h"
#include "osl/state/simpleState.h"
#include "osl/apply_move/applyMove.h"
#include "boost/algorithm/string/replace.hpp"
#include <iostream>
#include <sstream>
#include <cctype>

const std::string osl::record::usi::
show(Move m)
{
  if (! m.isNormal())
    return "resign";
  if (m == Move::DeclareWin())
    return "win";
  return psn::show(m);
}

const osl::Move osl::record::usi::
strToMove(const std::string& str, const SimpleState& s)
{
  return psn::strToMove(str, s);
}

osl::PtypeO osl::record::usi::
charToPtypeO(char c)
{
  const Ptype ptype = psn::charToPtype(toupper(c));
  const Player pl = isupper(c) ? BLACK : WHITE;
  return newPtypeO(pl, ptype);
}

void osl::record::usi::parseBoard(const std::string& word, SimpleState& state)
{
  state.init();
  int x=9, y=1;
  for (size_t i=0; i<word.size(); ++i) {
    const char c = word[i];
    if (isalpha(c)) {
      const PtypeO ptypeo = charToPtypeO(c);
      state.setPiece(getOwner(ptypeo), Position(x,y), getPtype(ptypeo));
      --x;
    } else if (c == '+') {
      assert(i+1<word.size());
      const char next = word[i+1];
      assert(isalpha(next));
      const PtypeO ptypeo = charToPtypeO(next);
      assert(canPromote(ptypeo));
      const PtypeO promoted = promote(ptypeo);
      state.setPiece(getOwner(promoted), Position(x,y), getPtype(promoted));
      --x;
      ++i;
    } else if (c == '/') {
      assert(x == 0);
      x = 9;
      ++y;
    } else if (isdigit(c)) {
      const int n = c - '0';
      x -= n;
      assert(x >= 0);
    } else {
      std::cerr << "usi: unknown input " << c << "\n";
    }
  }
}

void osl::record::usi::parse(const std::string& line, SimpleState& state)
{
  MoveVector moves;
  parse(line, state, moves);
  for (size_t i=0; i<moves.size(); ++i) {
    ApplyMoveOfTurn::doMove(state, moves[i]);
  }
}

void osl::record::usi::parse(const std::string& line, SimpleState& state, MoveVector& moves)
{
  moves.clear();
  std::istringstream is(line);
  std::string word;
  is >> word;
  if (word == "startpos") 
    state.init(HIRATE);
  else {
    assert(word == "sfen");
    is >> word;
    parseBoard(word, state);
    is >> word;
    assert(word == "b" || word == "w");
    state.setTurn((word == "b") ? BLACK : WHITE);
    is >> word;
    if (word != "-") {
      int prefix = 1;
      for (size_t i=0; i<word.size(); ++i) {
	if (isalpha(word[i])) {
	  PtypeO ptypeo = charToPtypeO(word[i]);
	  for (int j=0; j<prefix; ++j)
	    state.setPiece(getOwner(ptypeo), Position::STAND(), getPtype(ptypeo));
	  prefix = 1;
	}
	else {
	  assert(isdigit(word[i]));
	  prefix = word[i] - '0';
	}
      }
    }
    int move_number; // will not be used
    if (! (is >> move_number))
      return;
    assert(is);
  }
  if (! (is >> word))
    return;
  assert(word == "moves");
  SimpleState state_copy = state;
  while (is >> word) {
    Move m = strToMove(word, state_copy);
    moves.push_back(m);
    ApplyMoveOfTurn::doMove(state_copy, m);
  }
} 

void osl::record::usi::
escape(std::string& str)
{
  boost::algorithm::replace_all(str, "/", "_");
  boost::algorithm::replace_all(str, "+", "@");
  boost::algorithm::replace_all(str, " ", ".");
}

void osl::record::usi::
unescape(std::string& str)
{
  boost::algorithm::replace_all(str, "_", "/");
  boost::algorithm::replace_all(str, "@", "+");
  boost::algorithm::replace_all(str, ".", " ");
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
