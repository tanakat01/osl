/* oracleProverLight.tcc
 */
#include "osl/ntesuki/oracleProverLight.h"
#include "osl/checkmate/fixedDepthSearcher.h"
#include "osl/checkmate/fixedDepthSearcher.tcc"
#include "osl/ntesuki/pdNtesukiRecord.h"
#include "osl/move_classifier/safeMove.h"
#include "osl/apply_move/applyMoveWithPath.h"
#include "osl/checkmate/immediateCheckmate.h"
#include "osl/effect_util/effectUtil.h"
#include "enhancements.h"

using namespace osl;
using namespace osl::ntesuki;

/* Helper classes
 */
template <class Searcher, Player P>
class
OracleProverLight::
AttackHelper
{
  Searcher* searcher;
  const PdNtesukiRecord *record_orig;
  unsigned int pass_left;
public:
  bool result;

  AttackHelper(Searcher* searcher,
	       const PdNtesukiRecord* record_orig,
	       unsigned int pass_left)
    : searcher(searcher), record_orig(record_orig), pass_left(pass_left)
  {}

  void operator()(Position p)
  {
    const Player O = PlayerTraits<P>::opponent;
    result = (*searcher).template defense<O>(record_orig, pass_left);
  }
};
      
template <class Searcher, Player P>
class OracleProverLight::
DefenseHelper
{
  Searcher* searcher;
  const PdNtesukiRecord *record_orig;
  unsigned int pass_left;

public:
  bool result;

  DefenseHelper(Searcher* searcher,
		const PdNtesukiRecord* record_orig,
		unsigned int pass_left)
    : searcher(searcher), record_orig(record_orig), pass_left(pass_left)
  {}

  void operator()(Position p)
  {
    const Player O = PlayerTraits<P>::opponent;
    result = (*searcher).template attack<O>(record_orig, pass_left);
  }
};

/* Utility
 */

/* Still cannot see if is safe move */
template <Player P>
static bool
is_safe_move(const osl::ntesuki::OracleProverLight::state_t state,
	     const osl::Move& m,
	     int pass_left)
{
  if (!m.isValid()) return false;
  if (!state.template isValidMove(m, false)) return false;
  if (m.isDrop()) return true;
  return move_classifier::SafeMove<P>::isMember(state, m.ptype(), m.from(), m.to());
}

/* find a move from a move list */
static const NtesukiMove*
find_move(const osl::ntesuki::NtesukiMove& move,
	  const osl::ntesuki::NtesukiMoveList &moves)
{
  for (osl::ntesuki::NtesukiMoveList::const_iterator move_it = moves.begin();
       move_it != moves.end(); move_it++)
  {
    if (*move_it == move) return &(*move_it);
  }
  return NULL;
}

/* adjust the captuer ptype of a move */
template <Player P>
static osl::Move
adjustMove(const osl::ntesuki::OracleProverLight::state_t state,
	   osl::Move candidate)
{
  if (! candidate.isDrop())
  {
    const osl::Ptype existing = state.getPieceOnBoard(candidate.to()).ptype();
    candidate.setCapturePtype(existing);
  }
  return candidate;
}


/* The worker
 */

/* attack */
template <Player P>
bool
OracleProverLight::
attack(const PdNtesukiRecord* record_orig,
       const unsigned int pass_left)
{
  const Player attacker = P;
  ntesuki_assert(P == state.getTurn());

  ntesuki_assert(record_orig);
  ntesuki_assert(record_orig->getValue<attacker>(pass_left).isCheckmateSuccess());
  ntesuki_assert(record_orig->getBestMove<attacker>(pass_left));

  Move check_move;
  FixedDepthSearcher fixed_searcher(state);
#ifdef NTESUKI_USE_FIXED_CHECKMATE
  if (!EffectUtil::isKingInCheck(P, state) &&
      fixed_searcher.hasCheckmateMove<P>(NTESUKI_USE_FIXED_CHECKMATE,
					 check_move).isCheckmateSuccess())
  {
    /* Immediate Checkmate */
    return true;
  }
#endif

  /* Simulation 元が immediate checkmate ならこの先は simulate できない */
  const NtesukiMove* best_move_orig = record_orig->getBestMove<attacker>(pass_left);
  if (best_move_orig->isImmediateCheckmate())
  {
    return false;
  }

  /* n が少ないときの結果を参照 */
  if ((pass_left > 0) && 
      record_orig->getValue<attacker>(pass_left - 1).isCheckmateSuccess())
  {
    return attack<P>(record_orig, pass_left - 1);
  }

  const Move move = adjustMove<P>(state, best_move_orig->getMove());

  /* invalid move となってしまった */
  if (!is_safe_move<P>(state, move, pass_left))
  {
    return false;
  }
  const bool move_is_check = (move_classifier::PlayerMoveAdaptor<move_classifier::Check>::
			      isMember(state, move));
  /* 即詰探索中は王手のみ読む */
  if(0 == pass_left && !move_is_check)
  {
    return false;
  }

  /* 以前は check だったのが今は違ってしまった・その逆 */
  if (best_move_orig->isCheck() != move_is_check)
  {
    return false;
  }

  /* 以前の bestMove を実行 */
  const PdNtesukiRecord* record_child_orig = best_move_orig->getRecord();
  assert(record_child_orig);

  AttackHelper<OracleProverLight, P> helper(this,
					    record_child_orig,
					    pass_left);
  TRY_DFPN;
  ApplyMoveWithPath<P>::doUndoMove(state, path, move, helper);
  CATCH_DFPN;

  return helper.result;
}

/* defense */
template <Player P>
bool OracleProverLight::
defense(const PdNtesukiRecord* record_orig,
	const unsigned int pass_left)
{
  const Player attacker = PlayerTraits<P>::opponent;

  ntesuki_assert(P == state.getTurn());
  ntesuki_assert(record_orig);
  ntesuki_assert(record_orig->getValue<attacker>(pass_left).isCheckmateSuccess());

  /* 攻撃側に王手がかかっていないか調べる */
  if (EffectUtil::isKingInCheck(attacker, state))
  {
    return false;
  }

  /* 現在王手になっているかどうか */
  if ((pass_left == 0) &&
      !EffectUtil::isKingInCheck(P, state))
  {
    return false;
  }

  /* n が少ないときの結果を参照 */
  if (pass_left > 0 &&
      record_orig->getValue<attacker>(pass_left - 1).isCheckmateSuccess())
  {
    return defense<P>(record_orig, pass_left - 1);
  }

  /* 手の生成 */
  NtesukiMoveList moves;
  mg->generateSlow(P, state, moves);
  if (moves.empty()) return true;

  /* PASS を調べる */
  if (!EffectUtil::isKingInCheck(P, state) &&
      pass_left > 0)
  {
    const PdNtesukiRecord *record_pass_orig = record_orig->getPass();
    if (!record_pass_orig) return false;

    DefenseHelper<OracleProverLight, P> helper(this,
					       record_pass_orig,
					       pass_left);
    TRY_DFPN;
    ApplyMoveWithPath<P>::doUndoMoveOrPass(state, path, Move::PASS(P), helper);
    CATCH_DFPN;

    if (false == helper.result) return false;
  }//PASS

  /* 受ける手の実行 */
  const NtesukiMoveList& moves_orig = record_orig->movesForSimulation<attacker>(pass_left);

  for (NtesukiMoveList::iterator move_it = moves.begin();
       move_it != moves.end(); move_it++)
  {
    NtesukiMove& move = *move_it;
#ifdef NO_CHECK_DEFENSE
    if (move.isCheck() && pass_left > 0) continue;
#endif

    assert(move.isNormal());

    const NtesukiMove *move_orig = find_move(move, moves_orig);
    if (!move_orig ||
	move_orig->isCheck() != move.isCheck())
    {
      return false;
    }

    const PdNtesukiRecord* record_child_orig = move_orig->getRecord();
    ntesuki_assert(record_child_orig);

    DefenseHelper<OracleProverLight, P> helper(this, record_child_orig, pass_left);
    TRY_DFPN;
    ApplyMoveWithPath<P>::doUndoMove(state, path, move.getMove(), helper);
    CATCH_DFPN;
    if (false == helper.result) return false;
  }

  return true;
}

/* Publice interface
 */
template <Player P>
bool
OracleProverLight::
startFromAttack(PdNtesukiRecord* record,
		const PdNtesukiRecord* record_orig,
		const unsigned int pass_left)
{
  const Player attacker = P;
  ntesuki_assert(record);
  ntesuki_assert(record_orig);
  
  if (!record->getPieceStand<attacker>().isSuperiorOrEqualTo
      (record_orig->getPDPieces<attacker>(pass_left)))
  {
    return false;
  }

  ntesuki_assert(record_orig->getValue<attacker>(pass_left).isCheckmateSuccess());

  if (attack<P>(record_orig, pass_left))
  {
#ifndef NDEBUG
    const NtesukiMove *m = (record_orig->getBestMove<attacker>(pass_left));
    ntesuki_assert(m);
    ntesuki_assert(!m->isImmediateCheckmate());
#endif

    TRY_DFPN;
    record->setResult<attacker>(pass_left, ProofDisproof::Checkmate(),
				(record_orig->getBestMove<attacker>(pass_left)),
				record_orig, true);
    CATCH_DFPN;
    return true;
  }
  return false;
}

template <Player P>
bool
OracleProverLight::
startFromDefense(PdNtesukiRecord* record,
		 const PdNtesukiRecord* record_orig,
		 const unsigned int pass_left)
{
  const Player attacker = PlayerTraits<P>::opponent;
  ntesuki_assert(record);
  ntesuki_assert(record_orig);

  if (!record->getPieceStand<attacker>().isSuperiorOrEqualTo(record_orig->getPDPieces<attacker>(pass_left)))
  {
    return false;
  }

  ntesuki_assert(record_orig->getValue<attacker>(pass_left).isCheckmateSuccess());

  if (defense<P>(record_orig, pass_left))
  {
    TRY_DFPN;
    record->setResult<attacker>(pass_left, ProofDisproof::Checkmate(),
				record_orig->getBestMove<attacker>(pass_left),
				record_orig, true);
    CATCH_DFPN;
    return true;
  }
  return false;
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
