/* facade.h
 */
#ifndef OSL_FACADE_H
#define OSL_FACADE_H

extern "C" {
  extern void osl_init();
  // size of move must be at least 8
  extern int checkmate_attack(const char *state, int& limit, char *move);
  extern int checkmate_escape(const char *state, int limit);
  extern int search(const char *state, int seconds, int verbose, char *move);
}

#endif /* OSL_FACADE_H */
// ;;; Local Variables:
// ;;; mode:c
// ;;; c-basic-offset:2
// ;;; End:
