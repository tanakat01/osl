/* kanjiPrint.h
 */
#ifndef RECORD_KANJIPRINT_H
#define RECORD_KANJIPRINT_H

#include "osl/state/simpleState.h"
#include "osl/misc/carray.h"
#include "boost/shared_ptr.hpp"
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
      const Color color;

      void escColSet() const;
      void escColReSet() const;
    public:
      ChangeShellColor(ostream& os, const Color& color)
        : os(os), color(color) {escColSet();}
      ~ChangeShellColor() {escColReSet();}
    };

    /**
     * 駒の文字を管理するAbstract class。
     */
    class Characters
    {
    public:
      static const osl::misc::CArray<string, 32> stand; 

      virtual ~Characters();

      /** 段数の文字を返す */
      virtual const string& getDan(const size_t index) const = 0; 
      /** 筋の文字を返す。駒の文字幅に合わせる必要がある。 */
      virtual const string& getSuji(const size_t index) const = 0; 
      /** 盤面上の駒を返す */
      virtual const string& getPiece(const size_t index) const = 0; 

      /** 持ち駒の漢字文字を返す。1文字を期待する */
      const string& getStand(const size_t index) const 
      {
        return stand[index];
      }

      const string& stand_kanji(const PtypeO& ptypeo) const
      {
        return getStand(piece_index(ptypeo));
      }

      const string& kanji(const PtypeO& ptypeo) const
      {
        return getPiece(piece_index(ptypeo));
      }

    private:
      size_t piece_index(const PtypeO& ptypeo) const
      {
#ifndef NDEBUG
        static const size_t NPieces = PTYPEO_MAX - PTYPEO_MIN+2;
#endif
        const size_t index = ptypeo - PTYPEO_MIN;
        assert(index < NPieces);
        return index;
      }
    };

    /** 持ち駒用（標準文字）  */
    struct StandardCharacters : public Characters
    {
      /** 段数の文字 */
      static const osl::misc::CArray<string,10> dan;
      /** 筋の文字。駒の文字幅に合わせる必要がある。 */
      static const osl::misc::CArray<string,10> suji;
      /** 盤面上の駒の漢字文字 */
      static const osl::misc::CArray<string,32> pieces;

      const string& getDan(const size_t index) const {return dan[index];} 
      const string& getSuji(const size_t index) const {return suji[index];} 
      const string& getPiece(const size_t index) const {return pieces[index];} 
    };

    /** ロシア文字（激指フォント用）*/
    struct RussianCharacters : public Characters
    {
      static const osl::misc::CArray<string,10> dan;
      static const osl::misc::CArray<string,10> suji;
      static const osl::misc::CArray<string,32> pieces;

      const string& getDan(const size_t index) const {return dan[index];} 
      const string& getSuji(const size_t index) const {return suji[index];} 
      const string& getPiece(const size_t index) const {return pieces[index];} 
    };

    /** 柿木形式（KIF）。頭にv */
    struct KIFCharacters : public Characters
    {
      static const osl::misc::CArray<string,10> dan;
      static const osl::misc::CArray<string,10> suji;
      static const osl::misc::CArray<string,32> pieces;

      const string& getDan(const size_t index) const {return dan[index];} 
      const string& getSuji(const size_t index) const {return suji[index];} 
      const string& getPiece(const size_t index) const {return pieces[index];} 
    };

    /**
     * 局面を漢字でカラーで表示する.
     */
    class KanjiPrint
    {
    private:
      ostream& os;
      const boost::shared_ptr<Characters> pieces;
      Color black_color;
      Color white_color;
      Color last_move_color;

    public:
      explicit KanjiPrint(ostream& os, 
                          const boost::shared_ptr<Characters> pieces=boost::shared_ptr<Characters>(new StandardCharacters()))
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
