/* checkMateRecorder.cc
 */
#include "osl/checkmate/checkMateRecorder.h"
#include "osl/checkmate/checkHashRecord.h"
#include "osl/checkmate/checkMoveList.h"
#include "osl/checkmate/checkStack.h"
#include "osl/simpleState.h"
#include "osl/stl/string.h"
#include <iostream>
#include <fstream>
#include <signal.h>

/** この値は必要に応じて編集する */
int osl::checkmate::CheckMateRecorder::DepthTracer::maxVerboseLogDepth=1;
int osl::checkmate::CheckMateRecorder::DepthTracer::maxLogDepth=32;
/** depth の初期値は 0 に固定 */
int osl::checkmate::CheckMateRecorder::DepthTracer::depth=0;
osl::checkmate::CheckMove *osl::checkmate::CheckMateRecorder::nextMove;
const char * osl::checkmate::CheckMateRecorder::leaveReason=0;
const osl::SimpleState* osl::checkmate::CheckMateRecorder::currentState=0;

std::ostream& osl::checkmate::CheckMateRecorder::DepthTracer::stream()
{
  static std::ofstream nullStream("/dev/null");
  if (DepthTracer::maxVerboseLogDepth <= depth)
    return nullStream;
  return CheckMateRecorder::stream();
}

namespace osl
{
  namespace checkmate
  {
    static CheckStack checkStack;
#ifdef CHECKMATE_DEBUG    
    void print_check_stack(int)
    {
      printf("oops\n");
      printf("stack size %d\n", checkStack.size());
      CheckMateRecorder::dumpStack();
    }
    class CheckSignalInitializer
    {
    public:
      CheckSignalInitializer()
      {
	signal(SIGINT, print_check_stack);
      }
    } initializer;
#endif
  } // namespace checkmate
} // namespace osl

namespace
{
  std::ostream& makeOutlineStream()
  {
    static std::ofstream os("checkmate.log");
    os << ";;; -*-mode:outline-*-\n"
       << "* root\n";
    return os;
  }
  osl::string makeHeader(int depth)
  {
    assert(depth >= 0);
    osl::string header(depth+1, '*');
    header += ' ';
    return header;
  }
}

std::ostream& osl::checkmate::CheckMateRecorder::stream()
{
#if 0
  return std::cerr;
#endif
  static std::ostream& os = makeOutlineStream();
  return os;
}


void osl::checkmate::CheckMateRecorder::dumpStack()
{
  if (currentState)
    std::cerr << *currentState << "\n";
  std::cerr << checkStack;
  if (! checkStack.empty())
    checkStack[checkStack.size()-1].record->dump(std::cerr, 3);
}

void osl::checkmate::CheckMateRecorder::
dumpRecord(const SimpleState& state,
	   const CheckHashRecord *record, 
	   unsigned int proofLimit,
	   unsigned int disProofLimit,
	   unsigned int currentProofNumber,
	   unsigned int currentDisProofNumber)
{
  stream() << "CheckMateRecorder::dumpRecord\n";
  stream() << "proofLimit " << proofLimit << "\n"
	   << "disProofLimit " << disProofLimit << "\n"
	   << "cur proofNumber " << currentProofNumber << "\n"
	   << "cur disProofNumber " << currentDisProofNumber << "\n";
  stream() << state;
  stream() << record << "\n";
  if (record)
  {
    record->dump(stream(), 1);
  }
  stream() << std::flush;
}

void osl::checkmate::CheckMateRecorder::writeRootLog(const char *msg, unsigned int tableSize,
				     unsigned int continuousNoExpandLoop)
{
#ifdef CHECKMATE_DEBUG
  if (DepthTracer::maxVerboseLogDepth <= 1)
    return;
  stream() << msg << " table " << tableSize
	   << " continuousNoExpandLoop "<< continuousNoExpandLoop << "\n"
	   << std::flush;
#endif
}

void osl::checkmate::CheckMateRecorder::stat(const char *msg, Player P,
			     unsigned int tableSize,
			     unsigned int totalNodeCount, 
			     unsigned int totalNodeLimit)
{
  std::cerr << msg << " (" << P << ") "
	    << tableSize << "/"
	    << totalNodeCount << "/" << totalNodeLimit << std::endl;
}

void osl::checkmate::
CheckMateRecorder::enter(int depth, const char *name, 
			 CheckHashRecord *record, 
			 const HashKey& key, const PathEncoding& path,
			 unsigned int proofLimit, unsigned int disProofLimit)
{
  checkStack.push_back(CheckStackEntry(nextMove, name, record, key, path,
				       proofLimit, disProofLimit));

  if (DepthTracer::maxVerboseLogDepth <= depth)
    return;

  stream() << makeHeader(depth) << "==> " << name << " ";
  if (nextMove)
  {
    csaShow(stream(), nextMove->move);
    if (nextMove->record != record)
    {
      std::cerr << "nextMove->record " << nextMove->record
		<< " != record " << record << " " << nextMove->move << "\n";
      stream() << "nextMove->record " << nextMove->record
	       << " != record " << record << " " << nextMove->move << "\n";
    }
  }
  else
    stream() << "root";
  stream() << " limit(" << proofLimit << "," << disProofLimit << ")";
  if (record)
  {
    stream() << " depth " << record->distance
	     << " " << record->proofDisProof
	     << " #moves " << record->moves.size();
#if 0
    // TODO: 内訳の表示
    if (! record->interposeMoves.empty())
      stream() << " i " << record->interposeMoves.size();
    if (! record->noPromoteMoves.empty())
      stream() << " np " << record->noPromoteMoves.size();
    if (! record->upwardMoves.empty())
      stream() << " up " << record->upwardMoves.size();
#endif
    if (record->isConfluence)
      stream() << " (c)";
    if (record->useMaxInsteadOfSum)
      stream() << " (max)";
  }
  stream() << ' ' << record << ' ' << path << "\n" << std::flush;
#ifdef CHECKMATE_DEBUG
#  if 0
  if (record)
    record->dump(stream(), 1);
#  endif
#endif
}
  
void osl::checkmate::CheckMateRecorder::leave(int depth, const char *name, 
			      const CheckHashRecord *record)
{
  checkStack.pop_back();

  if (DepthTracer::maxVerboseLogDepth <= depth)
    return;
  
  stream() << makeHeader(depth) << "<== " << name << " "
	   << "(" << record->distance << ") "
	   << record->proofDisProof;
  if (leaveReason)
  {
    stream() << " " << leaveReason;
    leaveReason = 0;
  }
  stream() << " " << record << "\n" << std::flush;
}

void osl::checkmate::
checkAbort(const char *func, const char *file, int line, const char *exp)
{
  std::cerr << "check_assert failed: (" << exp << "), function " << func
	    << ", file " << file << ", line " << line << ".\n";
  CheckMateRecorder::dumpStack();
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
