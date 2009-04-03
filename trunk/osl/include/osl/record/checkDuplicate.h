#ifndef _OSL_RECORD_CHECK_DUPLICATE_H
#define _OSL_RECORD_CHECK_DUPLICATE_H

#include "osl/move.h"
#include "osl/ptype.h"
#include "osl/hash/hashKey.h"
#include "osl/stl/vector.h"
#include "osl/stl/hash_map.h"

#include <deque>

namespace osl
{
  namespace record
  {
    /**
     * Container of moves to check duplicated games.
     */
    class CheckDuplicate
    {
      typedef std::deque<osl::vector<osl::Move> > moves_t;
      typedef hash_map<osl::hash::HashKey, moves_t> keymap_t;
      /** container of moves */
      keymap_t keys;
      /** couter for registing (trials) */
      size_t regist_counter;
      /** counter for hash matches with different moves */
      size_t duplicated_hash_counter;
      /** counter for exact matches of moves */
      size_t duplicated_moves_counter;

    public:
      static osl::hash::HashKey getLastState(const osl::vector<osl::Move>& moves);

      /**
       * Result type of checking duplicates.
       */
      enum DUPLICATE_RESULT
      {
        NO_DUPLICATE    = 0,
        HASH_DUPLICATE  = 1,
        MOVES_DUPLICATE = 2
      };

      /**
       * Constructor
       */
      CheckDuplicate()
        : regist_counter(0),
          duplicated_hash_counter(0), 
          duplicated_moves_counter(0)
      {}

      /**
       * Insert a key if the key is new. The key is the last state of the
       * moves.
       *
       * @param moves 
       * @return false if (i) the key is new or (ii) duplicated with 
       * different moves; true if the moves are exactly found in this
       * container. 
       */
      DUPLICATE_RESULT regist(const osl::vector<osl::Move>& moves);
      
      /**
       * Output the result
       */
      void print(std::ostream& out) const;

      /**
       * Return a couter of registings (trials)
       */
      size_t getRegists() const
      { return regist_counter; }

      /**
       * Return a counter of duplicated ending states. The moves may or may
       * not match.
       */
      size_t getDuplicatedHash() const
      { return duplicated_hash_counter; }

      /**
       * Return a counter of duplicated moves. The moves are exactly same.
       */
      size_t getDuplicatedMoves() const
      { return duplicated_moves_counter; }

    private:
      /**
       * Insert a key if the key is new.
       *
       * @param key a hash key of the last state of the moves
       * @param moves 
       * @return false if (i) the key is new or (ii) duplicated with 
       * different moves; true if the moves are exactly found in this
       * container. 
       */
      DUPLICATE_RESULT regist(const osl::hash::HashKey& key, 
                              const osl::vector<osl::Move>& moves);
    };

  } // namespace record
} // namespace osl


#endif /* _OSL_RECORD_CHECK_DUPLICATE_H */

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
