/* sameBoardList.h
 */
#ifndef _SAMEBOARDLIST_H
#define _SAMEBOARDLIST_H

#include "osl/checkmate/checkHashRecord.h"
#include "osl/checkmate/proofDisProof.h"
#include "osl/pieceStand.h"
#include <ext/slist>

namespace osl
{
  namespace checkmate
  {
    typedef std::pair<PieceStand,CheckHashRecord> SameBoardElement;

    /**
     * 同じ盤面(持駒は異なってよい)に関する CheckHashRecord のリスト.
     * ArrayCheckHashTable や DominanceTable が使う．
     */
    struct SameBoardList 
    {
      typedef __gnu_cxx::slist<SameBoardElement> list_t;
      list_t colleagues;
      bool empty() const { return colleagues.empty(); }
      size_t size() const { return colleagues.size(); }
      ~SameBoardList();
      void clear();
      size_t confirmNoVisitedRecords() const;
      CheckHashRecord *find(const PieceStand& blackStand)
      {
	for (list_t::iterator p=colleagues.begin(); p!=colleagues.end(); ++p)
	{
	  if (p->first == blackStand)
	    return &p->second;
	}
	return 0; 
      }
      const CheckHashRecord *find(const PieceStand& blackStand) const
      {
	for (list_t::const_iterator p=colleagues.begin(); 
	     p!=colleagues.end(); ++p)
	{
	  if (p->first == blackStand)
	    return &p->second;
	}
	return 0; 
      }
      template <bool CheckPropagateByDominance>
      static 
      void setMoreProvable(unsigned int& proofLL, unsigned int& disProofUL,
			   CheckHashRecord *& finalByDominance, 
			   CheckHashRecord& record,
			   CheckHashRecordList& moreProvableStates)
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
	if (CheckPropagateByDominance)
	  moreProvableStates.push_front(&record);
      }
      template <bool CheckPropagateByDominance>
      static
      void setLessProvable(unsigned int& proofUL, unsigned int& disProofLL, 
			   CheckHashRecord *& finalByDominance,
			   CheckHashRecord& record,
			   CheckHashRecordList& lessProvableStates)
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
	if (CheckPropagateByDominance)
	  lessProvableStates.push_front(&record);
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
	CheckHashRecordList moreProvableStates, lessProvableStates;
	for (list_t::iterator p=colleagues.begin(); 
	     p!=colleagues.end(); ++p)
	{
	  if (p->first == blackStand)
	  {
	    result = &p->second;
	    if (isFinal(result->proofDisProof))
	      return result;
	    if (finalByDominance)
	      break;
	  }
	  else if (p->second.proofDisProof == LoopDetection)
	    continue;
	  else if (p->second.isVisited)
	    continue;
	  else if (p->first.template hasMoreThan<Attacker>(blackStand))
	  {
	    setMoreProvable<CheckPropagateByDominance>
	      (proofLL, disProofUL, finalByDominance, p->second,
	       moreProvableStates);
	  }
	  else if (blackStand.template hasMoreThan<Attacker>(p->first))
	  {
	    setLessProvable<CheckPropagateByDominance>
	      (proofUL, disProofLL, finalByDominance, p->second,
	       lessProvableStates);
	  }
	}
	if (! result)
	{
	  ++counter; 
	  colleagues.push_front(std::make_pair(blackStand,
					       CheckHashRecord()));
	  result = &colleagues.front().second;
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
	if (CheckPropagateByDominance)
	{
	  for (CheckHashRecordList::iterator p=moreProvableStates.begin();
	       p!=moreProvableStates.end(); ++p)
	  {
	    (*p)->lessProvableStates.push_front(result);
	  }
	  for (CheckHashRecordList::iterator p=lessProvableStates.begin();
	       p!=lessProvableStates.end(); ++p)
	  {
	    (*p)->moreProvableStates.push_front(result);
	  }
	  result->moreProvableStates.swap(moreProvableStates);
	  result->lessProvableStates.swap(lessProvableStates);
	}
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
