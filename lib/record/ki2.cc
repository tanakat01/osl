#include "osl/record/ki2.h"
#include "osl/record/kanjiCode.h"
#include "osl/record/kanjiPrint.h"
#include "osl/record/ki2IOError.h"
#include "osl/misc/sjis2euc.h"
#include <boost/algorithm/string/trim.hpp>
#include <fstream>
#include <iostream>

namespace osl
{
  namespace record
  {
    namespace // anonymous
    {
      enum ParseResult
      {
        OK = 0,
        KOMAOCHI,
      };

      ParseResult ki2ParseLine(RecordVisitor& rv, 
                               std::string line, 
                               const osl::record::KanjiMove& kmove)
      {
        boost::algorithm::trim(line);

        if (line.empty() || line.at(0) == '*')
          return OK;
        else if (line.size() > 6 && line.substr(0,6) == (K_BLACK+K_COLON))
        {
          Record *record = rv.getRecord();
          const std::string player_name(line.substr(7));
          record->setPlayer(osl::BLACK, player_name);
          return OK;
        }
        else if (line.size() > 6 && line.substr(0,6) == (K_WHITE+K_COLON))
        {
          Record *record = rv.getRecord();
          const std::string player_name(line.substr(7));
          record->setPlayer(osl::WHITE, player_name);
          return OK;
        }
        else if (line.size() > 8 && line.substr(0,8) == (K_TEAIWARI+K_COLON))
          return KOMAOCHI;
        else if (line.substr(0,2) != K_BLACK_SIGN && line.substr(0,2) != K_WHITE_SIGN)
          return OK;
    
        std::string move_str;
        for (size_t i = 0; ; )
        {
          if (i < line.size() && 
              (line.at(i) == ' ' || line.at(i) == '\t'))
          {
            ++i;
            continue;
          }

          if ( (line.substr(i,2) == K_BLACK_SIGN || 
                line.substr(i,2) == K_WHITE_SIGN ||
                i+1 >= line.size())
               && !move_str.empty())
          {
            // apply move_str
            Move last_move;
            if (rv.getLastMove())
              last_move = rv.getLastMove()->getMove();
            const NumEffectState state(*rv.getState());
            const Move move = kmove.strToMove(move_str, state, last_move);
	    rv.addMoveAndAdvance(move);
            move_str.clear();
          }
          if (i+1 >= line.size())
            return OK;
          move_str.append(line.substr(i,2));
          i += 2;
        } // for
      }

    } // anonymous namespace
  } //namespace record
} // namespace osl


osl::record::ki2::
InputStream::InputStream(std::istream& is, bool verbose) 
  : is(is), state(SimpleState(HIRATE))
{
  if (! is)
  {
    std::cerr << "InputStream::InputStream cannot read \n";
    abort();
  }
  kmove.setVerbose(verbose);
}
  
osl::record::ki2::
InputStream::~InputStream(){}
  
void osl::record::ki2::
InputStream::load(Record* rec)
{
  rv.setState(&state);
  rv.setRecord(rec);
  std::string line;
  while (std::getline(is, line)) 
  {
    osl::misc::sjis2euc(line);
    const ParseResult result = ki2ParseLine(rv, line, kmove);
    switch (result)
    {
      case OK:
        continue;
      case KOMAOCHI:
      {
        const std::string msg = "ERROR: Komaochi (handicapped game) records are not available: ";
        std::cerr << msg << "\n";
        throw Ki2IOError(msg);
      }
      default:
        assert(false);
    }
  }
}

osl::record::ki2::
Ki2File::Ki2File(const std::string& fileName, bool verbose)
  : verbose(verbose)
{
  std::ifstream ifs(fileName.c_str());
  if (! ifs)
  {
    const std::string msg = "Ki2File::Ki2File file cannot read ";
    std::cerr << msg << fileName << "\n";
    throw Ki2IOError(msg + fileName);
  }
  InputStream irs(ifs, verbose);
  irs.load(&rec);
}

const osl::record::Record& osl::record::ki2::
Ki2File::getRecord() const
{
  return rec;
}

const osl::NumEffectState osl::record::ki2::
Ki2File::getInitialState() const
{
  return rec.getInitialState();
}

const std::string osl::record::ki2::show(Position position)
{
  if (position.isPieceStand())
    return "";
  const int x = position.x(), y = position.y();
  return StandardCharacters::suji[x] + StandardCharacters::dan[y];
}

const std::string osl::record::ki2::show(Ptype ptype)
{
  return StandardCharacters().kanji(ptype);
}

const std::string osl::record::ki2::showPromote(bool promote)
{
  return promote ? K_NARU : K_FUNARI;
}

const std::string osl::record::ki2::show(Position cur, Position prev)
{
  if (cur == prev)
    return K_ONAZI;
  return show(cur);
}

const std::string osl::record::ki2::show(Move m, const NumEffectState& state,
					 Move prev)
{
  std::string ret = (m.player() == BLACK) ? K_BLACK_SIGN : K_WHITE_SIGN;
  const Position from = m.from(), to = m.to();
  if (from.isPieceStand()) {
    ret += show(to) + show(m.ptype());
    if (state.effectBit(m.player(), m.ptype(), to).any())
      ret += K_UTSU;
    return ret;
  }
  ret += prev.isNormal() && (to == prev.to())
    ? K_ONAZI : show(to);
  mask_t pieces = state.effectBit(m.player(), m.ptype(), to);
  const int count = pieces.countBit();
  if (count >= 2) {
    if (count == 2) {
      int other = pieces.takeOneBit();
      if (other == state.getPieceOnBoard(from).number())
	other = pieces.takeOneBit();
      const Piece p = state.getPieceOf(other);
      if (from.y() != p.position().y()) {
	if (from.y() != to.y()) {
	  if ((to.y() - from.y())*playerToMul(m.player()) > 0)
	    ret += K_UE;
	  else
	    ret += K_HIKU;
	}
	else {
	  ret += K_YORU;
	}
      }
      else {
	if (from.x() == to.x())
	  ret += K_SUGU;
	else if ((to.x() - from.x())*playerToMul(m.player()) > 0)
	  ret += K_MIGI;
	else
	  ret += K_HIDARI;
      }
    }
    else {
      // TODO: http://www.shogi.or.jp/faq/kihuhyouki.html
      ret += "(" + show(from) + ")";
    }
  }
  ret += show(m.oldPtype());
  if (m.isPromote()
      || to.canPromote(m.player()) || from.canPromote(m.player())) {
    ret += showPromote(m.isPromote());
  }
  return ret;
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
