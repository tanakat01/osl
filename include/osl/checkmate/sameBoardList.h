/* sameBoardList.h
 */
#ifndef _SAMEBOARDLIST_H
#define _SAMEBOARDLIST_H

#include "osl/checkmate/checkHashRecord.h"
#include "osl/checkmate/proofDisProof.h"
#include "osl/pieceStand.h"
#include <ext/slist>

/** 以下を定義すると局面の優越関係による (dis)proof number の初期化を行う */
#define USE_ESTIMATION_BY_DOMINANCE

namespace osl
{
  namespace checkmate
  {
    typedef std::pair<PieceStand,CheckHashRecord> SameBoardElement;

    /**
     * 同じ盤面(持駒は異なってよい)に関する CheckHashRecord のリスト.
     * ArrayCheckHashTable が使う．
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
	  if ((record.proofDisProof != NoEscape)
	      && (getDisProof(record.proofDisProof) == 0))
	  {
	    disProofUL = 0;
	    finalByDominance = &record;
	  }
	}
#ifdef CHECK_PROPAGATE_BY_DOMINANCE
	moreProvableStates.push_front(&record);
#endif
      }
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
#ifdef CHECK_PROPAGATE_BY_DOMINANCE
	lessProvableStates.push_front(&record);
#endif
      }

      CheckHashRecord *allocate(Player attacker, const PieceStand& blackStand,
				size_t& counter)
      {
	CheckHashRecord *result=0;
#ifdef USE_ESTIMATION_BY_DOMINANCE
	const bool isBlackTurn = (attacker==BLACK);
	unsigned int proofUL=BigProofNumber; // upper limit
	unsigned int proofLL=1;	// lower limit
	unsigned int disProofUL=BigProofNumber;
	unsigned int disProofLL=1;
	CheckHashRecord *finalByDominance = 0;
	CheckHashRecordList moreProvableStates, lessProvableStates;
#endif
	for (list_t::iterator p=colleagues.begin(); 
	     p!=colleagues.end(); ++p)
	{
	  if (p->first == blackStand)
	  {
	    result = &p->second;
#ifdef USE_ESTIMATION_BY_DOMINANCE
	    if (isFinal(result->proofDisProof))
#endif
	      return result;
#ifdef USE_ESTIMATION_BY_DOMINANCE
	    if (finalByDominance)
	      break;
#endif
	  }
#ifdef USE_ESTIMATION_BY_DOMINANCE
	  else if (p->first.isSuperiorOrEqualTo(blackStand))
	  {
	    if (isBlackTurn)
	    {
	      setMoreProvable(proofLL, disProofUL, finalByDominance, p->second,
			      moreProvableStates);
	    }
	    else
	    {
	      setLessProvable(proofUL, disProofLL, finalByDominance, p->second,
			      lessProvableStates);
	    }
	  }
	  else if (blackStand.isSuperiorOrEqualTo(p->first))
	  {
	    if (isBlackTurn)
	    {
	      setLessProvable(proofUL, disProofLL, finalByDominance, p->second,
			      lessProvableStates);
	    }
	    else
	    {
	      setMoreProvable(proofLL, disProofUL, finalByDominance, p->second,
			      moreProvableStates);
	    }
	  }
#endif
	}
	if (! result)
	{
	  ++counter; 
	  colleagues.push_front(std::make_pair(blackStand,
					       CheckHashRecord()));
	  result = &colleagues.front().second;
	}
#ifdef USE_ESTIMATION_BY_DOMINANCE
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
#  ifdef CHECK_PROPAGATE_BY_DOMINANCE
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
#  endif
#endif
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
