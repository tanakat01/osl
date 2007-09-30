/* kanjiPrint.h
 */
#ifndef RECORD_KANJIPRINT_H
#define RECORD_KANJIPRINT_H

#include "osl/state/simpleState.h"
#include "osl/misc/carray.h"
#include <iosfwd>
#include <string>
using namespace std;

namespace osl
{
  class Move;

  namespace record
  {
    class Color;
    ostream& operator<<(ostream& os, const Color& c);
    /**
     * カラーコードを保持するクラス。
     */
    class Color
    {
    public:
      Color() : valid(false) {}
      Color(const string& value, const bool valid=true)
        : value(value), valid(valid) {}
      ~Color() {}
    private:
      string value;    
      bool valid;
    public:
      bool isValid() const {return valid;}

      /** 色指定しない（デフォルトのまま）ことを示す特別なオブジェクト */
      static const Color NONE;
      static const Color Black;      
      static const Color Red;        
      static const Color Green;      
      static const Color Brown;      
      static const Color Blue;       
      static const Color Purple;     
      static const Color Cyan;       
      static const Color LightGray;  
      static const Color DarkGray;   
      static const Color LightRed;   
      static const Color LightGreen; 
      static const Color Yellow;     
      static const Color LightBlue;  
      static const Color LightPurple;
      static const Color LightCyan;  
      static const Color White;      
   
      friend ostream& operator<<(ostream& os, const Color& c);
    };

    /**
     * shellの文字出力にて、色を変える。
     */
    class ChangeShellColor
    {
    private:
      ostream& os;
      const Color& color;

      void escColSet() const;
      void escColReSet() const;
    public:
      ChangeShellColor(ostream& os, const Color& color)
        : os(os), color(color) {escColSet();}
      ~ChangeShellColor() {escColReSet();}
    };

    typedef osl::misc::CArray<std::string,10> DanArray;
    typedef osl::misc::CArray<std::string,10> SujiArray;
    typedef osl::misc::CArray<std::string,32> PiecesArray;

    /** 段数の文字 */
    static const DanArray dan  = 
      {{"", "一", "二", "三", "四", "五", "六", "七", "八", "九"}};
    static const DanArray rdan = dan;
    static const DanArray vdan = dan;
    /** 筋の文字。駒の文字幅に合わせる必要がある。 */
    static const SujiArray suji = 
      {{"", "１", "２", "３", "４", "５", "６", "７", "８", "９"}};
    static const SujiArray rsuji = suji;
    static const SujiArray vsuji = 
      {{"", " １", " ２", " ３", " ４", " ５", " ６", " ７", " ８", " ９"}};
    
    /** 駒の漢字文字。これは盤面ではなく持ち駒に用いられる。 */
    static const PiecesArray stand_pieces = 
      {{// WHITE
        "・", "+E",
        "と", "杏", "圭", "全", "馬", "龍", "玉", 
        "金", "歩", "香", "桂", "銀", "角", "飛", 
        // BLACK
        "・", "+E",
        "と", "杏", "圭", "全", "馬", "龍", "玉", 
        "金", "歩", "香", "桂", "銀", "角", "飛" 
      }};

    /**
     * 激指文字。激指フォントを使えば後手の駒はきちんと逆さまになる。
     *  ロシア文字が入っているのでr 
     */
    static const PiecesArray rpieces = 
      {{ // WHITE
        "・", "+E",
        // "と", "杏", "圭", "全", "馬", "龍", "玉", 
        // "金", "歩", "香", "桂", "銀", "角", "飛", 
        "Н", "Л"/*"Ы"*/, "Й"/*"Щ"*/, "З" /*"Ч"*/, "Д", "В", "А",
        "Ё", "М", "К", "И", "Ж", "Г", "Б", 
        // BLACK
        "・", "+E",
        "と", "杏", "圭", "全", "馬", "龍", "玉", 
        "金", "歩", "香", "桂", "銀", "角", "飛"
      }};
    /** 柿木形式（KIF）。頭にv */
    static const PiecesArray vpieces =
      {{// WHITE
        " ・", "+E",
        // "と", "杏", "圭", "全", "馬", "龍", "玉", "金", "歩", "香", "桂", "銀", "角", "飛", 
        "vと", "v杏", "v圭", "v全", "v馬", "v龍", "v玉", 
        "v金", "v歩", "v香", "v桂", "v銀", "v角", "v飛", 
        // BLACK
        " ・", "+E",
        " と", " 杏", " 圭", " 全", " 馬", " 龍", " 玉", 
        " 金", " 歩", " 香", " 桂", " 銀", " 角", " 飛" 
      }};

    /**
     * 駒の表示文字を隠蔽するクラス
     */
    class KanjiPieces
    {
    public:
      explicit KanjiPieces(const DanArray& dan,
                           const SujiArray& suji,
                           const PiecesArray& pieces) :
        dan(dan), suji(suji), pieces(pieces) {}
      ~KanjiPieces() {}

      const std::string& kanji(PtypeO ptypeo) const
      {
        static const size_t NPieces = PTYPEO_MAX - PTYPEO_MIN+2;
        const size_t index = ptypeo - PTYPEO_MIN;
        assert(index < NPieces);
        return pieces[index];
      }

      const DanArray& dan;
      const SujiArray& suji;
      const PiecesArray& pieces;
    };

    static const KanjiPieces rkanji = KanjiPieces(rdan, rsuji, rpieces);
    static const KanjiPieces vkanji = KanjiPieces(vdan, vsuji, vpieces);
    static const KanjiPieces stand_kanji = KanjiPieces(vdan, vsuji, stand_pieces);

    /**
     * 局面を漢字でカラーで表示する.
     */
    class KanjiPrint
    {
    private:
      std::ostream& os;
      const KanjiPieces& pieces;
      Color black_color;
      Color white_color;
      Color last_move_color;

    public:
      explicit KanjiPrint(std::ostream& os, 
                          const KanjiPieces& pieces=rkanji)
        : os(os), pieces(pieces), 
          black_color(Color::NONE), 
          white_color(Color::NONE),
          last_move_color(Color::NONE) {}
      ~KanjiPrint() {}
    
      /**
       * 出力
       * @param state a state to show. 
       * @param last_move a color last_move is available unless it is null. 
       */
      void print(const osl::state::SimpleState& state, 
                 const osl::Move *last_move=NULL) const;
     
      void setBlackColor(const Color& c) {black_color = c;}
      void setWhiteColor(const Color& c) {white_color = c;}
      void setLastMoveColor(const Color& c) {last_move_color = c;}
    };
  } // namespace record
} // NAMESPACE OSL

#endif /* RECORD_KANJIPRINT_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
