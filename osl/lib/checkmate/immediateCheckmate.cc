/* immediateCheckmate.cc
 */

#include "osl/checkmate/immediateCheckmate.tcc"

using namespace osl;
using namespace osl::checkmate;

bool osl::checkmate::ImmediateCheckmate::
hasCheckmateDrop(Player pl,NumEffectState const& state)
{
  if(pl==BLACK)
    return hasCheckmateDrop<BLACK>(state);
  else
    return hasCheckmateDrop<WHITE>(state);

}
bool osl::checkmate::ImmediateCheckmate::
hasCheckmateDrop(Player pl,NumEffectState const& state,Move& bestMove)
{
  if(pl==BLACK)
    return hasCheckmateDrop<BLACK>(state,bestMove);
  else
    return hasCheckmateDrop<WHITE>(state,bestMove);
}

bool osl::checkmate::ImmediateCheckmate::
hasCheckmateMove(Player pl,NumEffectState const& state)
{
  if(pl==BLACK)
    return hasCheckmateMove<BLACK>(state);
  else
    return hasCheckmateMove<WHITE>(state);

}
bool osl::checkmate::ImmediateCheckmate::
hasCheckmateMove(Player pl,NumEffectState const& state,Move& bestMove)
{
  if(pl==BLACK)
    return hasCheckmateMove<BLACK>(state,bestMove);
  else
    return hasCheckmateMove<WHITE>(state,bestMove);
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:

