/* treeWriter.cc
 */
#include "osl/checkmate/treeWriter.h"
#include "osl/checkmate/checkHashRecord.h"
#include "osl/checkmate/checkMove.h"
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

const std::string osl::checkmate::
TreeWriter::header() const
{
  return std::string(depth, '*'); 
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
  (*os) << "bestResultInSolved " << record->bestResultInSolved << "\n";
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
TreeStreamWriter::showMoveAndRecord(const CheckMove& move, 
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
  (*os) << "bestResultInSolved " << record->bestResultInSolved << "\n";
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
