/* treeTraverser.cc
 */
#include "osl/checkmate/analyzer/treeTraverser.h"
#include "osl/checkmate/checkHashRecord.h"
#include <iostream>

osl::checkmate::analyzer::
TreeTraverser::TreeTraverser(TreeWriter& w) 
  : writer(w), leaves(0), fake(0), count_fakes(false)
{
}

osl::checkmate::analyzer::
TreeTraverser::~TreeTraverser()
{
  if (analyzerStack.size())
  {
    std::cerr << "unexpected abort in TreeTraverser\n";
    std::cerr << "current stack was \n" << analyzerStack;
  }
}

bool osl::checkmate::analyzer::
TreeTraverser::findLoopToStackByTwins(const TwinList& l) const
{
  for (TwinList::const_iterator p=l.begin(); p!=l.end(); ++p)
  {
    if (p->loopTo 
	&& (p->loopTo->isVisited 
	    || (analyzerStack.findLoop(p->loopTo) != analyzerStack.end())))
      return true;
  }
  return false;
}

bool osl::checkmate::analyzer::
TreeTraverser::findLoopToStackByStack(const TwinList& l) const
{
  for (CheckStack::const_iterator p=analyzerStack.begin(); 
       p != analyzerStack.end(); ++p)
  {
    if (l.findLoopTo(p->record))
    {
      return true;
    }
  }
  return false;
}

bool osl::checkmate::analyzer::
TreeTraverser::findLoopToStack(const TwinList& l) const
{
  const bool byTwins = findLoopToStackByTwins(l);
  //const bool byStack = findLoopToStackByStack(l);
  return byTwins;
}

void osl::checkmate::analyzer::
TreeTraverser::traverseOrNode(Move lastMove, const CheckHashRecord *record,
			      const PathEncoding& path, bool count_fakes)
{
  this->count_fakes = count_fakes;
  HashKey key;
  key.setPlayer(path.getTurn());
  analyzerStack.push_back(CheckStackEntry(0, "T-OR ", record, 
					      key, path));
  orNode(lastMove, record, key, path);
  analyzerStack.pop_back();
}

void osl::checkmate::analyzer::
TreeTraverser::traverseAndNode(Move lastMove, const CheckHashRecord *record,
			       const PathEncoding& path, bool count_fakes)
{
  this->count_fakes = count_fakes;
  HashKey key;
  key.setPlayer(path.getTurn());
  analyzerStack.push_back(CheckStackEntry(0, "T-AND", record, 
					      key, path));
  andNode(lastMove, record, key, path);
  analyzerStack.pop_back();
}


/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
