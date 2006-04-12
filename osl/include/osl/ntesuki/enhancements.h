/* enhancement.h
 */
#ifndef _NTESUKI_ENHANCEMENTS_H
#define _NTESUKI_ENHANCEMENTS_H
//#define DUAL_LAMBDA
//#define PASS_ON_ATTACK
#define GHI_WORKAROUND
#define NTESUKI_LIMIT 2

//#define GYAKUOUTE_LIMIT	4
/* 409600 nodes at root node for MTDF
 * (/ 40960 8) => 5120
 *  cf. 1600 for brinkmate searcher
 */
//#define READ_ATTACK_BACK_LIMIT 5120
//#define ATTACK_BACK_BACK_GIVE_PIECE
#define DELAY_CHECK_DEFENSE
#define NO_CHECK_DEFENSE

#define DELAY_NON_PASS
#define PASS_SIMULATION

//#define ISSHOGI_PROPAGATE_ORACLE_ATTACK
//#define ISSHOGI_PROPAGATE_ORACLE_DEFENSE
//#define READ_LESS_NTESUKI_FIRST_NODE_COUNT 100000000

//#define ITERATIVE_WIDENING
//#define PN_BASED_WIDENING

#define NTESUKI_COST_NON_CHECK 2
#define NTESUKI_READ_ONE_MOVE 1
//#define KISHIMOTO_STEP_COST
//#define READ_ATTACK_MOVES_ONLY
//#define SIMULATE_SIBLINGS_SUCCESS
//#define SIMULATE_SIBLINGS_FAIL

#define USE_DOMINANCE
#define DELAY_INTERPOSE
#define DELAY_NOPROMOTE
#define PAWN_CHECKMATE_SENSITIVE
//#define NTESUKI_USE_FIXED_CHECKMATE 5


/* constraints
 */
#ifdef PN_BASED_WIDENING
# ifndef ITERATIVE_WIDENING
#  error PN_BASED_WIDENING must be used with ITERATIVE_WIDENING
# endif
#endif

//must use with delay DELAY_CHECK_DEFENSE
#ifdef NO_CHECK_DEFENSE
#ifndef DELAY_CHECK_DEFENSE
#error   NO_CHECK_DEFENSE must be used with DELAY_CHECK_DEFENSE
#endif
#endif

//must use with delay NO_CHECK_DEFENSE
#ifdef GYAKUOUTE_LIMIT
#ifndef NO_CHECK_DEFENSE
#error   GYAKUOUTE_LIMIT must be used with NO_CHECK_DEFENSE
#endif
#endif

//must use with delay NO_CHECK_DEFENSE
#ifdef READ_ATTACK_BACK_LIMIT
#ifndef NO_CHECK_DEFENSE
#error   READ_ATTACK_BACK_LIMIT must be used with NO_CHECK_DEFENSE
#endif
#endif

//both gyakuoute limit and attack back limit should not be used
#ifdef GYAKUOUTE_LIMIT
#ifdef READ_ATTACK_BACK_LIMIT
#warning   GYAKUOUTE_LIMIT should not be used with READ_ATTACK_BACK_LIMIT
#endif
#endif

#ifdef DELAY_NOPROMOTE
#ifndef PAWN_CHECKMATE_SENSITIVE
#error DELAY_NOPROMOTE muts be used with PAWN_CHECKMATE_SENSITIVE
#endif
#endif

#endif /* _NTESUKI_ENHANCEMENTS_H */
