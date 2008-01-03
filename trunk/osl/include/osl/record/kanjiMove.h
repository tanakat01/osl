/* kajiMove.h
 */
#ifndef _KANJIMOVE_H
#define _KANJIMOVE_H

#include "osl/ptype.h"
#include "osl/position.h"
#include "osl/move.h"
#include "osl/stl/hash_map.h"
#include "osl/state/numEffectState.h"
#include <string>
#include <list>
#include <boost/functional/hash.hpp>

namespace osl
{
  namespace state
  {
    class SimpleState;
  }
  namespace record
  {
    /**
     * Parse kanji records such as "£·Ï»Êâ", the style of which is 
     * generally used to write Shogi records in Japanese.
     */
    class KanjiMove
    {
    public:
      KanjiMove();
      ~KanjiMove() {}

      /**
       * Convert a Japanese string (one token) to a move object
       */
      const osl::Move strToMove(const std::string&, 
                                const osl::NumEffectState& state, 
                                const Move& last_move) const;
      void setVerbose(bool verbose) {this->verbose = verbose;}
    private:
      typedef std::list<osl::Move> found_moves_t;
      void selectCandidates(found_moves_t& found, 
                            std::string& str, 
                            const Position& to_pos,
                            const Player& player) const;
      const static std::string BLACK_SIGN;
      const static std::string WHITE_SIGN;
      mutable osl::hash_map<const std::string, Position, boost::hash<const std::string> > str2position;
      mutable osl::stl::hash_map<const std::string, osl::Ptype, boost::hash<const std::string> > str2piece;
      bool verbose;
    };

  } // record
} // osl

#endif /* _KANJIMOVE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
