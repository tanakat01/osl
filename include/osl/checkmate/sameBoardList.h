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

      template <bool CheckPropagateByDominance>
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
	  if (! record.twins.empty())
	    disproofSimulation = &record;
	  if (p == 0)
	    proofSimulation = &record;
	}
      }
      template <bool CheckPropagateByDominance>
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

      template <Player Attacker, bool CheckPropagateByDominance>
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
	bool ineffectiveDropLoop = false;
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
	      ineffectiveDropLoop = true;
	      continue;
	    }
	    setMoreProvable<CheckPropagateByDominance>
	      (proofLL, disProofUL, finalByDominance, 
	       proofSimulation, disproofSimulation, *p);
	  }
	  else if ((! p->isVisited)
		   && (blackStand.template hasMoreThan<Attacker>(p->blackStand)))
	  {
	    setLessProvable<CheckPropagateByDominance>
	      (proofUL, disProofLL, finalByDominance, disproofSimulation, *p);
	  }
	}
	if (result)
	{
	  if (ineffectiveDropLoop)
	    result->setLoopDetection(path);
	  return result;
	}
	if (! result)
	{
	  ++counter; 
	  colleagues.push_front(CheckHashRecord());
	  result = &colleagues.front();
	  result->blackStand = blackStand;
#ifdef CHECK_PROPAGATE_BY_DOMINANCE
	  result->sameBoards = this;
#endif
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
#if 1
	// TODO: loop がらみのlower limit は不当に高い場合がある
	result->proofDisProof = makeProofDisProof(proofLL, disProofLL);
#endif
	result->proofSimulation = proofSimulation;
	result->disproofSimulation = disproofSimulation;
	if (ineffectiveDropLoop)
	  result->setLoopDetection(path);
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
    };

  } // namespace checkmate
} // namespace osl

#endif /* _SAMEBOARDLIST_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
