#include "osl/trace.h"
OSL_TRACE;

/* mtdfRecorder.cc
 */
#include "osl/search/searchRecorder.h"
#include "osl/moveLogProb.h"
#include "osl/evalTraits.h"
#include "osl/pawnMaskState.h"
#include "osl/search/realizationProbability.h"
#include "osl/record/csa.h"
#include <fstream>
#include <iostream>
#include <cassert>
#include <unistd.h>

const char *checkmateFileName = "currentCheck.csa";

/** 以下を define しないと 詰将棋の結果を全て記録する */
#define SELECT_CHECKMATE_LOG

/** 以下を定義すると詰将棋に入った時の局面を別ファイルに保存する */
// #define CHECKMATE_SEARCHER_DEBUG

osl::search::NullRecorder::~NullRecorder()
{
}

/* ------------------------------------------------------------------------- */

osl::search::CountRecorder::CountRecorder()
  : numTerminalNodes(0), numLeafNodes(0), numTotalNodes(0)
{
}

osl::search::CountRecorder::~CountRecorder()
{
}

void osl::search::
CountRecorder::finishSearch(const MoveLogProb& bestMove, int lastF,
			    bool verbose) const
{
#if 0
  // iterative deepening をするとちょっとうるさい
  std::cerr << "search finished\t" << bestMove << "\t" << lastF << "\n";
  std::cerr << "  terminal: " << numTerminalNodes << "\n";
  std::cerr << "      leaf: " << numLeafNodes << "\n";
  std::cerr << "     total: " << numTotalNodes << "\n";
#endif
  if (verbose)
    std::cerr << "total number of nodes: " << numTotalNodes << "\n";
}

/* ------------------------------------------------------------------------- */

static bool showAllValues = false;
struct osl::search::SearchRecorder::Recorder
{
  std::ofstream os;
  /** 現在の深さ(表示加工用) */
  int current_depth;
  /** 探索を開始した時点でのlimit */
  int initial_limit;
  int log_margin;
  
  Recorder(const char *filename) 
    : os(filename),
      current_depth(0), initial_limit(0),
      log_margin(RealizationProbability::tableMove)
  {
  }
  std::ostream& stream()
  {
    assert(os);
#if 0
    os << current_depth << ':';
#endif
    for (int i=0; i<=current_depth; ++i)
      os << '*';
    os << ' ';
    return os;
  }
  /** 変な名前だけど記録を取る深さに収まっている事を調べる */
  bool notSoDeep(int limit) const
  {
    return 
#ifdef SELECT_CHECKMATE_LOG
      (limit <= initial_limit) // SearchTable::CheckmateSpecialDepth が来ることがある
      && 
#endif
      (initial_limit - limit) <= log_margin;
  }
  void flush()
  {
#if 1
    os << std::flush;
#endif    
  }
};

osl::search::
SearchRecorder::SearchRecorder(const char *filename)
  : recorder(new Recorder(filename))
{
}

osl::search::
SearchRecorder::~SearchRecorder()
{
}

void osl::search::
SearchRecorder::setLogMargin(int margin)
{
  recorder->log_margin = margin;
}

void osl::search::
SearchRecorder::recordInvalidMoveInTable(const MoveLogProb& move, int limit) const
{
#if 0
  if (recorder->notSoDeep(limit))
#endif
    stream() << "?? invalid move in table " << move.getMove() 
	     << " limit " << limit << "\n";
}
void osl::search::
SearchRecorder::newCategory(const char *name, int limit) const
{
  if (recorder->notSoDeep(limit))
  {
    ++recorder->current_depth;
    stream() << "(" << name << ")\n";
    --recorder->current_depth;
    recorder->flush();
  }
}


void osl::search::
SearchRecorder::tryMove(const MoveLogProb& m, int lastF, int limit) const
{
  ++recorder->current_depth;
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

void osl::search::
SearchRecorder::retryMove(const MoveLogProb& m, int lastF, int limit,
			int retryCount) const
{
  ++recorder->current_depth;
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

void osl::search::
SearchRecorder::recordValue(const MoveLogProb& m, int val, bool betterMove, int limit) const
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
  CountRecorder::recordValue(m,val,betterMove,limit);
  --recorder->current_depth;
}

void osl::search::
SearchRecorder::recordLeaf(int val, int limit) const
{
  CountRecorder::recordLeaf(val, limit);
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

void osl::search::
SearchRecorder::tableHitLowerBound(Player p, int val, int lastF, int limit) const
{
  if (recorder->notSoDeep(limit))
  {
    stream() << "==| table answered " << lowerChar(p) << val
	     << " for " << p << " lastF " << lastF << "\n";
    recorder->flush();
  }
}

void osl::search::
SearchRecorder::tableHitUpperBound(Player p, int val, int lastF, int limit) const
{
  if (recorder->notSoDeep(limit))
  {
    stream() << "==| table answered " << higherChar(p) << val
	     << " for " << p << " lastF " << lastF << "\n";
    recorder->flush();
  }  
}

void osl::search::
SearchRecorder::tableStoreLowerBound(Player p, const MoveLogProb& bestMove, int val, int limit) const
{
  assert(isValid(bestMove.getMove()));
  if (recorder->notSoDeep(limit-100)) // 末端は無視
  {
    std::ostream& os = stream();
    os << "|== table store " << lowerChar(p) << val << " ";
    csaShow(os, bestMove.getMove());
    os << " limit " << limit << "\n";
    recorder->flush();
  }
}

void osl::search::
SearchRecorder::tableStoreUpperBound(Player p, const MoveLogProb& bestMove, int val, int limit) const
{
  assert(isValid(bestMove.getMove()));
  if (recorder->notSoDeep(limit-100)) // 末端は無視
  {
    std::ostream& os = stream();
    os << "|== table store " << higherChar(p) << val << " ";
    csaShow(os, bestMove.getMove());
    os << " limit " << limit << "\n";
    recorder->flush();
  }
}

void osl::search::
SearchRecorder::recordTopLevelLowFail(const MoveLogProb& /* best */, int lastF) const
{
  stream() << "low fail,  lastF=" << lastF << "\n";
  stream() << "       terminal: " << numTerminalNodes << "\n";
  stream() << "           leaf: " << numLeafNodes << "\n";
  stream() << "          total: " << numTotalNodes << "\n";
}
void osl::search::
SearchRecorder::recordTopLevelHighFail(const MoveLogProb& bestMove, int lastF) const
{
  stream() << "high fail, lastF=" << lastF << " " << bestMove << "\n";
  stream() << "       terminal: " << numTerminalNodes << "\n";
  stream() << "           leaf: " << numLeafNodes << "\n";
  stream() << "          total: " << numTotalNodes << "\n";
}

void osl::search::
SearchRecorder::startSearch(int limit) const
{
  stream() << "\nnew search\n";
  recorder->initial_limit = limit;
  CountRecorder::startSearch(limit);
}
void osl::search::
SearchRecorder::finishSearch(const MoveLogProb& bestMove, int lastF,
			     bool verbose) const
{
  stream() << "search finished\t" << bestMove << "\t" << lastF << "\n";
  stream() << "  terminal: " << numTerminalNodes << "\n";
  stream() << "      leaf: " << numLeafNodes << "\n";
  stream() << "     total: " << numTotalNodes << "\n";
  CountRecorder::finishSearch(bestMove, lastF, verbose);
}

void osl::search::
SearchRecorder::gotoCheckmateSearch(const PawnMaskState& state, int nodeLimit) const
{
#ifdef CHECKMATE_SEARCHER_DEBUG
  std::ofstream os(checkmateFileName, std::ios::app);
  os << state;
  os << nodeLimit << "\n";
#endif
}

void osl::search::
SearchRecorder::backFromCheckmateSearch() const
{
#ifdef CHECKMATE_SEARCHER_DEBUG
  std::ofstream os(checkmateFileName, std::ios::app);
  os << "done\n";
#endif
}

void osl::search::
SearchRecorder::checkmateStatus(int nodeCount) const
{
  stream() << "checkmateStatus\t" << nodeCount << "\n";
}

std::ostream& osl::search::
SearchRecorder::stream() const
{
  return recorder->stream();
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
