/* kanjiPrint.cc
 */
#include "osl/kanjiPrint.h"
#include "osl/bitSimpleState.h"
#include "osl/ptype.h"
#include <iostream>
#include <map>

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
    const char *kanji(PtypeO ptypeo)
    {
      const size_t index = ptypeo -PTYPEO_MIN;
      assert(index < NumKanjis);
      return kanjiPieces[index];
    }
  } // anonymous namespace
} // namespace osl

void osl::KanjiPrint::
print(const BitSimpleState& state)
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
  typedef std::map<PtypeO,int> map_t;
  map_t blackStand, whiteStand;
  for(int num=0;num<PIECE_SIZE;num++){
    if(state.getOffBoardMask(BLACK).isSet(num)){
      blackStand[newPtypeO(BLACK, numTable.getPtype(num))]++;
    }
    else if(state.getOffBoardMask(WHITE).isSet(num)){
      whiteStand[newPtypeO(BLACK, numTable.getPtype(num))]++;
    }
  }
  os << "Àè¼ê»ý¶ð ";
  for (map_t::const_iterator p=blackStand.begin(); p!=blackStand.end(); ++p)
    os << kanji(p->first) << p->second << " ";
  os << std::endl;  
  os << "¸å¼ê»ý¶ð ";
  for (map_t::const_iterator p=whiteStand.begin(); p!=whiteStand.end(); ++p)
    os << kanji(p->first) << p->second << " ";
  os << std::endl;  
  os << state.getTurn() << std::endl;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
