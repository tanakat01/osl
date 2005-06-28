/* kanjiPrint.h
 */
#ifndef RECORD_KANJIPRINT_H
#define RECORD_KANJIPRINT_H

#include "osl/state/simpleState.h"
#include <iosfwd>
namespace osl
{
  namespace record
  {
    /**
     * 局面を漢字で表示する.
     * 専用フォントが必要
     * 参考: http://www.logos.t.u-tokyo.ac.jp/~gekisashi/download.html
     */
    class KanjiPrint
    {
      std::ostream& os;
    public:
      explicit KanjiPrint(std::ostream& os);
      ~KanjiPrint();
    
      void print(const SimpleState& state);
      static const char* kanji(PtypeO);
    };
    

  } // namespace record
} // NAMESPACE OSL


#endif /* RECORD_KANJIPRINT_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
