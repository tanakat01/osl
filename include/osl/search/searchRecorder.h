/* searchRecorder.h
 */
#ifndef _MTDF_RECORDER_H
#define _MTDF_RECORDER_H

#include "osl/player.h"
#include <boost/scoped_ptr.hpp>
#include <iosfwd>
namespace osl
{
  class MoveLogProb;
  namespace state
  {
    class SimpleState;
  }
  namespace search
  {
    /**
     * recorder of MTDF/AlphaBeta
     *
     * TODO: mutable を駆逐
     */
    class NullRecorder
    {
      mutable int nodeCount;
    public:
      virtual ~NullRecorder();

      /** 探索の途中終了で使えるように必ず数える */
      void countNode(int /*limit*/) const { ++nodeCount; }
      void resetNodeCount() const { nodeCount = 0; }
      int currentNodeCount() const { return nodeCount; }
    
      /** recordValue とセットで呼ぶ */
      void tryMove(const MoveLogProb& /*m*/, int /*last_f*/, int /*limit*/) const {}
      /** recordValue とセットで呼ぶ */
      void retryMove(const MoveLogProb& /*m*/, int /*last_f*/, int /*limit*/,
		     int /*retryCount*/) const {}
      /** tryMove とセットで呼ぶ */
      void recordValue(const MoveLogProb&, int /*val*/, bool /*better_move*/,
		       int /*limit*/) const {}

      /** 主に数の記録用 */
      void recordLeaf(int, int) const {}
      /** 主に数の記録用 */
      void recordTerminal(int, int) const {}

      /** 主に数の記録用 */
      void recordTopLevelLowFail(const MoveLogProb& /* best */, int /*last_f*/) const {}
      void recordTopLevelHighFail(const MoveLogProb& /*best */, int /*last_f*/) const {}

      void tableHitLowerBound(Player, int, int /*last_f*/, int /*limit*/) const {}
      void tableHitUpperBound(Player, int, int /*last_f*/, int /*limit*/) const {}

      void tableStoreLowerBound(Player, const MoveLogProb&, int, int) const {}
      void tableStoreUpperBound(Player, const MoveLogProb&, int, int) const {}
    
      void checkmateStatus(int /*node_count*/) const {}

      void startSearch(int /*limit*/) const {}
      /** これは遅くても気にしない */
      virtual void finishSearch(const MoveLogProb& /* best */, int /*last_f*/,
				bool /*verbose*/) const {}

      void recordInvalidMoveInTable(const MoveLogProb&, int /*limit*/) const {}
      void newCategory(const char */*name*/, int /*limit*/) const {}

      /** 詰将棋無限ループ発見用 */
      void gotoCheckmateSearch(const state::SimpleState&, int) const {}
      void backFromCheckmateSearch() const {}
    };

    class CountRecorder : public NullRecorder
    {
    protected:
      mutable int numTerminalNodes, numLeafNodes, numTotalNodes;
    public:
      CountRecorder();
      ~CountRecorder();

      void recordValue(const MoveLogProb&, int, bool, int) const
      {
	++numTotalNodes;
      }
      void recordLeaf(int /*val*/, int /*limit*/) const
      {
	++numLeafNodes;
      }
      void recordTerminal(int /*val*/, int /*limit*/) const
      {
	++numTerminalNodes;
      }
      void startSearch(int /*limit*/) const
      {
	numTerminalNodes = numLeafNodes = numTotalNodes = 0;
      }
      void finishSearch(const MoveLogProb& bestMove, int last_f,
			bool verbose) const;
    };

    class SearchRecorder : public CountRecorder
    {
      class Recorder;
      /** hide implementation */
      boost::scoped_ptr<Recorder> recorder;
    public:
      explicit SearchRecorder(const char *filename="mtdf.log");
      ~SearchRecorder();

      /** どの程度深く記録を取るか指示 */
      void setLogMargin(int margin=500);

      void tryMove(const MoveLogProb& m, int last_f, int limit) const;
      void retryMove(const MoveLogProb& m, int last_f, int limit,
		     int retryCount) const;

      void recordValue(const MoveLogProb& m, int val, bool betterMove, int limit) const;
      void recordLeaf(int val, int limit) const;

      void tableHitLowerBound(Player p, int val, int last_f, int limit) const;
      void tableHitUpperBound(Player p, int val, int last_f, int limit) const;

      void tableStoreLowerBound(Player p, const MoveLogProb& bestMove, int val, int limit) const;
      void tableStoreUpperBound(Player p, const MoveLogProb& bestMove, int val, int limit) const;

      void recordTopLevelLowFail(const MoveLogProb& /* best */, int last_f) const;
      void recordTopLevelHighFail(const MoveLogProb& bestMove, int last_f) const;

      void startSearch(int limit) const;
      void finishSearch(const MoveLogProb& bestMove, int last_f, bool verbose) const;
      void checkmateStatus(int nodeCount) const;

      void recordInvalidMoveInTable(const MoveLogProb& move, int limit) const;
      void newCategory(const char *name, int limit) const;

      void gotoCheckmateSearch(const state::SimpleState&, int nodeLimit) const;
      void backFromCheckmateSearch() const;

      /** ログにメッセージを混ぜたいときに使う */
      std::ostream& stream() const;
    };
  } // namespace search

  using search::NullRecorder;
  using search::CountRecorder;
  using search::SearchRecorder;
} // namespace osl


#endif /* _MTDF_RECORDER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
