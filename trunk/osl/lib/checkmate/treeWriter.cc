/* treeWriter.cc
 */
#include "osl/checkmate/treeWriter.h"
#include "osl/checkmate/checkHashRecord.h"
#include "osl/checkmate/checkMove.h"
#include "osl/checkmate/sameBoardList.h"
#include "osl/checkmate/recordSet.h"
#include "osl/moveVector.h"

// TreeWriter

osl::checkmate::
TreeWriter::TreeWriter()
  : depth(0)
{
}
osl::checkmate::
TreeWriter::~TreeWriter()
{
}

// DotWriter
osl::checkmate::
DotWriter::DotWriter(std::ostream& o, const char *name)
  : os(o), visited(new RecordSet())
{
  os << "digraph " << (name ? name : "OSL_DotWriter") << " {\n";
}

osl::checkmate::
DotWriter::~DotWriter()
{
  os << "}\n";
}

const std::string osl::checkmate::
DotWriter::header() const
{
  return "  "; 
}

namespace osl
{
  namespace 
  {
    bool primaryFocus(const ProofDisProof& pdp)
    {
      const size_t threshold = 300;
      return (! isFinal(pdp))
	&& ((getProof(pdp) > threshold) || (getDisProof(pdp) > threshold));
    }

    void writeEdge(std::ostream& os, const std::string& header,
		   const CheckHashRecord *from,
		   const CheckHashRecord *to,
		   const char *color, const char *style)
    {
      os << header << 'N' << from << " -> " << 'N' << to
	 << " [weight=0, color=" << color << ", style=" << style << "]\n";
    }
  }
}

void osl::checkmate::
DotWriter::showRecord(const CheckHashRecord *record)
{
  if (! visited->insert(record).second)
    return;
  
  os << header() << 'N' << record << ' ';
  os << "[label=\"" << record->proofDisProof 
     << "\\nd=" << record->distance
     << (record->useMaxInsteadOfSum ? "(max)" : "")
     << "\"";
  if (primaryFocus(record->proofDisProof))
    os << ",fontcolor=red";
  if (getDepth() % 2)
    os << ",shape=box";
  os << "]\n";
  // TODO: bestMove, twins

  // dominance
  if (record->finalByDominance)
  {
    writeEdge(os, header(), record->finalByDominance, record, 
	      "green", "dashed");
  }
  if (record->sameBoards)
  {
    for (SameBoardList::const_iterator p=record->sameBoards->begin();
	 p!=record->sameBoards->end(); ++p)
    {
      if (p->blackStand == record->blackStand)
	continue;
      if (p->blackStand.hasMoreThan<BLACK>(record->blackStand))
      {
	writeEdge(os, header(), record, &*p, "blue", "dotted");
      }
      // 念の為 バグ?
      if (record->blackStand.hasMoreThan<BLACK>(p->blackStand))
      {
	writeEdge(os, header(), &*p, record, "blue", "dotted");
	showRecord(&*p);
      }
    }
  }
}

void osl::checkmate::
DotWriter::showMove(const CheckMove& m)
{
  // これはどこから呼ばれるんだっけ?
}

void osl::checkmate::
DotWriter::showMoveAndRecord(const CheckHashRecord *from,
			     const CheckMove& move, 
			     const CheckHashRecord *record)
{
  showRecord(record);
  int weight = 1;
  if (move.flags.isSet(MoveFlags::Upward))
    weight = 0;
  if (from->bestMove && (*from->bestMove == move))
    weight = 2;
  if (primaryFocus(record->proofDisProof))
    weight += 1;
  const Move m = move.move;
  os << header() << 'N' << from << " -> " << 'N' << record
     << " [label=\"";
  csaShow(os, m);
  os << "\", weight=" << weight;
  if (primaryFocus(record->proofDisProof))
    os << ", color=red";
  if (from->bestMove && (*from->bestMove == move))
    os << ", style=bold";
  os << "]\n";
}

void osl::checkmate::
DotWriter::showMoves(const MoveVector& moves)
{
  if (moves.size() == 0)
    return;
  os << "// T";	// terminal
  for (MoveVector::const_iterator p=moves.begin(); p!=moves.end(); ++p)
  {
    os << ' ';
    csaShow(os, *p);
  }
  os << "\n";
}

void osl::checkmate::
DotWriter::writeln(const char *msg)
{
  os << "// " << msg << "\n";
}

// OutlineWriter

osl::checkmate::
OutlineWriter::OutlineWriter()
{
}

osl::checkmate::
OutlineWriter::~OutlineWriter()
{
}

const std::string osl::checkmate::
OutlineWriter::header() const
{
  return std::string(getDepth(), '*'); 
}

// TreeStreamWriter

osl::checkmate::
TreeStreamWriter::TreeStreamWriter(std::ostream *o)
  : os(o)
{
}
osl::checkmate::
TreeStreamWriter::~TreeStreamWriter()
{
}

void osl::checkmate::
TreeStreamWriter::showRecord(const CheckHashRecord *record)
{
  (*os) << header() << ' ' << record->proofDisProof << ' ' << record->filter;
  if (record->hasBestMove())
  {
    (*os) << " best move ";
    csaShow(*os, record->bestMove->move);
    (*os) << "(" << record->bestMove->record << ")";
  }
  (*os) << "\n";
#if 0
  (*os) << "bestResultInSolved " << record->bestResultInSolved << "\n";
#endif
  if (! record->twins.empty())
  {
    for (TwinList::const_iterator p=record->twins.begin();
	 p!=record->twins.end(); ++p)
    {
      (*os) << " [" << p->path << " ";
      csaShow(*os, p->move.move);
      (*os) << " " << p->move.record << "]";
    }
    (*os) << "\n";
  }
}

void osl::checkmate::
TreeStreamWriter::showMove(const CheckMove& m)
{
  (*os) << header() << ' ';
  csaShow(*os, m.move);
  (*os) << " " << m.flags;
  if (m.record)
  {
    (*os) << m.record->proofDisProof;
    if (! m.record->twins.empty())
    {
      (*os) << " twins " << m.record->twins.size();
      for (TwinList::const_iterator p=m.record->twins.begin(); 
	   p!=m.record->twins.end(); ++p)
      {
	(*os) << " " << p->path << " ";
	csaShow(*os, p->move.move);
      }
    }
  }
  (*os) << "\n";
}

void osl::checkmate::
TreeStreamWriter::showMoveAndRecord(const CheckHashRecord *from,
				    const CheckMove& move, 
				    const CheckHashRecord *record)
{
  const Move m = move.move;
  (*os) << header() << ' ';
  csaShow(*os, m);
  (*os) << ' ' << record->distance << ' ' << move.flags << ' '
	<< record->proofDisProof << ' ' << record->filter;
  if (record->isVisited)
    (*os) << " (v)";
  if (record->isConfluence)
    (*os) << " (c)";
  if (record->useMaxInsteadOfSum)
    (*os) << " (sum/max)";
  (*os) << ' ' << record << " up " << record->parent << " ";
  if (! record->twins.empty())
  {
    (*os) << " twins " << record->twins.size();
    for (TwinList::const_iterator p=record->twins.begin();
	 p!=record->twins.end(); ++p)
    {
      (*os) << " " << p->path << " ";
      csaShow(*os, p->move.move);
    }
  }
  if (record->hasBestMove() && record->bestMove->move)
  {
    (*os) << " best move ";
    csaShow(*os, record->bestMove->move);
    (*os) << "(" << record->bestMove->record << ")";
  }
  (*os) << "\n";
#if 0
  (*os) << "bestResultInSolved " << record->bestResultInSolved << "\n";
#endif
  if (! record->twins.empty())
  {
    for (TwinList::const_iterator p=record->twins.begin();
	 p!=record->twins.end(); ++p)
    {
      (*os) << " [" << p->path << " ";
      csaShow(*os, p->move.move);
      (*os) << " " << p->move.record << "]";
    }
    (*os) << "\n";
  }
}

void osl::checkmate::
TreeStreamWriter::showMoves(const MoveVector& moves)
{
  if (moves.size() == 0)
    return;
  (*os) << 'T';	// terminal
  for (MoveVector::const_iterator p=moves.begin(); p!=moves.end(); ++p)
  {
    (*os) << ' ';
    csaShow(*os, *p);
  }
  (*os) << "\n";
}

void osl::checkmate::
TreeStreamWriter::writeln(const char *msg)
{
  (*os) << msg << "\n";
}

// TreeFileWriter

osl::checkmate::
TreeFileWriter::TreeFileWriter(const char *filename)
  : TreeStreamWriter(0), file(filename)
{
  os = &file;
}

osl::checkmate::
TreeFileWriter::~TreeFileWriter()
{
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
