/* facade.h
 */
#ifndef _FACADE_H
#define _FACADE_H

extern "C" {
  // size of move must be at least 8
  extern int checkmate_attack(const char *state, int& limit, char *move);
  extern int checkmate_escape(const char *state, int limit);
  extern int search(const char *state, int seconds, int verbose, char *move);
}

#endif /* _FACADE_H */
// ;;; Local Variables:
// ;;; mode:c
// ;;; c-basic-offset:2
// ;;; End:
