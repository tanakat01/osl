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
    struct
    GetAttackMoves
    {
      static void generate(const HashEffectState& state,
			   osl::MoveVector& moves,
			   osl::Position lastTo)
      {
	utility::LegalMoves::generate(state, moves);
      }
    };
    
    struct
      GetDefenseMoves
    {
      static void generate (const HashEffectState& state,
			    osl::MoveVector& moves,
			    osl::Position lastTo)
      {
	return;
      }
    };
  };
};

#endif /* _NTEUSKI_MOVE_GENERATOR_H */
