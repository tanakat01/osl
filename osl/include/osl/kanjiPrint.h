/* kanjiPrint.h
 */
#ifndef _KANJIPRINT_H
#define _KANJIPRINT_H

#include "osl/pawnMaskState.h"
#include <iosfwd>
namespace osl
{

  /**
   * 局面を漢字で表示する
   * 専用フォントが必要
   * 参考: http://www.logos.t.u-tokyo.ac.jp/~gekisashi/download.html
   */
  class KanjiPrint
  {
    std::ostream& os;
  public:
    explicit KanjiPrint(std::ostream& os);
    ~KanjiPrint();
    
    void print(const PawnMaskState& state);
    static const char* kanji(PtypeO);
  };
    

} // namespace osl


#endif /* _KANJIPRINT_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
