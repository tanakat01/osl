/* sameBoardList.h
 */
#ifndef _SAMEBOARDLIST_H
#define _SAMEBOARDLIST_H

#include "osl/checkmate/checkHashRecord.h"
#include "osl/checkmate/proofDisProof.h"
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
			   CheckHashRecord& record)
      {
	// key の方が record より詰みにくい
	assert(! record.isVisited);
	const unsigned int p = getProof(record.proofDisProof);
	const unsigned int d = getDisProof(record.proofDisProof);
	if (d == 0)
	{
	  disProofUL = d;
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
	}
      }
      template <bool CheckPropagateByDominance>
      static
      void setLessProvable(unsigned int& proofUL, unsigned int& disProofLL, 
			   CheckHashRecord *& finalByDominance,
			   CheckHashRecord& record)
      {
	// key の方が record より詰みやすい
	assert(! record.isVisited);
	const unsigned int p = getProof(record.proofDisProof);
	const unsigned int d = getDisProof(record.proofDisProof);
	if (p == 0)
	{
	  proofUL = p;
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
	}
      }

      template <Player Attacker, bool CheckPropagateByDominance>
      CheckHashRecord *allocate(const PieceStand& blackStand,
				size_t& counter)
      {
	CheckHashRecord *result=0;
	unsigned int proofUL=PROOF_MAX; // upper limit
	unsigned int proofLL=1;	// lower limit
	unsigned int disProofUL=DISPROOF_MAX;
	unsigned int disProofLL=1;
	CheckHashRecord *finalByDominance = 0;
	for (list_t::iterator p=begin(); p!=end(); ++p)
	{
	  if (p->blackStand == blackStand)
	  {
	    result = &*p;
	    if (isFinal(result->proofDisProof))
	      return result;
	    if (finalByDominance)
	      break;
	  }
	  else if (p->proofDisProof == LoopDetection)
	    continue;
	  else if (p->isVisited)
	    continue;
	  else if (p->blackStand.template hasMoreThan<Attacker>(blackStand))
	  {
	    setMoreProvable<CheckPropagateByDominance>
	      (proofLL, disProofUL, finalByDominance, *p);
	  }
	  else if (blackStand.template hasMoreThan<Attacker>(p->blackStand))
	  {
	    setLessProvable<CheckPropagateByDominance>
	      (proofUL, disProofLL, finalByDominance, *p);
	  }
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
	  result->finalByDominance = finalByDominance;
	  result->bestMove = finalByDominance->bestMove;
	  return result;
	}
	if (disProofUL == 0)
	{
	  assert(finalByDominance);
	  assert(proofLL > PROOF_LIMIT);
	  result->proofDisProof = makeProofDisProof(proofLL, disProofUL);
	  result->finalByDominance = finalByDominance;
	  result->bestMove = 0;
	  return result;
	}
	assert(proofLL);
	assert(disProofLL);
	result->proofDisProof = makeProofDisProof(proofLL, disProofLL);
	return result;
      }
      
    };

  } // namespace checkmate
} // namespace osl

#endif /* _SAMEBOARDLIST_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
