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
      bool empty() const
      {
	return colleagues.empty();
      }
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
	// key の方が詰みにくい
	if (! record.isVisited)
	{
	  proofLL = std::max(getProof(record.proofDisProof), proofLL);
	  if (getDisProof(record.proofDisProof) == 0)
	  {
	    disProofUL = 0;
	    finalByDominance = &record;
	  }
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
	// key の方が詰みやすい
	if (! record.isVisited)
	{
	  disProofLL = std::max(getDisProof(record.proofDisProof), 
				disProofLL);
	  if (getProof(record.proofDisProof) == 0)
	  {
	    proofUL = 0;
	    finalByDominance = &record;
	  }
	}
	if (CheckPropagateByDominance)
	  lessProvableStates.push_front(&record);
      }

      template <bool CheckPropagateByDominance>
      CheckHashRecord *allocate(Player attacker, const PieceStand& blackStand,
				size_t& counter)
      {
	CheckHashRecord *result=0;
	const bool isBlackTurn = (attacker==BLACK);
	unsigned int proofUL=BigProofNumber; // upper limit
	unsigned int proofLL=1;	// lower limit
	unsigned int disProofUL=BigProofNumber;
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
	  else if (p->first.isSuperiorOrEqualTo(blackStand))
	  {
	    if (isBlackTurn)
	    {
	      setMoreProvable<CheckPropagateByDominance>
		(proofLL, disProofUL, finalByDominance, p->second,
		 moreProvableStates);
	    }
	    else
	    {
	      setLessProvable<CheckPropagateByDominance>
		(proofUL, disProofLL, finalByDominance, p->second,
		 lessProvableStates);
	    }
	  }
	  else if (blackStand.isSuperiorOrEqualTo(p->first))
	  {
	    if (isBlackTurn)
	    {
	      setLessProvable<CheckPropagateByDominance>
		(proofUL, disProofLL, finalByDominance, p->second,
		 lessProvableStates);
	    }
	    else
	    {
	      setMoreProvable<CheckPropagateByDominance>
		(proofLL, disProofUL, finalByDominance, p->second,
		 moreProvableStates);
	    }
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
	  result->proofDisProof = CheckMate;
	  result->finalByDominance = finalByDominance;
	  result->bestMove = finalByDominance->bestMove;
	  return result;
	}
	if (disProofUL == 0)
	{
	  assert(finalByDominance);
	  result->proofDisProof = NoCheckMate;
	  result->finalByDominance = finalByDominance;
	  result->bestMove = 0;
	  return result;
	}
	if (proofLL == 0)
	  proofLL+=1;
	if (disProofLL == 0)
	  disProofLL+=1;
	result->proofDisProof = makeProofDisProof
	  (std::max(getProof(result->proofDisProof),proofLL),
	   std::max(getDisProof(result->proofDisProof), disProofLL));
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
