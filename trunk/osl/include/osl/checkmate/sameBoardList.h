/* sameBoardList.h
 */
#ifndef _SAMEBOARDLIST_H
#define _SAMEBOARDLIST_H

#include "osl/checkmate/checkHashRecord.h"
#include "osl/checkmate/proofDisproof.h"
#include "osl/checkmate/checkAssert.h"
#ifdef CHECKMATE_DEBUG
#  include "osl/stat/ratio.h"
#endif
#include "osl/stl/slist.h"

namespace osl
{
  namespace checkmate
  {
    /**
     * 同じ盤面(持駒は異なってよい)に関する CheckHashRecord のリスト.
     * ArrayCheckHashTable や DominanceTable が使う．
     */
    class SameBoardList 
    {
    public:
      typedef slist<CheckHashRecord> list_t;
      typedef list_t::iterator iterator;
      typedef list_t::const_iterator const_iterator;
    private:
      list_t colleagues;
    public:
      ~SameBoardList();
      void clear();
      iterator begin() { return colleagues.begin(); }
      iterator end() { return colleagues.end(); }
      const_iterator begin() const { return colleagues.begin(); }
      const_iterator end()   const { return colleagues.end(); }

      bool empty() const { return colleagues.empty(); }
      size_t size() const { return colleagues.size(); }
      size_t confirmNoVisitedRecords() const;
      CheckHashRecord *find(const PieceStand& black_stand)
      {
	for (iterator p=begin(); p!=end(); ++p)
	{
	  if (p->blackStand() == black_stand)
	    return &*p;
	}
	return 0; 
      }
      const CheckHashRecord *find(const PieceStand& black_stand) const
      {
	for (const_iterator p=begin(); p!=end(); ++p)
	{
	  if (p->blackStand() == black_stand)
	    return &*p;
	}
	return 0; 
      }

      static 
      void setMoreProvable(unsigned int& proofLL, unsigned int& disproofUL,
			   const CheckHashRecord *& final_by_dominance, 
			   CheckHashRecord *& proofSimulation,
			   CheckHashRecord *& disproofSimulation,
			   CheckHashRecord& record)
      {
	// key の方が record より詰みにくい
#ifdef SAMEBOARDLIST_STAT
	static stat::Ratio ratioDom("SameBoardList: disproof by dominance");
	static stat::Ratio ratio("SameBoardList: proof by sim");
#endif
	const unsigned int p = getProof(record.proofDisproof);
	const unsigned int d = getDisproof(record.proofDisproof);
#ifdef SAMEBOARDLIST_STAT
	ratioDom.add(d == 0);
#endif
	if (d == 0)
	{
	  disproofUL = d;	// 不詰
	  if (proofLL < p)
	  {
	    proofLL = p;
	    final_by_dominance = &record;
	  }
	}
	else
	{
	  proofLL    = std::max(p, proofLL);
	  disproofUL = std::min(d, disproofUL);
#ifdef SAMEBOARDLIST_STAT
	  ratio.add(p == 0);
#endif	  
	  if (p == 0)
	    proofSimulation = &record;
	  else if (! record.twins.empty())
	    disproofSimulation = &record;
	}
      }
      static
      void setLessProvable(unsigned int& proofUL, unsigned int& disproofLL, 
			   const CheckHashRecord *& final_by_dominance,
			   CheckHashRecord *& disproofSimulation,
			   CheckHashRecord& record)
      {
#ifdef SAMEBOARDLIST_STAT
	static stat::Ratio ratioDom("SameBoardList: proof by dominance");
	static stat::Ratio ratio("SameBoardList: disproof by sim");
#endif	
	// key の方が record より詰みやすい
	const unsigned int p = getProof(record.proofDisproof);
	const unsigned int d = getDisproof(record.proofDisproof);
#ifdef SAMEBOARDLIST_STAT
	ratioDom.add(p == 0);
#endif
	if (p == 0)
	{
	  proofUL = p;		// 詰
	  if (disproofLL < d)
	  {
	    disproofLL = d;
	    final_by_dominance = &record;
	  }
	}
	else
	{
	  proofUL    = std::min(p, proofUL);
	  disproofLL = std::max(d, disproofLL);
#ifdef SAMEBOARDLIST_STAT
	  ratio.add(d == 0);
#endif	  
	  if ((! disproofSimulation)
	      && ((d == 0)
		  || (! record.twins.empty())))
	    disproofSimulation = &record;
	}
      }

      template <Player Attacker>
      CheckHashRecord *allocate(const PieceStand& black_stand,
				const PathEncoding& path,
				size_t& counter)
      {
	CheckHashRecord *result=0;
	unsigned int proofUL=PROOF_MAX; // upper limit
	unsigned int proofLL=1;	// lower limit
	unsigned int disproofUL=DISPROOF_MAX;
	unsigned int disproofLL=1;
	const CheckHashRecord *final_by_dominance = 0;
	CheckHashRecord *proofSimulation = 0, *disproofSimulation = 0;
	const CheckHashRecord *ineffectiveDropLoop = 0;
	for (list_t::iterator p=begin(); p!=end(); ++p)
	{
	  if (p->blackStand() == black_stand)
	  {
	    result = &*p;
	    if (isFinal(result->proofDisproof))
	      return result;
	    continue;
	  }
	  if (p->blackStand().template hasMoreThan<Attacker>(black_stand))
	  {
	    if (p->isVisited)	// わざわざ持駒を少なくした
	    {
	      ineffectiveDropLoop = &*p;
	      continue;
	    }
	    setMoreProvable(proofLL, disproofUL, final_by_dominance, 
			    proofSimulation, disproofSimulation, *p);
	  }
	  else if ((! p->isVisited)
		   && (black_stand.template hasMoreThan<Attacker>(p->blackStand())))
	  {
	    setLessProvable(proofUL, disproofLL, final_by_dominance, 
			    disproofSimulation, *p);
	  }
	}
	if (result)
	{
	  if (ineffectiveDropLoop)
	    result->setLoopDetection(path, ineffectiveDropLoop);
	  return result;
	}
	if (! result)
	{
	  ++counter; 
	  colleagues.push_front(CheckHashRecord(black_stand));
	  result = &colleagues.front();
	  result->sameBoards = this;
	}
	if (proofUL == 0)
	{
	  assert(disproofUL && final_by_dominance);
	  assert(disproofLL > DISPROOF_LIMIT);
	  result->proofDisproof = makeProofDisproof(proofUL, disproofLL);
	  result->setFinalByDominance
	    (final_by_dominance->finalByDominance() 
	     ? final_by_dominance->finalByDominance() : final_by_dominance);
	  check_assert(! result->finalByDominance()->finalByDominance());
	  result->bestMove = final_by_dominance->bestMove;
	  return result;
	}
	if (disproofUL == 0)
	{
	  assert(proofLL > PROOF_LIMIT);
	  result->proofDisproof = makeProofDisproof(proofLL, disproofUL);
	  assert(final_by_dominance);
	  assert(isCheckmateFail(final_by_dominance->proofDisproof));

	  result->setFinalByDominance
	    (final_by_dominance->finalByDominance() 
	       ? final_by_dominance->finalByDominance() : final_by_dominance);
	  check_assert((! result->finalByDominance()->finalByDominance())
		       || (final_by_dominance->dump(),0));
	  result->bestMove = final_by_dominance->bestMove;

	  return result;
	}
	assert(proofLL);
	assert(disproofLL);
	// TODO: loop がらみのlower limit は不当に高い場合がある?
	result->proofDisproof = makeProofDisproof(proofLL, disproofLL);
	result->proofSimulation = proofSimulation;
	result->disproofSimulation = disproofSimulation;
	if (ineffectiveDropLoop)
	  result->setLoopDetection(path, ineffectiveDropLoop);
	return result;
      }
      
      /**
       * 盤面が同じで攻方の持駒が多くisVisitedな CheckHashRecord があれば
       * 返す．
       */
      template <Player Attacker>
      const CheckHashRecord *
      findIneffectiveDropLoop(const PieceStand& black_stand) const
      {
	for (list_t::const_iterator p=begin(); p!=end(); ++p)
	{
	  if (p->blackStand() == black_stand)
	    continue;
	  if (p->blackStand().template hasMoreThan<Attacker>(black_stand))
	  {
	    if (p->isVisited)	// わざわざ持駒を少なくした
	    {
	      return &*p;
	    }
	  }
	}
	return 0;
      }

      /**
       * @param isAttack 手番が攻方か受方か
       */
      template <bool isAttack>
      void updateSlow(Player attacker, 
		      CheckHashRecord& record, const PathEncoding& path)
      {
	if (attacker == BLACK)
	{
	  check_assert(path.getTurn() == (isAttack ? BLACK : WHITE));
	  update<isAttack,BLACK>(record, path);
	}
	else
	{
	  check_assert(path.getTurn() == (isAttack ? WHITE : BLACK));
 	  update<isAttack,WHITE>(record, path);
	}
      }
      
      template <bool isAttack, Player Attacker>
      void update(CheckHashRecord& record, const PathEncoding& path)
      {
#ifdef CHECKMATE_DEBUG
	static stat::Ratio ratio("SameBoardList: skip update by ancestor");
#endif
	unsigned int proofUL=PROOF_MAX; // upper limit
	unsigned int proofLL=getProof(record.proofDisproof);	// lower limit
	unsigned int disproofUL=DISPROOF_MAX;
	unsigned int disproofLL=getDisproof(record.proofDisproof);
	check_assert(proofLL);
	check_assert(disproofLL);
	const PieceStand black_stand = record.blackStand();
#ifdef CHECKMATE_DEBUG
	bool foundMySelf = false;
#endif
	for (list_t::iterator p=begin(); p!=end(); ++p)
	{
	  if (p->blackStand() == black_stand)
	  {
	    check_assert(&*p == &record);
#ifdef CHECKMATE_DEBUG
	    foundMySelf = true;
#endif
	    continue;
	  }
	  const bool skipAncestor = (p->distance < record.distance)
	    || ((p->distance == record.distance) && p->useMaxInsteadOfSum);
#ifdef CHECKMATE_DEBUG
	  ratio.add(skipAncestor);
#endif
	  if (skipAncestor)// loop と合流で無限ポンプができるため，TODO: 条件はもっと絞れるかも
	    continue;		
	  if (p->blackStand().template hasMoreThan<Attacker>(black_stand))
	  {
	    if (p->isVisited)	// わざわざ持駒を少なくした
	    {
	      record.setLoopDetection(path, &*p);
	      return;
	    }
	    const CheckHashRecord *final_by_dominance = record.finalByDominance();
	    setMoreProvable(proofLL, disproofUL, final_by_dominance, 
			    record.proofSimulation, 
			    record.disproofSimulation, *p);
	    if (final_by_dominance)
	      record.setFinalByDominance(final_by_dominance->finalByDominance()
					 ? final_by_dominance->finalByDominance() 
					 : final_by_dominance);
	  }
	  else if ((! p->isVisited)
		   && (black_stand
		       .template hasMoreThan<Attacker>(p->blackStand())))
	  {
	    const CheckHashRecord *final_by_dominance = record.finalByDominance();
	    setLessProvable(proofUL, disproofLL, final_by_dominance, 
			    record.disproofSimulation, *p);
	    if (final_by_dominance)
	      record.setFinalByDominance(final_by_dominance->finalByDominance()
					 ? final_by_dominance->finalByDominance() 
					 : final_by_dominance);
	  }
	}
#ifdef CHECKMATE_DEBUG
	assert(foundMySelf);
#endif
	if (proofUL == 0)
	{
	  assert(disproofUL && record.finalByDominance());
	  assert(disproofLL > DISPROOF_LIMIT);
	  record.proofDisproof = makeProofDisproof(proofUL, disproofLL);
	  assert(isCheckmateSuccess(record.finalByDominance()->proofDisproof));
	  if (record.finalByDominance()->finalByDominance())
	    record.setFinalByDominance(record.finalByDominance()->finalByDominance());
	  check_assert(! record.finalByDominance()->finalByDominance());
	  record.bestMove = record.finalByDominance()->bestMove;
	  return;
	}
	if (disproofUL == 0)
	{
	  assert(proofLL > PROOF_LIMIT);
	  assert(record.finalByDominance());
	  record.proofDisproof = makeProofDisproof(proofLL, disproofUL);
	  assert(isCheckmateFail(record.finalByDominance()->proofDisproof));

	  if (record.finalByDominance()->finalByDominance())
	    record.setFinalByDominance(record.finalByDominance()->finalByDominance());
	  record.bestMove = record.finalByDominance()->bestMove;
	  return;
	}
	check_assert(proofUL);
	check_assert(disproofUL);
	// TODO: loop がらみのlower limit は不当に高い場合がある?
	record.proofDisproof
	  = makeProofDisproof(proofLL, disproofLL);
#if 0
	if (isAttack)
	{
	  record.proofDisproof
	    = makeProofDisproof(getProof(record.proofDisproof), disproofLL);
	}
	else
	{
	  record.proofDisproof
	    = makeProofDisproof(proofLL, getDisproof(record.proofDisproof));
	}
#endif
      }
    };
  } // namespace checkmate
} // namespace osl

#endif /* _SAMEBOARDLIST_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
