#include "pdNtesukiRecord.h"
#include "osl/checkmate/fixedDepthSearcher.h"
#include "osl/checkmate/fixedDepthSearcher.tcc"
#include "osl/checkmate/libertyEstimator.h"
#include "osl/threatmate/richPredictor.h"
#include "osl/threatmate/kfendPredictor.h"
#include "osl/effect_util/effectUtil.h"
#include "osl/checkmate/pawnCheckmateMoves.h"
#include "osl/effect_util/unblockableCheck.h"
#include "osl/pieceStand.h"

template <osl::Player P>
void
osl::ntesuki::PdNtesukiRecord::
propagate_proof(int pass_left)
{
  for (RecordList::iterator it = same_board_list->begin();
       it != same_board_list->end(); it++)
  {
    if (&(*it) == this)
    {
      continue;
    }
    if (it->isDominatedByProofPieces<P>(this, pass_left))
    {
      if (!it->getValue<P>(pass_left).isFinal())
      {
	TRY_DFPN;
	PieceStand ps = getPDPieces<P>(pass_left);
	it->setResult<P>(pass_left, getValue<P>(pass_left),
			 getBestMove<P>(pass_left), this, false,
			 &ps);
	CATCH_DFPN;
      }
      else
      {
	if (!it->getValue<P>(pass_left).isCheckmateSuccess())
	{
#ifdef DEBUG
	  std::cerr << <"for " < P << "\tat pass_left:" << pass_left << "\tcontradiction occured\n" << *it << *this;
	  ntesuki_assert(pass_left >0 ||
			 it->getValue<P>(pass_left) == ProofDisproof::LoopDetection() ||
			 getValue<P>(pass_left) == ProofDisproof::LoopDetection());
#endif
	}
      }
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
    if (&(*it) == this)
    {
      continue;
    }
    if (it->isDominatedByDisproofPieces<P>(this, pass_left))
    {
      if (!it->getValue<P>(pass_left).isFinal())
      {
	TRY_DFPN;
	PieceStand ps = getPDPieces<P>(pass_left);
	it->setResult<P>(pass_left, getValue<P>(pass_left),
			 getBestMove<P>(pass_left), this, false,
			 &ps);
	CATCH_DFPN;
      }
      else
      {
	if (!it->getValue<P>(pass_left).isCheckmateFail())
	{
#ifdef DEBUG
	  std::cerr << <"for " < P << "\tat pass_left:" << pass_left << "\tcontradiction occured\n" << *it << *this;
	  ntesuki_assert(it->getValue<P>(pass_left) == ProofDisproof::LoopDetection() ||
			 getValue<P>(pass_left) == ProofDisproof::LoopDetection());
#endif
	}
      }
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
void
osl::ntesuki::PdNtesukiRecord::
setUpAttackNode(NumEffectState& state,
		NtesukiMoveGenerator *mg,
		bool generate_move)
{
  ntesuki_assert(moves.empty());

  //first see if we have an immediate checmate
  Move check_move;
  FixedDepthSearcher fixed_searcher(state);
  PieceStand proof_pieces;

#ifdef NTESUKI_USE_FIXED_CHECKMATE
  if (!EffectUtil::isKingInCheck(P, state) &&
      !by_fixed<P>())
  {
    PdNtesukiResult result_fixed = fixed_searcher.attack<P, true, false>(NTESUKI_USE_FIXED_CHECKMATE,
									 check_move, proof_pieces);
    if (result_fixed.isCheckmateSuccess())
    {
      NtesukiMove* best_move = moves.add(check_move);
      best_move->setCheck();
      best_move->setImmediateCheckmate<P>();

      TRY_DFPN;
      setResult<P>(0, result_fixed,
		   best_move, NULL, false, &proof_pieces);
      CATCH_DFPN;
      by_fixed<P>() = true;
      return;
    }
    else if (result_fixed.isCheckmateFail())
    {
      const Player O = PlayerTraits<P>::opponent;
      PieceStand disproof_pieces = getPieceStand<O>();
      TRY_DFPN;
      setResult<P>(0, result_fixed,
		   NULL, NULL, false, &disproof_pieces);
      CATCH_DFPN;
      by_fixed<P>() = true;
    }
    else
    {
      TRY_DFPN;
      setResult<P>(0, result_fixed,
		   NULL, NULL, false);
      CATCH_DFPN;
      TRY_DFPN;
      setResult<P>(1, ProofDisproof(1, result_fixed.disproof()),
		   NULL, NULL, false);
      CATCH_DFPN;
      by_fixed<P>() = true;
    }
  }
#endif
  
  if (!generate_move) return;

  /* 王手がかかっていないときは，相手の手番の即詰は失敗している.
   */
  const bool under_attack = EffectUtil::isKingInCheck(P, state);
  const Player O = PlayerTraits<P>::opponent;
  if (!under_attack)
  {
    values<O>()[0] = ProofDisproof::NoCheckmate();
  }
  else
  {
    for (size_t i = 0; i < SIZE; ++i)
    {
      setNtesuki<O>(i);
    }
  }

  //generate moves
  mg->generateSlow(P, state, moves);
  for (NtesukiMoveList::iterator move_it = moves.begin();
       move_it != moves.end(); move_it++)
  {
    const Move move = move_it->getMove();
    if (move_it->isPass())
    {
      move_it->setHEstimates(1, 1);
      move_it->setCEstimates(0, 0);
      continue;
    }

    unsigned int proof, disproof;
    checkmate::LibertyEstimator::attackH(P, state, move,
					 proof, disproof);
    move_it->setHEstimates(proof, disproof);
#ifdef NTESUKI_COST_NON_CHECK
    if (!move_it->isCheck()) move_it->setCEstimates(NTESUKI_COST_NON_CHECK,
						    NTESUKI_COST_NON_CHECK);
#endif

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
}

/* !!! attacker を引数として渡す？統一すべし
 */
template <osl::Player P>
void
osl::ntesuki::PdNtesukiRecord::
setUpDefenseNode(NumEffectState& state,
		 NtesukiMoveGenerator *mg)
{
  const Player attacker = PlayerTraits<P>::opponent;

  ntesuki_assert(moves.empty());
  //first see if we have an immediate checmate
#ifdef NTESUKI_USE_FIXED_CHECKMATE
  Move check_move;
  FixedDepthSearcher fixed_searcher(state);
  PieceStand proof_pieces;

  if (!EffectUtil::isKingInCheck(P, state) &&
      !by_fixed<P>())
  {
    PdNtesukiResult result_fixed = fixed_searcher.attack<P, true, false>(NTESUKI_USE_FIXED_CHECKMATE,
									 check_move, proof_pieces);
    if (result_fixed.isCheckmateSuccess())
    {
      NtesukiMove* best_move = moves.add(check_move);
      best_move->setCheck();
      best_move->setImmediateCheckmate<P>();
    
      TRY_DFPN;
      setResult<P>(0, result_fixed,
		   best_move, NULL, false, &proof_pieces);
      CATCH_DFPN;
      by_fixed<P>() = true;
    
      return;
    }
    else if (result_fixed.isCheckmateFail())
    {
      const Player O = PlayerTraits<P>::opponent;
      PieceStand disproof_pieces = getPieceStand<O>();
      setResult<P>(0, result_fixed,
		   NULL, NULL, false, &disproof_pieces);
      by_fixed<P>() = true;
    }
    else
    {
      setResult<P>(0, result_fixed,
		   NULL, NULL, false);
      setResult<P>(1, ProofDisproof(1, result_fixed.disproof()),
		   NULL, NULL, false);
    }
  }
#endif

  /* 王手がかかっていないときは，相手の手番の即詰は失敗している.
   */
  const bool under_attack = EffectUtil::isKingInCheck(P, state);
  const Player O = PlayerTraits<P>::opponent;
  if (!under_attack)
  {
    values<O>()[0] = ProofDisproof::NoCheckmate();
  }
  else
  {
    for (size_t i = 0; i < SIZE; ++i)
    {
      setNtesuki<O>(i);
    }
  }
  
  mg->generateSlow(P, state, moves);
#ifdef DELAY_INTERPOSE
  const Ptype cheapest = getCheapestDrop(P, state);
  const Ptype secondCheapest = getSecondCheapestDrop(P, state, cheapest);
#endif

  for (NtesukiMoveList::iterator move_it = moves.begin();
       move_it != moves.end(); move_it++)
  {
    const Move move = move_it->getMove();

    if (move_it->isPass())
    {
      move_it->setHEstimates(1, 1);
      move_it->setCEstimates(0, 0);
      continue;
    }

    unsigned int proof, disproof;
    checkmate::LibertyEstimator::defenseH(attacker,
					  state,
					  move,
					  proof,
					  disproof);
    move_it->setHEstimates(proof, disproof);

#ifdef NTESUKI_COST_NON_CHECK
    if (!move_it->isCheck()) move_it->setCEstimates(NTESUKI_COST_NON_CHECK,
						    NTESUKI_COST_NON_CHECK);
#endif

#ifdef DELAY_INTERPOSE
    const Position from = move.from();
    const Position to = move.to();
    const Ptype ptype = move.ptype();
    if (from.isPieceStand())
    {
      if ((ptype != cheapest)  && (ptype != secondCheapest))
      {
	move_it->setInterpose();
      }
      else if((! state.hasEffectBy(P, to))	// 自分の利きがない
	      && (! state.hasMultipleEffectBy(alt(P), to)))// 焦点でもない
      {
	move_it->setInterpose();
      }
    }
    else if ((ptype != KING) &&
	     (move.capturePtype() == PTYPE_EMPTY) &&
	     (! state.hasMultipleEffectBy(P, to)))
    {
      move_it->setInterpose();
    }
#endif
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
osl::PieceStand
osl::ntesuki::PdNtesukiRecord::
calcProofPiecesOr(int pass_left,
		  const osl::ntesuki::NtesukiMove *m,
		  const osl::NumEffectState* state)
{
  ntesuki_assert(turn() == P);
  PieceStand proof_pieces;

  const PdNtesukiRecord* record_child = m->getRecord();
  ntesuki_assert(record_child);
  proof_pieces = record_child->getPDPieces<P>(pass_left);

  if (m->isDrop())
  {
    proof_pieces.add(m->ptype());
  }
  else if (m->getMove().capturePtype() != PTYPE_EMPTY)
  {
    proof_pieces.trySub(unpromote(m->getMove().capturePtype()));
  }
  return proof_pieces;
}

template <osl::Player P>
osl::PieceStand
osl::ntesuki::PdNtesukiRecord::
calcProofPiecesAnd(int pass_left,
		   const NumEffectState* state)
{
  const Player O = PlayerTraits<P>::opponent;
  ntesuki_assert(turn() != P);
  PieceStand proof_pieces;

  for (NtesukiMoveList::iterator move_it = moves.begin();
       move_it != moves.end(); move_it++)
  {
    const PdNtesukiRecord* record_child = move_it->getRecord();
    if (!record_child)
    {
      ntesuki_assert(move_it->isCheck() ||
		     (0 == pass_left &&
		      (!move_it->isCheck() || move_it->isNoPromote())));
      continue;
    }
    
    PieceStand proof_pieces_child = record_child->getPDPieces<P>(pass_left);
    
    proof_pieces = proof_pieces.max(proof_pieces_child);
  }
  
  /* monopolized pieces */
  ntesuki_assert(state);
  
  if (! effect_util::UnblockableCheck::isMember(O, *state))
  {
    for (unsigned int i=0; i<PieceStand::order.capacity(); ++i)
    {
      const Ptype ptype = PieceStand::order[i];
      if (!state->hasPieceOnStand(O, ptype))
      {
	const int diff = state->countPiecesOnStand(P, ptype) - proof_pieces.get(ptype);
	ntesuki_assert(diff >= 0);
	if (diff) proof_pieces.add(ptype, diff);
      }
    }
  }
  return proof_pieces;
}

template <osl::Player P>
void
osl::ntesuki::PdNtesukiRecord::
setProofPieces(int pass_left,
	       const PdNtesukiResult& r,
	       const NtesukiMove *best_move,
	       const PdNtesukiRecord* d,
	       const PieceStand* ps,
	       const NumEffectState* state)
{
  const Player O = PlayerTraits<P>::opponent;
  PieceStand proof_pieces;

  if (ps)
  {
    /* Immediate checkmate or dominance
     */
    proof_pieces = *ps;
  }
  else if (best_move)
  {
    if (best_move->isPass())
    {
      const PdNtesukiRecord *record_pass = best_move->getRecord();
      proof_pieces = record_pass->getPDPieces<P>(pass_left - 1);
    }
    else
    {
      proof_pieces = calcProofPiecesOr<P>(pass_left, best_move, state);
    }
  }
  else
  {
    /* set_proof_tree_AND
     */
    proof_pieces = calcProofPiecesAnd<P>(pass_left, state);
  }

  const PieceStand& my_stand = piece_stand<P>();
  if (!my_stand.hasMoreThan<BLACK>(proof_pieces))
  {
    std::cerr << "\nerror in proof" << P << "\n"
	      << *this
	      << proof_pieces << "\n";
    if (ps) std::cerr << *ps;
    else if (best_move) std::cerr << *best_move << "\n";
    else if (state) std::cerr << *state;
    ntesuki_assert(false);
  }

  for (unsigned int j = pass_left; j < SIZE; j++)
  {
    setPDPieces<P>(j, proof_pieces);
    setPDPieces<O>(j, proof_pieces);//for attack back
  }
}

template <osl::Player P>
void
osl::ntesuki::PdNtesukiRecord::
setDisproofPieces(int pass_left,
		  const PdNtesukiResult& r,
		  const NtesukiMove *m,
		  const PdNtesukiRecord* d,
		  const PieceStand* ps,
		  const NumEffectState* state)
{
  const Player O = PlayerTraits<P>::opponent;
  PieceStand disproof_pieces;

  if (ps)
  {
    /* Immediate checkmate or dominance
     */
    disproof_pieces = *ps;
  }
  else if (m)
  {
    if (m->isPass())
    {
      const PdNtesukiRecord *record_pass = m->getRecord();
      disproof_pieces = record_pass->getPDPieces<P>(pass_left - 1);
    }
    else
    {
      /* set_disproof_tree_OR
       */
      ntesuki_assert(turn() != P);

      const PdNtesukiRecord* record_child = m->getRecord();
      ntesuki_assert(record_child);
      disproof_pieces = record_child->getPDPieces<P>(pass_left);

      if (m->isDrop())
      {
	disproof_pieces.add(m->ptype());
      }
      else if (m->getMove().capturePtype() != PTYPE_EMPTY)
      {
	disproof_pieces.trySub(unpromote(m->getMove().capturePtype()));
      }
    }
  }
  else
  {
    /* set_disproof_tree_AND
     */
    ntesuki_assert(turn() == P);

    for (NtesukiMoveList::iterator move_it = moves.begin();
	 move_it != moves.end(); move_it++)
    {
      const PdNtesukiRecord* record_child = move_it->getRecord();
      if (!record_child)
      {
	ntesuki_assert(move_it->isPass() ||
#ifdef READ_ATTACK_MOVES_ONLY
		       !move_it->isAttack() ||
#endif
		       0 == pass_left &&
		       (!move_it->isCheck() || move_it->isNoPromote()));
	continue;
      }

      PieceStand disproof_pieces_child = record_child->getPDPieces<P>(pass_left);

      disproof_pieces = disproof_pieces.max(disproof_pieces_child);
    }

    /* monopolized pieces */
    ntesuki_assert(state);

    //if (! effect_util::UnblockableCheck::isMember(P, *state))
    if (true)
    {
      for (unsigned int i=0; i<PieceStand::order.capacity(); ++i)
      {
	const Ptype ptype = PieceStand::order[i];
	if (!state->hasPieceOnStand(P, ptype))
	{
	  const int diff = state->countPiecesOnStand(O, ptype) - disproof_pieces.get(ptype);
	  
	  if (diff < 0)
	  {
	    std::cerr << "\nerror!\n" << *this;
	    for (NtesukiMoveList::iterator move_it = moves.begin();
		 move_it != moves.end(); move_it++)
	    {
	      std::cerr << *move_it << "\n";
	      const PdNtesukiRecord* record_child = move_it->getRecord();
	      if (record_child) std::cerr << *record_child;
	    }
	  }
	  
	  ntesuki_assert(diff >= 0);
	  if (diff) disproof_pieces.add(ptype, diff);
	}
      }
    }
  }

  const PieceStand& my_stand = piece_stand<O>();
  if (!my_stand.isSuperiorOrEqualTo(disproof_pieces))
  {
    std::cerr << "\nerror in disproof" << P << "\n"
	      << *this
	      << disproof_pieces << "\n";
    if (ps) std::cerr << *ps;
    else if (m) std::cerr << *m << "\n";
    else if (state) std::cerr << *state;
    for (NtesukiMoveList::iterator move_it = moves.begin();
	 move_it != moves.end(); move_it++)
    {
      std::cerr << *move_it << "\n";
      const PdNtesukiRecord* record_child = move_it->getRecord();
      if (record_child) std::cerr << *record_child;
    }
    ntesuki_assert(false);
  }
  
  setPDPieces<P>(pass_left, disproof_pieces);
}

template <osl::Player P>
void
osl::ntesuki::PdNtesukiRecord::
setFinal(int pass_left,
	 const PdNtesukiResult& r,
	 const NtesukiMove *m,
	 const PdNtesukiRecord* d,
	 const PieceStand* ps,
	 const NumEffectState* state)
{
  const Player O = PlayerTraits<P>::opponent;

  if (r.isCheckmateSuccess())
  {
    setProofPieces<P>(pass_left, r, m, d, ps, state);

    for (unsigned int j = pass_left; j < SIZE; j++)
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
	  best_move<O>()[j] = m;
	}
      }
    }

#ifdef USE_DOMINANCE
    if (!d)
    {
      propagate_proof<P>(pass_left);
    }
#endif
    
#ifdef COLLECT_GARBAGE
    //collect garbage
    if (turn() == P)
    {
      DifferentMove different_move(best_move<P>()[pass_left]);
      moves.remove_if(different_move);
    }
#endif
  }
  else //fail
  {
    ntesuki_assert(r.isCheckmateFail());
    setDisproofPieces<P>(pass_left, r, m, d, ps, state);

    values<P>()[pass_left] = r;
    best_move<P>()[pass_left] = m;
    dominator<P>()[pass_left] = d;

    if (pass_left != 0 &&
	!(m && m->isPass()) &&
	!values<P>()[pass_left - 1].isCheckmateFail()
	)
    {
      setFinal<P>(pass_left - 1, r, m, d, ps, state);
    }

#ifdef USE_DOMINANCE
    if (!d)
    {
      propagate_disproof<P>(pass_left);
    }
#endif

#ifdef COLLECT_GARBAGE
    //collect garbage
    if (turn() != P)
    {
      for (NtesukiMoveList::iterator move_it = moves.begin();
	   move_it != moves.end(); move_it++)
      {
	bool not_best_move = true;
	for (size_t i = 0; i < SIZE; i++)
	{
	  if (&(*move_it) != best_move<O>()[pass_left]) not_best_move = false;
	}

	if (not_best_move)
	{
	  move_it->clearRecord();
	}
      }
    }
#endif
  }
}

/* set result
 *  also propagate values to deeper threats if checkmate success
 *  P is the attacker
 */
template <osl::Player P>
void
osl::ntesuki::PdNtesukiRecord::
setResult(int i,			//i tesuki
	  const PdNtesukiResult& r,	//pn/dn of this node at i
	  const NtesukiMove *m,		//best move
	  const PdNtesukiRecord* d,	//dominance
	  bool bs,			//by simulation
	  const PieceStand* ps,		//when set by fixed depth searcher
	  const NumEffectState* state)
{
  /* TODO something that should dissapear,
   * as this is a result of a loop gaining/losing pieces
   */
  ntesuki_assert(!values<P>()[i].isFinal() ||
		 dominator<P>()[i]);
  if (values<P>()[i].isFinal()) return;

  ntesuki_assert(!best_move<P>()[i]);
  ntesuki_assert(!dominator<P>()[i]);

  by_simulation = bs;

  if (r.isFinal())
  {
    value_before_final = values<P>()[i];//remember the last pdp for latter use
    setFinal<P>(i, r, m, d, ps, state);
  }
  else
  {
    values<P>()[i] = r;

    /* Dominance between lambda order */
    int order = 0;
    for (; order < i; order++)
    {
      if (values<P>()[order].disproof() >  r.disproof())
      {
	values<P>()[order] = ProofDisproof(values<P>()[order].proof(),
					   r.disproof());
      }
    }
    ++order;
    for (; order < (int)SIZE; order++)
    {
      if (values<P>()[order].disproof() <  r.disproof())
      {
	values<P>()[order] = ProofDisproof(values<P>()[order].proof(),
					   r.disproof());
      }
    }
  }
  
#ifndef NDEBUG
  if (by_simulation) ntesuki_assert(r.isFinal());

  if (m)
  {
    ntesuki_assert(r.isFinal());
    ntesuki_assert(m->getRecord() || m->isImmediateCheckmate() || d);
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
    /* ntesuki_assert(m); */
  }
#endif
}

/* See if this is dominated by the proof pieces for record
 */
template <osl::Player P>
bool
osl::ntesuki::PdNtesukiRecord::
isDominatedByProofPieces(PdNtesukiRecord* record, int pass_left)
{
  if (!record->getValue<P>(pass_left).isCheckmateSuccess()) return false;

  const PieceStand& my_stand = piece_stand<P>();
  const PieceStand& other_pp = record->getPDPieces<P>(pass_left);

  return my_stand.isSuperiorOrEqualTo(other_pp);
}

/* See if this is dominated by the disproof pieces for record
 */
template <osl::Player P>
bool
osl::ntesuki::PdNtesukiRecord::
isDominatedByDisproofPieces(PdNtesukiRecord* record, int pass_left)
{
  const Player O = PlayerTraits<P>::opponent;
  if (!record->getValue<P>(pass_left).isCheckmateFail()) return false;

  const PieceStand& my_stand = piece_stand<O>();
  const PieceStand& other_dp = record->getPDPieces<P>(pass_left);

  return my_stand.isSuperiorOrEqualTo(other_dp);
}

/* See if this dominated by record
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

/* =============================================================================
 * accessors
 */
template <osl::Player P>
const osl::ntesuki::NtesukiMoveList&
osl::ntesuki::PdNtesukiRecord::
movesForSimulation(int pass_left) const
{
  const PdNtesukiRecord* have_dominator = dominator<P>()[pass_left];
  if (have_dominator)
  {
    return have_dominator->moves;
  }
  else
  {
    return moves;
  }
}

#ifdef GHI_WORKAROUND
static bool
is_registered_loop(const osl::ntesuki::PdNtesukiRecord* record,
		   const osl::PathEncoding& path,
		   int pass_left)
{
  typedef osl::ntesuki::PathEncodingList list_t;
  const list_t& list = record->loop_path_list[pass_left];
  for (list_t::const_iterator it = list.begin(); it != list.end(); it++)
  {
    if (*it == path)
    {
      return true;
    }
  }
  return false;
}
#endif

template <osl::Player P>
const osl::ntesuki::PdNtesukiResult
osl::ntesuki::PdNtesukiRecord::
getValue(int i) const
{
  return  values<P>()[i];
}

template <osl::Player P>
const osl::ntesuki::PdNtesukiResult
osl::ntesuki::PdNtesukiRecord::
getValueWithPath(int i,
		 const PathEncoding path) const
{
  if (values<P>()[i].isFinal()) return values<P>()[i];
#ifdef GHI_WORKAROUND
  if (is_registered_loop(this, path, i))
  {
    return ProofDisproof::LoopDetection();
  }
#endif
  return values<P>()[i];
}


template <osl::Player P>
const osl::ntesuki::PdNtesukiResult
osl::ntesuki::PdNtesukiRecord::
getValueOr(int max_pass_left,
	   const PathEncoding path,
	   bool dual_lambda) const
{
  if (values<P>()[max_pass_left].isFinal()) return values<P>()[max_pass_left];
#ifdef GHI_WORKAROUND
  if (is_registered_loop(this, path, max_pass_left))
  {
    return ProofDisproof::LoopDetection();
  }
#endif

  PdNtesukiResult ret = values<P>()[max_pass_left];
  if (dual_lambda)
  {
    /* max_pass_left - 1 まで敵の PN を見て，
     * こちらの DN より小さかったら先に読む.
     */
    for (int pass_left = 0; pass_left < max_pass_left; ++pass_left)
    {
      const Player O = PlayerTraits<P>::opponent;
      const PdNtesukiResult result_opponent = values<O>()[pass_left];
      if (!result_opponent.isFinal() &&
	  result_opponent.disproof() < ret.proof())
      {
	ret = ProofDisproof(result_opponent.disproof(),
			    result_opponent.proof());
      }
    }
  }
  return  ret;
}

template <osl::Player P>
const osl::ntesuki::PdNtesukiResult
osl::ntesuki::PdNtesukiRecord::
getValueAnd(int max_pass_left,
	    const PathEncoding path) const
{
  if (values<P>()[max_pass_left].isFinal()) return values<P>()[max_pass_left];
#ifdef GHI_WORKAROUND
  if (is_registered_loop(this, path, max_pass_left))
  {
    return ProofDisproof::LoopDetection();
  }
#endif

  PdNtesukiResult ret = values<P>()[max_pass_left];
#ifdef PN_BASED_WIDENING
  unsigned int min_proof = ret.proof();
  for (int pass_left = 0; pass_left < max_pass_left; ++pass_left)
  {
    const PdNtesukiResult result = values<P>()[pass_left];
    min_proof = std::min(min_proof, ret.proof());
  }
  ret = PdNtesukiResult(min_proof, ret.disproof());
#endif
  return  ret;
}

template <osl::Player P>
const osl::ntesuki::NtesukiMove*
osl::ntesuki::PdNtesukiRecord::
getBestMove(int i) const
{
  return best_move<P>()[i];
}

template <osl::Player P>
bool
osl::ntesuki::PdNtesukiRecord::
isNtesuki(int pass_left) const
{
  return is_ntesuki<P>()[pass_left];
}

template <osl::Player P>
void
osl::ntesuki::PdNtesukiRecord::
setNtesuki(int pass_left)
{
  ntesuki_assert(false == is_ntesuki<P>()[pass_left]);
  is_ntesuki<P>()[pass_left] = true;
}

template <osl::Player P>
bool
osl::ntesuki::PdNtesukiRecord::
hasTriedPropagatedOracle(int pass_left) const
{
  return propagated_oracle<P>()[pass_left];
}

template <osl::Player P>
void
osl::ntesuki::PdNtesukiRecord::
triedPropagatedOracle(int pass_left)
{
  assert(false == propagated_oracle<P>()[pass_left]);
  propagated_oracle<P>()[pass_left] = true;
}

template <osl::Player P>
bool
osl::ntesuki::PdNtesukiRecord::
isByFixed() const
{
  return by_fixed<P>();
}

template <osl::Player P>
const osl::ntesuki::PdNtesukiRecord*
osl::ntesuki::PdNtesukiRecord::
getDominator(int i) const
{
  return dominator<P>()[i];
}

template <osl::Player P>
osl::PieceStand
osl::ntesuki::PdNtesukiRecord::
getPDPieces(int pass_left) const
{
  return pdpieces<P>()[pass_left];
}

template <osl::Player P>
void
osl::ntesuki::PdNtesukiRecord::
setPDPieces(int pass_left, const PieceStand p)
{
  pdpieces<P>()[pass_left] = p;
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
