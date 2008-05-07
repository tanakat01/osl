#include "osl/record/kanjiMove.h"
#include "osl/record/kanjiPrint.h"
#include "osl/container/moveVector.h"
#include "osl/move_generator/legalMoves.h"
#include "osl/stl/copy_if.h"
#include <boost/lambda/lambda.hpp>
#include <boost/lambda/bind.hpp>
#include <algorithm>
#include <iterator>
#include <iostream>
using namespace boost::lambda;

const std::string osl::record::KanjiMove::BLACK_SIGN = "¢¥";
const std::string osl::record::KanjiMove::WHITE_SIGN = "¢¤";

osl::record::
KanjiMove::KanjiMove()
  : verbose(false)
{
  for (size_t x=1; x<=9; ++x)
  {
    for (size_t y=1; y<=9; ++y)
    {
      const std::string str = osl::record::StandardCharacters::suji[x] + 
                              osl::record::StandardCharacters::dan[y];
      str2position[str] = osl::Position(x,y);
    }
  }
  str2piece["Êâ"] = osl::PAWN;
  str2piece["¤È"] = osl::PPAWN;
  str2piece["¹á"] = osl::LANCE;
  str2piece["À®¹á"] = osl::PLANCE;
  str2piece["·Ë"] = osl::KNIGHT;
  str2piece["À®·Ë"] = osl::PKNIGHT;
  str2piece["¶ä"] = osl::SILVER;
  str2piece["À®¶ä"] = osl::PSILVER;
  str2piece["¶â"] = osl::GOLD;
  str2piece["³Ñ"] = osl::BISHOP;
  str2piece["ÇÏ"] = osl::PBISHOP;
  str2piece["Èô"] = osl::ROOK;
  str2piece["Î¶"] = osl::PROOK;
  str2piece["Îµ"] = osl::PROOK;
  str2piece["¶Ì"] = osl::KING;
}

osl::record::
KanjiMove::~KanjiMove()
{
}

#if ! (__GNUC__ >= 4 && __GNUC_MINOR__ >=3)
void osl::record::
KanjiMove::selectCandidates(found_moves_t& found, 
                            std::string& str,
                            const osl::Position& to_pos,
                            const osl::Player& player) const
{
  assert(!str.empty());
  assert(found.size() >= 2);

  if ( (str.substr(0,2) == "±¦" && player == osl::BLACK) ||
       (str.substr(0,2) == "º¸" && player == osl::WHITE) )
  {
    found.sort(
      bind(&osl::Position::x, bind(&osl::Move::from, _1)) < 
      bind(&osl::Position::x, bind(&osl::Move::from, _2)) );
    const osl::Move min = found.front();
    found.remove_if(
      bind(&osl::Position::x, bind(&osl::Move::from, _1)) > min.from().x()
    ); // list really removes
  } 
  else if ( (str.substr(0,2) == "º¸" && player == osl::BLACK) || 
            (str.substr(0,2) == "±¦" && player == osl::WHITE) )
  {
    found.sort(
      bind(&osl::Position::x, bind(&osl::Move::from, _1)) < 
      bind(&osl::Position::x, bind(&osl::Move::from, _2)) );
    const osl::Move max = found.back();
    found.remove_if(
      bind(&osl::Position::x, bind(&osl::Move::from, _1)) < max.from().x()
    ); // list really removes
  }
  else if ( (str.substr(0,2) == "²¼" && player == osl::BLACK) || 
            (str.substr(0,2) == "¾å" && player == osl::WHITE) )
  {
    found.sort(
      bind(&osl::Position::y, bind(&osl::Move::from, _1)) < 
      bind(&osl::Position::y, bind(&osl::Move::from, _2)) );
    const osl::Move min = found.front();
    found.remove_if(
      bind(&osl::Position::y, bind(&osl::Move::from, _1)) > min.from().y()
    ); // list really removes
  }
  else if ( (str.substr(0,2) == "¾å" && player == osl::BLACK) || 
            (str.substr(0,2) == "²¼" && player == osl::WHITE) )
  {
    found.sort(
      bind(&osl::Position::y, bind(&osl::Move::from, _1)) > 
      bind(&osl::Position::y, bind(&osl::Move::from, _2)) );
    const osl::Move max = found.front();
    found.remove_if(
      bind(&osl::Position::y, bind(&osl::Move::from, _1)) < max.from().y()
    ); // list really removes
  }
  else if (str.substr(0,2) == "´ó")
  {
    found.remove_if(
      bind(&osl::Position::y, bind(&osl::Move::from, _1)) != to_pos.y()
    ); // list really removes
  }
  else if (str.substr(0,2) == "Ä¾" && player == osl::WHITE)
  {
    found.remove_if(
      bind(&osl::Position::x, bind(&osl::Move::from, _1)) != to_pos.x() ||
      bind(&osl::Position::y, bind(&osl::Move::from, _1)) + 1 != to_pos.y()
    ); // list really removes
  }
  else if (str.substr(0,2) == "Ä¾" && player == osl::BLACK)

  {
    found.remove_if(
      bind(&osl::Position::x, bind(&osl::Move::from, _1)) != to_pos.x() ||
      bind(&osl::Position::y, bind(&osl::Move::from, _1)) - 1 != to_pos.y()
    ); // list really removes
  }
  else if (str.substr(0,2) == "°ú" && player == osl::BLACK)
  {
    found.remove_if(
      bind(&osl::Position::y, bind(&osl::Move::from, _1)) >= to_pos.y()
    ); // list really removes
  }
  else if (str.substr(0,2) == "°ú" && player == osl::WHITE)
  {
    found.remove_if(
      bind(&osl::Position::y, bind(&osl::Move::from, _1)) <= to_pos.y()
    ); // list really removes
  }   
  else if (str.substr(0,2) == "¹Ô" && player == osl::BLACK)
  {
    found.remove_if(
      bind(&osl::Position::y, bind(&osl::Move::from, _1)) <= to_pos.y()
    ); // list really removes
  }
  else if (str.substr(0,2) == "¹Ô" && player == osl::WHITE)
  {
    found.remove_if(
      bind(&osl::Position::y, bind(&osl::Move::from, _1)) >= to_pos.y()
    ); // list really removes
  }

  str.erase(0,2);
  assert(!found.empty());

  if (found.size() > 1)
  {
    assert(!str.empty());
    selectCandidates(found, str, to_pos, player);
  }

  assert(found.size() == 1);
  if (!str.empty())
    std::cerr << "WARNING: A single candidate is selected, but the input string still has some characters: " << str << std::endl;
}

const osl::Move osl::record::
KanjiMove::strToMove(const std::string& orig, 
                     const osl::NumEffectState& state, 
                     const osl::Move& last_move) const
{
  std::string str(orig);
  assert(orig.size() >= 4*2);
  const osl::Player player = str.substr(0,2) == BLACK_SIGN ? osl::BLACK : osl::WHITE;
  assert(player == state.getTurn());
  str.erase(0,2);

  osl::Position to_pos;
  if (str.substr(0,2) == "Æ±")
  {
    to_pos = last_move.to();
    str.erase(0,2);
    if (str.substr(0,2) == "¡¡")
      str.erase(0,2);
  }
  else
  {
    to_pos = str2position[str.substr(0,4)];
    str.erase(0,4);
  }

  osl::Ptype ptype;
  if (str.substr(0,2) == "À®") // PLANCE, PKIGHT, PSILVER
  {
    ptype = str2piece[str.substr(0,4)];
    str.erase(0,4);
  }
  else
  {
    ptype = str2piece[str.substr(0,2)];
    str.erase(0,2);
  }

  // promote or not
  bool is_promote = false;
  if (str.size() >= 4 && str.substr(0,4) == "ÉÔÀ®")
    str.erase(0,4);
  else if (str.size() >= 4 && str.substr(str.size()-4,4) == "ÉÔÀ®")
    str.erase(str.size()-4,4);
  else if (str.size() >= 2 && str.substr(0,2) == "À®")
  {
    is_promote = true;
    str.erase(0,2);
  }
  else if (str.size() >= 2 && str.substr(str.size()-2,2) == "À®")
  {
    is_promote = true;
    str.erase(str.size()-2,2);
  }

  osl::MoveVector moves;
  osl::LegalMoves::generate(state, moves);
  found_moves_t found;
  std::back_insert_iterator<found_moves_t> bii(found);
  osl::stl::copy_if(moves.begin(), moves.end(), bii,
      bind(&osl::Move::oldPtype, _1) == ptype && 
      bind(&osl::Move::to, _1) == to_pos &&
      bind(&osl::Move::isPromote, _1) == is_promote
  );
  if (verbose)
  {
    std::cerr << "\n" << orig << "\n" << state;
    std::cerr << "remain: " << str  << " (" << str.size() << " bytes)\n";
    std::cerr << "promote: " << is_promote << "\n";
    std::cerr << "ptype: " << "\n";
    std::cerr << "to_position: " << to_pos << "\n";
    std::cerr << "candidates: " << found.size() << std::endl;
  }
  assert(!found.empty());

  // Single candidate
  if (found.size() == 1)
    return found.front();

  // Multiple candidates
  assert(found.size() >= 2);

  // drop
  if (str.substr(0,2) == "ÂÇ")
  {
    found_moves_t::iterator it = 
      std::find_if(found.begin(), found.end(),
        bind(&osl::Move::isDrop, _1) == true
      );
    str.erase(0,2);
    assert(str.empty());
    assert(it != found.end());
    return *it;
  }
  else
  {
    found.remove_if(
      bind(&osl::Move::isDrop, _1) == true
    ); // list really removes
    if (found.size() == 1)
      return found.front();
  }

  // Multiple candidates
  assert(found.size() >= 2);
  assert(!str.empty());
  selectCandidates(found, str, to_pos, player);
  assert(found.size() == 1);
  return found.front();
}
#endif
