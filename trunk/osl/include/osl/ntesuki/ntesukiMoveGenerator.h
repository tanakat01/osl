/* ntesukiMoveGenerator.h
 */
#ifndef _NTEUSKI_MOVE_GENERATOR_H
#define _NTEUSKI_MOVE_GENERATOR_H

#include "osl/utility/legalMoves.h"
#include "osl/utility/noMoves.h"
#include "osl/move_generator/escape.h"
#include "osl/moveVector.h"
#include "osl/position.h"

namespace osl {
  namespace ntesuki {

    /**
     * ntesuki で使う move generator の base class.
     * このクラスを継承して
     */
    template <typename state_t>
    struct
    NtesukiMoveGenerator
    {
      static void generate(const state_t& state,
		    osl::MoveVector& moves,
		    osl::Position lastTo);
      virtual ~NtesukiMoveGenerator();
    };


    /**
     * 主にテストで使うための move generator. 全ての手を生成する.
     */
    template <typename state_t>
    struct
    GetAllMoves : public NtesukiMoveGenerator<state_t>
    {
      static void generate(const state_t& state,
		    osl::MoveVector& moves,
		    osl::Position lastTo)
      {
	utility::LegalMoves::generate(state, moves);
      }
    };
    
    /**
     * 主にテストで使うための move generator. 手を生成しない.
     */
    template <typename state_t>
    struct
    GetNoMoves : public NtesukiMoveGenerator<state_t>
    {
      static void generate (const state_t& state,
		     osl::MoveVector& moves,
		     osl::Position lastTo)
      {
	return;
      }
    };
  };
};
#endif /* _NTEUSKI_MOVE_GENERATOR_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
