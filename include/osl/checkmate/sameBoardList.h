/* sameBoardList.h
 */
#ifndef _SAMEBOARDLIST_H
#define _SAMEBOARDLIST_H

#include "osl/checkmate/checkHashRecord.h"
#include "osl/checkmate/proofDisProof.h"
#include "osl/checkmate/checkAssert.h"
#ifdef CHECKMATE_DEBUG
#  include "osl/stat/ratio.h"
#endif
#include <ext/slist>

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
      typedef __gnu_cxx::slist<CheckHashRecord> list_t;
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
      CheckHashRecord *find(const PieceStand& blackStand)
      {
	for (iterator p=begin(); p!=end(); ++p)
	{
	  if (p->blackStand == blackStand)
	    return &*p;
	}
	return 0; 
      }
      const CheckHashRecord *find(const PieceStand& blackStand) const
      {
	for (const_iterator p=begin(); p!=end(); ++p)
	{
	  if (p->blackStand == blackStand)
	    return &*p;
	}
	return 0; 
      }

      static 
      void setMoreProvable(unsigned int& proofLL, unsigned int& disProofUL,
			   CheckHashRecord *& finalByDominance, 
			   CheckHashRecord *& proofSimulation,
			   CheckHashRecord *& disproofSimulation,
			   CheckHashRecord& record)
      {
	// key の方が record より詰みにくい
#ifdef SAMEBOARDLIST_STAT
	static stat::Ratio ratioDom("SameBoardList: disproof by dominance");
	static stat::Ratio ratio("SameBoardList: proof by sim");
#endif
	const unsigned int p = getProof(record.proofDisProof);
	const unsigned int d = getDisProof(record.proofDisProof);
#ifdef SAMEBOARDLIST_STAT
	ratioDom.add(d == 0);
#endif
	if (d == 0)
	{
	  disProofUL = d;	// 不詰
	  if (proofLL < p)
	  {
	    proofLL = p;
	    finalByDominance = &record;
	  }
	}
	else
	{
	  proofLL    = std::max(p, proofLL);
	  disProofUL = std::min(d, disProofUL);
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
      void setLessProvable(unsigned int& proofUL, unsigned int& disProofLL, 
			   CheckHashRecord *& finalByDominance,
			   CheckHashRecord *& disproofSimulation,
			   CheckHashRecord& record)
      {
#ifdef SAMEBOARDLIST_STAT
	static stat::Ratio ratioDom("SameBoardList: proof by dominance");
	static stat::Ratio ratio("SameBoardList: disproof by sim");
#endif	
	// key の方が record より詰みやすい
	const unsigned int p = getProof(record.proofDisProof);
	const unsigned int d = getDisProof(record.proofDisProof);
#ifdef SAMEBOARDLIST_STAT
	ratioDom.add(p == 0);
#endif
	if (p == 0)
	{
	  proofUL = p;		// 詰
	  if (disProofLL < d)
	  {
	    disProofLL = d;
	    finalByDominance = &record;
	  }
	}
	else
	{
	  proofUL    = std::min(p, proofUL);
	  disProofLL = std::max(d, disProofLL);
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
      CheckHashRecord *allocate(const PieceStand& blackStand,
				const PathEncoding& path,
				size_t& counter)
      {
	CheckHashRecord *result=0;
	unsigned int proofUL=PROOF_MAX; // upper limit
	unsigned int proofLL=1;	// lower limit
	unsigned int disProofUL=DISPROOF_MAX;
	unsigned int disProofLL=1;
	CheckHashRecord *finalByDominance = 0;
	CheckHashRecord *proofSimulation = 0, *disproofSimulation = 0;
	const CheckHashRecord *ineffectiveDropLoop = 0;
	for (list_t::iterator p=begin(); p!=end(); ++p)
	{
	  if (p->blackStand == blackStand)
	  {
	    result = &*p;
	    if (isFinal(result->proofDisProof))
	      return result;
	    continue;
	  }
	  if (p->blackStand.template hasMoreThan<Attacker>(blackStand))
	  {
	    if (p->isVisited)	// わざわざ持駒を少なくした
	    {
	      ineffectiveDropLoop = &*p;
	      continue;
	    }
	    setMoreProvable(proofLL, disProofUL, finalByDominance, 
			    proofSimulation, disproofSimulation, *p);
	  }
	  else if ((! p->isVisited)
		   && (blackStand.template hasMoreThan<Attacker>(p->blackStand)))
	  {
	    setLessProvable(proofUL, disProofLL, finalByDominance, 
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
	  colleagues.push_front(CheckHashRecord());
	  result = &colleagues.front();
	  result->blackStand = blackStand;
	  result->sameBoards = this;
	}
	if (proofUL == 0)
	{
	  assert(disProofUL && finalByDominance);
	  assert(disProofLL > DISPROOF_LIMIT);
	  result->proofDisProof = makeProofDisProof(proofUL, disProofLL);
	  result->finalByDominance 
	    = (finalByDominance->finalByDominance 
	       ? finalByDominance->finalByDominance : finalByDominance);
	  check_assert(! result->finalByDominance->finalByDominance);
	  result->bestMove = finalByDominance->bestMove;
	  return result;
	}
	if (disProofUL == 0)
	{
	  assert(proofLL > PROOF_LIMIT);
	  result->proofDisProof = makeProofDisProof(proofLL, disProofUL);
	  assert(finalByDominance);
	  assert(isCheckmateFail(finalByDominance->proofDisProof));

	  result->finalByDominance
	    = (finalByDominance->finalByDominance 
	       ? finalByDominance->finalByDominance : finalByDominance);
	  check_assert((! result->finalByDominance->finalByDominance)
		       || (finalByDominance->dump(),0));
	  result->bestMove = finalByDominance->bestMove;

	  return result;
	}
	assert(proofLL);
	assert(disProofLL);
	// TODO: loop がらみのlower limit は不当に高い場合がある?
	result->proofDisProof = makeProofDisProof(proofLL, disProofLL);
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
      const CheckHashRecord *findIneffectiveDropLoop(const PieceStand& blackStand) const
      {
	for (list_t::const_iterator p=begin(); p!=end(); ++p)
	{
	  if (p->blackStand == blackStand)
	    continue;
	  if (p->blackStand.template hasMoreThan<Attacker>(blackStand))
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
	unsigned int proofLL=getProof(record.proofDisProof);	// lower limit
	unsigned int disProofUL=DISPROOF_MAX;
	unsigned int disProofLL=getDisProof(record.proofDisProof);
	check_assert(proofLL);
	check_assert(disProofLL);
	const PieceStand& blackStand = record.blackStand;
#ifdef CHECKMATE_DEBUG
	bool foundMySelf = false;
#endif
	for (list_t::iterator p=begin(); p!=end(); ++p)
	{
	  if (p->blackStand == record.blackStand)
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
	  if (p->blackStand.template hasMoreThan<Attacker>(blackStand))
	  {
	    if (p->isVisited)	// わざわざ持駒を少なくした
	    {
	      record.setLoopDetection(path, &*p);
	      return;
	    }
	    setMoreProvable(proofLL, disProofUL, record.finalByDominance, 
			    record.proofSimulation, 
			    record.disproofSimulation, *p);
	  }
	  else if ((! p->isVisited)
		   && (blackStand.template hasMoreThan<Attacker>(p->blackStand)))
	  {
	    setLessProvable(proofUL, disProofLL, record.finalByDominance, 
			    record.disproofSimulation, *p);
	  }
	}
#ifdef CHECKMATE_DEBUG
	assert(foundMySelf);
#endif
	if (proofUL == 0)
	{
	  assert(disProofUL && record.finalByDominance);
	  assert(disProofLL > DISPROOF_LIMIT);
	  record.proofDisProof = makeProofDisProof(proofUL, disProofLL);
	  assert(isCheckmateSuccess(record.finalByDominance->proofDisProof));
	  if (record.finalByDominance->finalByDominance)
	    record.finalByDominance = record.finalByDominance->finalByDominance;
	  check_assert(! record.finalByDominance->finalByDominance);
	  record.bestMove = record.finalByDominance->bestMove;
	  return;
	}
	if (disProofUL == 0)
	{
	  assert(proofLL > PROOF_LIMIT);
	  assert(record.finalByDominance);
	  record.proofDisProof = makeProofDisProof(proofLL, disProofUL);
	  assert(isCheckmateFail(record.finalByDominance->proofDisProof));

	  if (record.finalByDominance->finalByDominance)
	    record.finalByDominance = record.finalByDominance->finalByDominance;
	  record.bestMove = record.finalByDominance->bestMove;
	  return;
	}
	check_assert(proofUL);
	check_assert(disProofUL);
	// TODO: loop がらみのlower limit は不当に高い場合がある?
	record.proofDisProof
	  = makeProofDisProof(proofLL, disProofLL);
#if 0
	if (isAttack)
	{
	  record.proofDisProof
	    = makeProofDisProof(getProof(record.proofDisProof), disProofLL);
	}
	else
	{
	  record.proofDisProof
	    = makeProofDisProof(proofLL, getDisProof(record.proofDisProof));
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
