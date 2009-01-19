/* midgame.h
 */
#ifndef OSL_MIDGAME_H
#define OSL_MIDGAME_H

#define ADD_MIDEVAL
namespace osl
{
  /** max stages */
  const int NStages = 3;
#ifdef ADD_MIDEVAL
  /** stages acutually used */
  const int EvalStages = 3;
#else
  const int EvalStages = 2;
#endif
  const int EndgameIndex = EvalStages-1;
}

#endif /* OSL_MIDGAME_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
