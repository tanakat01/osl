/* mtdfRecorder.h
 */
#ifndef _MTDF_RECORDER_H
#define _MTDF_RECORDER_H

#include "osl/player.h"
#include <boost/scoped_ptr.hpp>
#include <iosfwd>
namespace osl
{
  class MoveLogProb;
  class BitSimpleState;
  /**
   * recorder of MTDF
   *
   * TODO: SearchRecorder に改名
   * mutable を駆逐
   */
  class MtdfNullRecorder
  {
    mutable int nodeCount;
  public:
    virtual ~MtdfNullRecorder();

    /** 探索の途中終了で使えるように必ず数える */
    void countNode(int /*limit*/) const { ++nodeCount; }
    void resetNodeCount() const { nodeCount = 0; }
    int currentNodeCount() const { return nodeCount; }
    
    /** recordValue とセットで呼ぶ */
    void tryMove(const MoveLogProb& m, int lastF, int limit) const {}
    /** recordValue とセットで呼ぶ */
    void retryMove(const MoveLogProb& m, int lastF, int limit,
		   int retryCount) const {}
    /** tryMove とセットで呼ぶ */
    void recordValue(const MoveLogProb& m, int val, bool betterMove, int limit) const {}

    /** 主に数の記録用 */
    void recordLeaf(int val, int limit) const {}
    /** 主に数の記録用 */
    void recordTerminal(int val, int limit) const {}

    /** 主に数の記録用 */
    void recordTopLevelLowFail(const MoveLogProb& /* best */, int lastF) const {}
    void recordTopLevelHighFail(const MoveLogProb& bestMove, int lastF) const {}

    void tableHitLowerBound(Player p, int val, int lastF, int limit) const {}
    void tableHitUpperBound(Player p, int val, int lastF, int limit) const {}

    void tableStoreLowerBound(Player p, const MoveLogProb&, int val, int lastF, int limit) const {}
    void tableStoreUpperBound(Player p, const MoveLogProb&, int val, int lastF, int limit) const {}
    
    void checkMateStatus(int nodeCount) const {}

    void startSearch(int limit) const {}
    /** これは遅くても気にしない */
    virtual void finishSearch(const MoveLogProb& /* best */, int lastF) const {}

    void recordInvalidMoveInTable(const MoveLogProb& move, int limit) const {}
    void newCategory(const char *name, int limit) const {}

    /** 詰将棋無限ループ発見用 */
    void gotoCheckMateSearch(const BitSimpleState&, int nodeLimit) const {}
    void backFromCheckMateSearch() const {}
  };

  class MtdfCountRecorder : public MtdfNullRecorder
  {
  protected:
    mutable int numTerminalNodes, numLeafNodes, numTotalNodes;
  public:
    MtdfCountRecorder();
    ~MtdfCountRecorder();

    void recordValue(const MoveLogProb& m, int val, bool betterMove, int limit) const
    {
      ++numTotalNodes;
    }
    void recordLeaf(int val, int limit) const
    {
      ++numLeafNodes;
    }
    void recordTerminal(int val, int limit) const
    {
      ++numTerminalNodes;
    }
    void startSearch(int limit) const
    {
      numTerminalNodes = numLeafNodes = numTotalNodes = 0;
    }
    void finishSearch(const MoveLogProb& bestMove, int lastF) const;
  };

  class MtdfRecorder : public MtdfCountRecorder
  {
    class Recorder;
    /** hide implementation */
    boost::scoped_ptr<Recorder> recorder;
  public:
    explicit MtdfRecorder(const char *filename="mtdf.log");
    ~MtdfRecorder();

    /** どの程度深く記録を取るか指示 */
    void setLogMargin(int margin=500);

    void tryMove(const MoveLogProb& m, int lastF, int limit) const;
    void retryMove(const MoveLogProb& m, int lastF, int limit,
		   int retryCount) const;

    void recordValue(const MoveLogProb& m, int val, bool betterMove, int limit) const;
    void recordLeaf(int val, int limit) const;

    void tableHitLowerBound(Player p, int val, int lastF, int limit) const;
    void tableHitUpperBound(Player p, int val, int lastF, int limit) const;

    void tableStoreLowerBound(Player p, const MoveLogProb& bestMove, int val, int lastF, int limit) const;
    void tableStoreUpperBound(Player p, const MoveLogProb& bestMove, int val, int lastF, int limit) const;

    void recordTopLevelLowFail(const MoveLogProb& /* best */, int lastF) const;
    void recordTopLevelHighFail(const MoveLogProb& bestMove, int lastF) const;

    void startSearch(int limit) const;
    void finishSearch(const MoveLogProb& bestMove, int lastF) const;
    void checkMateStatus(int nodeCount) const;

    void recordInvalidMoveInTable(const MoveLogProb& move, int limit) const;
    void newCategory(const char *name, int limit) const;

    void gotoCheckMateSearch(const BitSimpleState&, int nodeLimit) const;
    void backFromCheckMateSearch() const;

    /** ログにメッセージを混ぜたいときに使う */
    std::ostream& stream() const;
  };
} // namespace osl


#endif /* _MTDF_RECORDER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
