/* mtdfRecorder.cc
 */
#include "osl/search/searchRecorder.h"
#include "osl/moveLogProb.h"
#include "osl/evalTraits.h"
#include "osl/bitSimpleState.h"
#include "osl/search/realizationProbability.h"
#include <fstream>
#include <iostream>
#include <cassert>
#include <unistd.h>

const char *checkMateFileName = "currentCheck.csa";

/** 以下を define しないと 詰将棋の結果を全て記録する */
#define SELECT_CHECKMATE_LOG

/** 以下を定義すると詰将棋に入った時の局面を別ファイルに保存する */
// #define CHECKMATE_SEARCHER_DEBUG

osl::MtdfNullRecorder::~MtdfNullRecorder()
{
}

/* ------------------------------------------------------------------------- */

osl::MtdfCountRecorder::MtdfCountRecorder()
  : numTerminalNodes(0), numLeafNodes(0), numTotalNodes(0)
{
}

osl::MtdfCountRecorder::~MtdfCountRecorder()
{
}

void osl::
MtdfCountRecorder::finishSearch(const MoveLogProb& bestMove, int lastF) const
{
#if 0
  // iterative deepening をするとちょっとうるさい
  std::cerr << "search finished\t" << bestMove << "\t" << lastF << "\n";
  std::cerr << "  terminal: " << numTerminalNodes << "\n";
  std::cerr << "      leaf: " << numLeafNodes << "\n";
  std::cerr << "     total: " << numTotalNodes << "\n";
#endif
  std::cerr << "total number of nodes: " << numTotalNodes << "\n";
}

/* ------------------------------------------------------------------------- */

static bool showAllValues = false;
struct osl::MtdfRecorder::Recorder
{
  std::ofstream os;
  /** 現在の深さ(表示加工用) */
  int currentDepth;
  /** 探索を開始した時点でのlimit */
  int initialLimit;
  int logMargin;
  
  Recorder(const char *filename) 
    : os(filename),
      currentDepth(0), logMargin(RealizationProbability::tableMove)
  {
  }
  std::ostream& stream()
  {
    assert(os);
    os << currentDepth << ':';
    for (int i=0; i<currentDepth; ++i)
      os << "  ";
    return os;
  }
  /** 変な名前だけど記録を取る深さに収まっている事を調べる */
  bool notSoDeep(int limit) const
  {
    return 
#ifdef SELECT_CHECKMATE_LOG
      (limit <= initialLimit) // SearchTable::CheckMateSpecialDepth が来ることがある
      && 
#endif
      (initialLimit - limit) <= logMargin;
  }
  void flush()
  {
#if 1
    os << std::flush;
#endif    
  }
};

osl::
MtdfRecorder::MtdfRecorder(const char *filename)
  : recorder(new Recorder(filename))
{
}

osl::
MtdfRecorder::~MtdfRecorder()
{
}

void osl::
MtdfRecorder::setLogMargin(int margin)
{
  recorder->logMargin = margin;
}

void osl::
MtdfRecorder::recordInvalidMoveInTable(const MoveLogProb& move, int limit) const
{
#if 0
  if (recorder->notSoDeep(limit))
#endif
    stream() << "?? invalid move in table " << move.getMove() 
	     << " limit " << limit << "\n";
}
void osl::
MtdfRecorder::newCategory(const char *name, int limit) const
{
  if (recorder->notSoDeep(limit))
  {
    ++recorder->currentDepth;
    stream() << "(" << name << ")\n";
    --recorder->currentDepth;
    recorder->flush();
  }
}


void osl::
MtdfRecorder::tryMove(const MoveLogProb& m, int lastF, int limit) const
{
  ++recorder->currentDepth;
  if (recorder->notSoDeep(limit-100)) // 末端ではtryMove を無視
  {
    std::ostream& os = stream();
    os << "==> ";
    csaShow(os, m.getMove());
    os << " " << m.getLogProb() << "\t" 
       << "lastF: " << lastF << " limit: " << limit << "\n";
    recorder->flush();
  }
}

void osl::
MtdfRecorder::retryMove(const MoveLogProb& m, int lastF, int limit,
			int retryCount) const
{
  ++recorder->currentDepth;
  if (recorder->notSoDeep(limit)) // 再探索は必ず記録しないとややこしい
  {
    std::ostream& os = stream();
    os << "ex" << retryCount << "> ";
    csaShow(os, m.getMove());
    os << " " << m.getLogProb() << "\t" 
       << "lastF: " << lastF << " limit: " << limit << "\n";
    recorder->flush();
  }
}

void osl::
MtdfRecorder::recordValue(const MoveLogProb& m, int val, bool betterMove, int limit) const
{
  if (recorder->notSoDeep(limit)
      && (showAllValues || betterMove))
  {
    std::ostream& os = stream();
    os << "<== " << val << "\t";
    csaShow(os, m.getMove());
    os << "\n";
    recorder->flush();    
  }
  MtdfCountRecorder::recordValue(m,val,betterMove,limit);
  --recorder->currentDepth;
}

void osl::
MtdfRecorder::recordLeaf(int val, int limit) const
{
  MtdfCountRecorder::recordLeaf(val, limit);
#if 0
  if (recorder->notSoDeep(limit))
  {
    stream() << "--- " << val << "\n";
    recorder->flush();    
  }
#endif
}

static const char *lowerChar(osl::Player p) 
{
  return (p == osl::BLACK) ? "B (lb)>" : "W (lb)<";
}
static const char *higherChar(osl::Player p) 
{
  return (p == osl::BLACK) ? "B (ub)<" : "W (ub)>";
}

void osl::
MtdfRecorder::tableHitLowerBound(Player p, int val, int lastF, int limit) const
{
  if (recorder->notSoDeep(limit))
  {
    stream() << "==| table answered " << lowerChar(p) << val
	     << " for " << p << " lastF " << lastF << "\n";
    recorder->flush();
  }
}

void osl::
MtdfRecorder::tableHitUpperBound(Player p, int val, int lastF, int limit) const
{
  if (recorder->notSoDeep(limit))
  {
    stream() << "==| table answered " << higherChar(p) << val
	     << " for " << p << " lastF " << lastF << "\n";
    recorder->flush();
  }  
}

void osl::
MtdfRecorder::tableStoreLowerBound(Player p, const MoveLogProb& bestMove, int val, int lastF, int limit) const
{
  assert(isValid(bestMove.getMove()));
  if (recorder->notSoDeep(limit-100)) // 末端は無視
  {
    std::ostream& os = stream();
    os << "|== table store " << lowerChar(p) << val
       << " lastF " << lastF << " ";
    csaShow(os, bestMove.getMove());
    os << " limit " << limit << "\n";
    recorder->flush();
  }
}

void osl::
MtdfRecorder::tableStoreUpperBound(Player p, const MoveLogProb& bestMove, int val, int lastF, int limit) const
{
  assert(isValid(bestMove.getMove()));
  if (recorder->notSoDeep(limit-100)) // 末端は無視
  {
    std::ostream& os = stream();
    os << "|== table store " << higherChar(p) << val
       << " lastF " << lastF << " ";
    csaShow(os, bestMove.getMove());
    os << " limit " << limit << "\n";
    recorder->flush();
  }
}

void osl::
MtdfRecorder::recordTopLevelLowFail(const MoveLogProb& /* best */, int lastF) const
{
  stream() << "low fail,  lastF=" << lastF << "\n";
  stream() << "       terminal: " << numTerminalNodes << "\n";
  stream() << "           leaf: " << numLeafNodes << "\n";
  stream() << "          total: " << numTotalNodes << "\n";
}
void osl::
MtdfRecorder::recordTopLevelHighFail(const MoveLogProb& bestMove, int lastF) const
{
  stream() << "high fail, lastF=" << lastF << " " << bestMove << "\n";
  stream() << "       terminal: " << numTerminalNodes << "\n";
  stream() << "           leaf: " << numLeafNodes << "\n";
  stream() << "          total: " << numTotalNodes << "\n";
}

void osl::
MtdfRecorder::startSearch(int limit) const
{
  stream() << "\nnew search\n";
  recorder->initialLimit = limit;
  MtdfCountRecorder::startSearch(limit);
}
void osl::
MtdfRecorder::finishSearch(const MoveLogProb& bestMove, int lastF) const
{
  stream() << "search finished\t" << bestMove << "\t" << lastF << "\n";
  stream() << "  terminal: " << numTerminalNodes << "\n";
  stream() << "      leaf: " << numLeafNodes << "\n";
  stream() << "     total: " << numTotalNodes << "\n";
  MtdfCountRecorder::finishSearch(bestMove, lastF);
}

void osl::
MtdfRecorder::gotoCheckMateSearch(const BitSimpleState& state, int nodeLimit) const
{
#ifdef CHECKMATE_SEARCHER_DEBUG
  std::ofstream os(checkMateFileName, std::ios::app);
  os << state;
  os << nodeLimit << "\n";
#endif
}

void osl::
MtdfRecorder::backFromCheckMateSearch() const
{
#ifdef CHECKMATE_SEARCHER_DEBUG
  std::ofstream os(checkMateFileName, std::ios::app);
  os << "done\n";
#endif
}

void osl::
MtdfRecorder::checkMateStatus(int nodeCount) const
{
  stream() << "checkMateStatus\t" << nodeCount << "\n";
}

std::ostream& osl::
MtdfRecorder::stream() const
{
  return recorder->stream();
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
