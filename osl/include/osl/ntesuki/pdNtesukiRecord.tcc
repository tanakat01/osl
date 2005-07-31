#include "pdNtesukiRecord.h"
#include "osl/checkmate/fixedDepthSearcher.h"
#include "osl/checkmate/fixedDepthSearcher.tcc"
#include "osl/checkmate/libertyEstimator.h"
#include "osl/threatmate/richPredictor.h"
#include "osl/threatmate/kfendPredictor.h"
#include "osl/effect_util/effectUtil.h"
#include "osl/checkmate/pawnCheckmateMoves.h"

#define PAWN_CHECKMATE_SENSITIVE
#define DELAY_INTERPOSE

template <osl::Player P>
void
osl::ntesuki::PdNtesukiRecord::
propagate_proof(int pass_left)
{
  for (RecordList::iterator it = same_board_list->begin();
       it != same_board_list->end(); it++)
  {
    if (it->isBetterFor<P>(this))
    {
      if (!it->getValue<P>(pass_left).isFinal())
      {
	it->setResult<P>(pass_left, getValue<P>(pass_left),
			 getBestMove<P>(pass_left), this, false);
	return;
      }
      assert(it->getValue<P>(pass_left).isCheckmateSuccess());
    }
  }
}

template <osl::Player P>
void
osl::ntesuki::PdNtesukiRecord::
propagate_disproof(int pass_left)
{
  for (RecordList::iterator it = same_board_list->begin();
       it != same_board_list->end(); it++)
  {
    if (this->isBetterFor<P>(&(*it)))
    {
      if (!it->getValue<P>(pass_left).isFinal())
      {
	it->setResult<P>(pass_left, getValue<P>(pass_left),
			 getBestMove<P>(pass_left), this, false);
	return;
      }
      assert(it->getValue<P>(pass_left).isCheckmateFail());
    }
  }
}

namespace osl
{
  namespace ntesuki
  {
    template <class NumEffectState>
    Ptype getCheapestDrop(Player turn, const NumEffectState& state)
    {
      if (state.hasPieceOnStand(turn, PAWN))
	return PAWN;
      if (state.hasPieceOnStand(turn, LANCE))
	return LANCE;
      if (state.hasPieceOnStand(turn, KNIGHT))
	return KNIGHT;
      if (state.hasPieceOnStand(turn, SILVER))
	return SILVER;
      if (state.hasPieceOnStand(turn, GOLD))
	return GOLD;
      if (state.hasPieceOnStand(turn, BISHOP))
	return BISHOP;
      if (state.hasPieceOnStand(turn, ROOK))
	return ROOK;
      return PTYPE_EMPTY;
    }
    template <class NumEffectState>
    Ptype getSecondCheapestDrop(Player turn, const NumEffectState& state,
				Ptype cheapest)
    {
      if (cheapest == PAWN)
      {
	if (state.hasPieceOnStand(turn, LANCE))
	  return LANCE;
	if (state.hasPieceOnStand(turn, KNIGHT))
	  return KNIGHT;
	if (state.hasPieceOnStand(turn, SILVER))
	  return SILVER;
	if (state.hasPieceOnStand(turn, GOLD))
	  return GOLD;
	if (state.hasPieceOnStand(turn, BISHOP))
	  return BISHOP;
	if (state.hasPieceOnStand(turn, ROOK))
	  return ROOK;
      }
      return PTYPE_EMPTY;
    }
  }
}

/* - まず一手詰みがあるかどうか調べる
 * - ない場合は手生成をして，各手に関してコスト予想関数を呼び出す
 */
template <osl::Player P>
void osl::ntesuki::PdNtesukiRecord::
setUpAttackNode(NumEffectState& state,
		NtesukiAttackMoveGenerator *gam,
		bool generate_move)
{
  const Player attacker = P;
  const Player O = PlayerTraits<P>::opponent;

  ntesuki_assert(moves<attacker>().empty());

  //first see if we have an immediate checmate
  Move check_move;
  FixedDepthSearcher fixed_searcher(state);
  if (!EffectUtil::isKingInCheck(P, state) &&
      fixed_searcher.hasCheckmateMove<P>(2 ,check_move).isCheckmateSuccess())
  {
    NtesukiMove& best_move = moves<P>().add(check_move);
    best_move.setCheck();
    best_move.setImmediateCheckmate<P>();

    moves<O>().addAttackBack(this);

    setResult<P>(0, ProofDisproof::Checkmate(),
		 &best_move, NULL, false);

    return;
  }

  if (!generate_move) return;

  //generate moves
  gam->generateSlow(P, state, moves<attacker>());
  for (NtesukiMoveList::iterator move_it = moves<attacker>().begin();
       move_it != moves<attacker>().end(); move_it++)
  {
    const Move move = move_it->getMove();

    unsigned int proof, disproof;
    checkmate::LibertyEstimator::attackH(P, state, move_it->getMove(),
					 proof, disproof);
    
    move_it->setHEstimates(proof, disproof);
    move_it->setThreatmateProb(threatmate::RichPredictor().predict(state, move_it->getMove()));
    //move_it->setThreatmateProb(KfendPredictor::predict(state, move_it->getMove()) ? 1.0 : 0.0);
#ifdef PAWN_CHECKMATE_SENSITIVE
    const Position from = move.from();
    const Position to = move.to();
    const Ptype ptype = move.ptype();

    if (from.isOnBoard() &&
	PawnCheckmateMoves::effectiveOnlyIfPawnCheckmate<P>(ptype, from, to))
    {
      move_it->setNoPromote();
    }
#endif
  }
  std::fill(isntesuki<P>().begin(), isntesuki<P>().end(), 100);
}


template <osl::Player P>
void osl::ntesuki::PdNtesukiRecord::
setUpDefenseNode(NumEffectState& state,
		 NtesukiDefenseMoveGenerator *gdm,
		 const Position& last_to)
{
  const Player attacker = PlayerTraits<P>::opponent;
  const Player O = PlayerTraits<P>::opponent;

  ntesuki_assert(moves<attacker>().empty());
  //first see if we have an immediate checmate
  Move check_move;
  FixedDepthSearcher fixed_searcher(state);
  if (!EffectUtil::isKingInCheck(P, state) &&
      fixed_searcher.hasCheckmateMove<P>(2 ,check_move).isCheckmateSuccess())
  {
    NtesukiMove& best_move = moves<P>().add(check_move);
    best_move.setCheck();
    best_move.setImmediateCheckmate<P>();

    moves<O>().addAttackBack(this);

    setResult<P>(0, ProofDisproof::Checkmate(),
		 &best_move, NULL, false);

    return;
  }

  gdm->generateSlow(P, state, moves<attacker>(), last_to);
#ifdef DELAY_INTERPOSE
  const Ptype cheapest = getCheapestDrop(P, state);
  const Ptype secondCheapest = getSecondCheapestDrop(P, state, cheapest);
#endif

  for (NtesukiMoveList::iterator move_it = moves<attacker>().begin();
       move_it != moves<attacker>().end(); move_it++)
  {
    const Move move = move_it->getMove();

    unsigned int proof, disproof;
    checkmate::LibertyEstimator::defenseH(attacker,
					  state,
					  move_it->getMove(),
					  proof,
					  disproof);
    move_it->setHEstimates(proof, disproof);
#ifdef DELAY_INTERPOSE
    const Position from = move.from();
    const Position to = move.to();
    const Ptype ptype = move.ptype();
    if ((from.isPieceStand() &&
	 ((ptype != cheapest)
	  && (ptype != secondCheapest))
	 || ((! state.hasEffectBy(P, to))	// 自分の利きがない
	     && (! state.hasMultipleEffectBy(alt(P), to))))// 焦点でもない
	||
	((ptype != KING)
	 && (move.capturePtype() == PTYPE_EMPTY)
	 && (! state.hasMultipleEffectBy(P, to))))
      move_it->setInterpose();
#endif
  }

  if (!EffectUtil::isKingInCheck(P, state))
  {
    NtesukiMove pass = NtesukiMove(Move::PASS(P));
    pass.setHEstimates(1, 1);
    moves<attacker>().push_front(pass);
    NtesukiMove attack_back = NtesukiMove::ATTACK_BACK();
    attack_back.setRecord(this);
    attack_back.setHEstimates(1, 1);
    moves<attacker>().push_front(attack_back);
  }
}

struct
DifferentMove
{
  const osl::ntesuki::NtesukiMove* move;

  DifferentMove(const osl::ntesuki::NtesukiMove* move)
    :move(move) {}

  bool operator()(const osl::ntesuki::NtesukiMove& m)
  {
    return m.getMove() != move->getMove();
  }
};

template <osl::Player P>
void
osl::ntesuki::PdNtesukiRecord::
setFinal(int i,
	 const PdNtesukiResult& r,
	 const NtesukiMove *m,
	 const PdNtesukiRecord* d)
{
  const Player O = PlayerTraits<P>::opponent;

  if (r.isCheckmateSuccess())
  {
    for (unsigned int j = i; j < SIZE; j++)
    {
      values<P>   ()[j] = r;
      best_move<P>()[j] = m;
      dominator<P>()[j] = d;
      
      if (!values<O>()[j].isCheckmateFail())
      {
	ntesuki_assert(!values<O>()[j].isCheckmateSuccess());
	
	if (d)
	{
	  ntesuki_assert(d->getValue<O>(j).isCheckmateFail());
	  values<O>   ()[j] = d->getValue<O>(j);
	  dominator<O>()[j] = d;
	  best_move<O>()[j] = const_cast<NtesukiMove*>(d->getBestMove<O>(j));
	}
	else
	{
	  values<O>   ()[j] = ProofDisproof::AttackBack();
	  dominator<O>()[j] = NULL;
	  NtesukiMove& move_ab = moves<O>().addAttackBack(this);
	  move_ab.setCheckmateFail<O>(j);
	  best_move<O>()[j] = &move_ab;
	}
      }
    }

#ifdef USE_DOMINANCE
    if (!d)
    {
      propagate_proof<P>(i);
    }
#endif
    
    //collect garbage
    if (turn() == P)
    {
      DifferentMove different_move(best_move<P>()[i]);
      moves<P>().remove_if(different_move);
    }
  }
  else //fail
  {
    values<P>()[i] = r;
    best_move<P>()[i] = m;
    dominator<P>()[i] = d;

#ifdef USE_DOMINANCE
    if (!d)
    {
      propagate_disproof<P>(i);
    }
#endif

    //collect garbage
    if (turn() != P)
    {
      for (NtesukiMoveList::iterator move_it = moves<P>().begin();
	   move_it != moves<P>().end(); move_it++)
      {
	bool not_best_move = true;
	for (size_t i = 0; i < SIZE; i++)
	{
	  if (&(*move_it) != best_move<O>()[i]) not_best_move = false;
	}

	if (not_best_move)
	{
	  move_it->clearRecord();
	}
      }
    }
  }
}

/* set result
 *  also propagte values to deeper threats if checkmate success
 *  P is the attacker
 */
template <osl::Player P>
void
osl::ntesuki::PdNtesukiRecord::
setResult(int i,
	  const PdNtesukiResult& r,
	  const NtesukiMove *m,
	  const PdNtesukiRecord* d,
	  bool bs)
{
  if(values<P>()[i].isFinal())
  {/* TODO something that should dissapear,
    * as this is a result of a loop losing pieces
    */
    ntesuki_assert(dominator<P>()[i]);
    return;
  }

  ntesuki_assert(!values<P>()[i].isFinal());
  ntesuki_assert(!best_move<P>()[i]);
  ntesuki_assert(!dominator<P>()[i]);

  by_simulation = bs;

  if (r.isFinal())
  {
    value_before_final = values<P>()[i];//remember the last pdp for latter use
    setFinal<P>(i, r, m, d);
  }
  else
  {
    values<P>()[i] = r;
    best_move<P>()[i] = m;
    dominator<P>()[i] = d;
  }
  
#ifndef NDEBUG
  if (by_simulation) ntesuki_assert(r.isFinal());

  if (m)
  {
    ntesuki_assert(r.isFinal());
    ntesuki_assert(m->getRecord() || m->isImmediateCheckmate() || d);
    if (m->isAttackBack()) ntesuki_assert(r == ProofDisproof::AttackBack());
  }

  if (d)
  {
    ntesuki_assert(r.isFinal());
  }

  if (key.turn() == P &&
      values<P>()[i].isCheckmateSuccess())
  {
    ntesuki_assert(m);
  }
  else if (key.turn() != P &&
	   values<P>()[i].isCheckmateFail())
  {
    ntesuki_assert(m);
  }
#endif
}

/* see if we can set values from sameboardlist
 */
template <osl::Player P>
bool
osl::ntesuki::PdNtesukiRecord::
isBetterFor(PdNtesukiRecord* record)
{
  const PieceStand& mystand = key.getPieceStand();
  const PieceStand& opstand = record->key.getPieceStand();

  if (mystand == opstand) return false;
  return mystand.hasMoreThan<P>(opstand);
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
