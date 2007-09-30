#include "osl/record/kanjiPrint.h"
#include "osl/ptype.h"
#include "osl/pieceStand.h"
#include "osl/move.h"
#include <iostream>
#include <string>
using namespace std;

const osl::record::Color osl::record::Color::NONE        ("", false);
const osl::record::Color osl::record::Color::Black       ("0;30");
const osl::record::Color osl::record::Color::Red         ("0;31");
const osl::record::Color osl::record::Color::Green       ("0;32");
const osl::record::Color osl::record::Color::Brown       ("0;33");
const osl::record::Color osl::record::Color::Blue        ("0;34");
const osl::record::Color osl::record::Color::Purple      ("0;35");
const osl::record::Color osl::record::Color::Cyan        ("0;36");
const osl::record::Color osl::record::Color::LightGray   ("0;37");
const osl::record::Color osl::record::Color::DarkGray    ("1;30");
const osl::record::Color osl::record::Color::LightRed    ("1;31");
const osl::record::Color osl::record::Color::LightGreen  ("1;32");
const osl::record::Color osl::record::Color::Yellow      ("1;33");
const osl::record::Color osl::record::Color::LightBlue   ("1;34");
const osl::record::Color osl::record::Color::LightPurple ("1;35");
const osl::record::Color osl::record::Color::LightCyan   ("1;36");
const osl::record::Color osl::record::Color::White       ("1;37");

ostream& osl::record::
operator<<(ostream& os, const Color& c)
{
  return os << c.value;
}

void osl::record::ChangeShellColor::
escColSet() const
{
   if (!color.isValid()) return;
   os << "\033[" << color << "m"; //文字の属性をセットする
}
void osl::record::ChangeShellColor::
escColReSet() const
{
   if (!color.isValid()) return;
   os << "\033[0m";
}

void osl::record::KanjiPrint::
print(const osl::state::SimpleState& state, 
      const osl::Move *last_move) const
{
  os << "後手持駒 ";
  for (unsigned int i=0; i<PieceStand::order.size(); ++i)
  {
    const Ptype ptype = PieceStand::order[i];
    const int count = state.countPiecesOnStand(WHITE, ptype);
    if (count)
      os << stand_kanji.kanji(newPtypeO(BLACK, ptype))
	 << count << " ";
  }
  os << std::endl;  
  os << std::endl;  

  os << " ";
  for(int x=9;x>0;x--)
  {
    os << pieces.suji[x];
  }
  os << std::endl;  

  os << "+";
  for(int x=9*pieces.pieces[0].size();x>0;x--)
  {
    os << "-";
  }
  os << "+" << endl;

  for(int y=1;y<=9;y++)
  {
    os << '|';  
    for(int x=9;x>0;x--)
    {
      const PtypeO ptypeo = state.getPieceOnBoard(Position(x,y)).ptypeO();
      if (last_move && 
          !last_move->isInvalid() && 
          last_move->to() == Position(x,y))
      {
        ChangeShellColor csc(os, last_move_color);
        os << pieces.kanji(ptypeo);
      } // csc destroyed
      else if (isPiece(ptypeo)) {
        Player owner = getOwner(ptypeo);
        osl::record::Color color; 
        if (owner == BLACK)
          color = black_color;
        else
          color = white_color;
        ChangeShellColor csc(os, color);
        os << pieces.kanji(ptypeo);
      } // csc destroyed
      else
      { // empty space
        os << pieces.kanji(ptypeo);
      }
    }
    os << '|';  
    os << pieces.dan[y];
    os << std::endl;
  }

  os << "+";
  for(int x=9*pieces.pieces[0].size();x>0;x--)
  {
    os << "-";
  }
  os << "+" << endl;

  // 持ち駒の表示
  os << std::endl;
  os << "先手持駒 ";
  for (unsigned int i=0; i<PieceStand::order.size(); ++i)
  {
    const Ptype ptype = PieceStand::order[i];
    const int count = state.countPiecesOnStand(BLACK, ptype);
    if (count)
      os << stand_kanji.kanji(newPtypeO(BLACK, ptype))
	 << count << " ";
  }
  os << std::endl;  
  os << state.getTurn() << std::endl;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
