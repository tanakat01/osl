#ifndef _NTESUKI_PD_NTESUKI_RECORD_H
#define _NTESUKI_PD_NTESUKI_RECORD_H
#include "osl/ntesuki/pdNtesukiResult.h"
#include "osl/ntesuki/ntesukiMove.h"
#include "osl/ntesuki/ntesukiMoveList.h"
#include "osl/ntesuki/ntesukiMoveGenerator.h"
#include "osl/ntesuki/ntesukiExceptions.h"
#include "osl/checkmate/checkAssert.h"
#include "osl/misc/carray.h"
#include "osl/state/hashEffectState.h"
#include "osl/container/moveVector.h"
#include "osl/pathEncoding.h"
#include <iostream>

namespace osl
{
  namespace ntesuki
  {

    /**
     * ある局面について，その局面を n手すきで探索した場合の
     * 結果を保持しておくクラス
     */
    class PdNtesukiRecord
    {
    public:
      static const unsigned int SIZE = 2;

      /* ----------------------------------------------------------------------
       * Visit Lock 関係開始
       * ----------------------------------------------------------------------
       */
      class VisitLock
      {
	PdNtesukiRecord* record;
	const char *file;
	int line;
	NumEffectState const&state;
      public:
	VisitLock(PdNtesukiRecord* record, const char *file = NULL, int line = 0,
		  NumEffectState const& state)
	  : record(record), file(file), line(line), state(state)
	{
	  ntesuki_assert(!record->isVisited());
	  record->setVisited();
	}
	~VisitLock()
	{
	  ntesuki_assert(record->isVisited());
	  record->resetVisited();
	}
      };

      class UnVisitLock
      {
	PdNtesukiRecord* record;
	const char *file;
	int line;
	NumEffectState const&state;
      public:
	UnVisitLock(PdNtesukiRecord* record, const char *file = NULL, int line = 0,
		    NumEffectState const& state)
	  : record(record), file(file), line(line), state(state)
	{
	  ntesuki_assert(record->isVisited());
	  record->resetVisited();
	}
	~UnVisitLock()
	{
	  ntesuki_assert(!record->isVisited());
	  record->setVisited();
	}
      };

      /* ----------------------------------------------------------------------
       * Visit Lock 関係終
       * ----------------------------------------------------------------------
       */
    private:
      CArray<PdNtesukiResult, SIZE> elements;
      CArray<NtesukiMove, SIZE> best_move;

      bool visited;
      PathEncoding path;
      PdNtesukiRecord();

    public:
      /** root からの最短パスの距離 */
      unsigned short distance;
      HashKey key;
      
      NtesukiMoveList moves;

      PdNtesukiRecord(signed short distance,
		      const HashKey& key);

      inline void setPdNtesukiResult(int i, const PdNtesukiResult& r)
      {
	elements[i] = r;
      }

      inline const PdNtesukiResult getPdNtesukiResult(int i) const
      {
	return elements[i];
      }

      bool isVisited() const { return visited; }

      void setVisited()
      {
	check_assert (!visited);
	visited = true;
      }

      void resetVisited()
      {
	check_assert (visited);
	visited = false;
      }

      bool needMoveGeneration() const
      {
	return moves.empty();
      }

      void setPath(const PathEncoding& p)
      {
	path = p;
      }

      PathEncoding getPath() const
      {
	return path;
      }

      void setBestMove(const NtesukiMove& m, int pass_left)
      {
	ntesuki_assert(best_move[pass_left].isInvalid());
	ntesuki_assert(!best_move[pass_left].isAttackBack());
	ntesuki_assert(m.getRecord() || m.isImmediateCheckmate());
	best_move[pass_left] = m;
      }

      NtesukiMove getBestMove(int pass_left) const
      {
	return best_move[pass_left];
      }

      NtesukiMove& getBestMove(int pass_left)
      {
	return best_move[pass_left];
      }

      template <osl::Player P> void
      setUpAttackNode(const NumEffectState& state,
		      NtesukiAttackMoveGenerator *gam,
		      int pass_left);

      template <Player P> void
      setUpDefenseNode(const NumEffectState& state,
		       NtesukiDefenseMoveGenerator *gdm,
		       bool under_attack,
		       const Position& last_to);
    };
    std::ostream& operator<<(std::ostream&, const osl::ntesuki::PdNtesukiRecord&);
  }
}

#endif /* _NTESUKI_PD_NTESUKI_RECORD_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
