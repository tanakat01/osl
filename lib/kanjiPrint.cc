#include "osl/trace.h"
OSL_TRACE;

/* kanjiPrint.cc
 */
#include "osl/kanjiPrint.h"
#include "osl/ptype.h"
#include "osl/pieceStand.h"
#include <iostream>


osl::KanjiPrint::
KanjiPrint(std::ostream& o) : os(o)
{
}

osl::KanjiPrint::
~KanjiPrint()
{
}

namespace osl
{
  namespace
  {
    const size_t NumKanjis = PTYPEO_MAX - PTYPEO_MIN+2;
    const char kanjiPieces[NumKanjis][3] = 
    {
      // ¸å¼ê
      "¡¦", "-E", 
      "§¯", "§­"/*"§½"*/, "§«"/*"§»"*/, "§©" /*"§¹"*/, "§¥", "§£", "§¡", "§§", "§®", "§¬", "§ª", "§¨", "§¤", "§¢", 
      // Àè¼ê
      "¡¦", "+E",
      "¤È", "°É", "·½", "Á´", "ÇÏ", "Î¶", "¶Ì", "¶â", "Êâ", "¹á", "·Ë", "¶ä", "³Ñ", "Èô", 
    };
  } // anonymous namespace
} // namespace osl

const char *osl::KanjiPrint::kanji(PtypeO ptypeo)
{
  const size_t index = ptypeo -PTYPEO_MIN;
  assert(index < NumKanjis);
  return kanjiPieces[index];
}

void osl::KanjiPrint::
print(const SimpleState& state)
{
  for(int y=1;y<=9;y++){
    os << 'P' << y;  
    for(int x=9;x>0;x--){
      const PtypeO ptypeo = getPtypeO(state.getPieceAt(newPosition(x,y)));
      os << kanji(ptypeo);
    }
    os << std::endl;
  }
  // »ý¤Á¶ð¤ÎÉ½¼¨
  os << "Àè¼ê»ý¶ð ";
  for (unsigned int i=0; i<PieceStand::order.capacity(); ++i)
  {
    const Ptype ptype = PieceStand::order[i];
    const int count = state.countPiecesOnStand(BLACK, ptype);
    if (count)
      os << kanji(newPtypeO(BLACK, ptype))
	 << count << " ";
  }
  os << std::endl;  
  os << "¸å¼ê»ý¶ð ";
  for (unsigned int i=0; i<PieceStand::order.capacity(); ++i)
  {
    const Ptype ptype = PieceStand::order[i];
    const int count = state.countPiecesOnStand(WHITE, ptype);
    if (count)
      os << kanji(newPtypeO(BLACK, ptype))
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
