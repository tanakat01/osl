/* treeWriter.h
 */
#ifndef _CHECK_TREEWRITER_H
#define _CHECK_TREEWRITER_H

#include "osl/move.h"
#include <boost/scoped_ptr.hpp>
#include <string>
#include <iosfwd>
#include <fstream>

namespace osl
{
  class MoveVector;
  namespace checkmate
  {
    class CheckHashRecord;
    class CheckMove;
    /**
     * CheckTableAnalyzer で探索木を出力
     */
    class TreeWriter
    {
      int depth;
    public:
      TreeWriter();
      virtual ~TreeWriter();
      void incDepth() { ++depth; }
      void decDepth() { --depth; }
      virtual const std::string header() { return ""; }
      int getDepth() const { return depth; }
      virtual void showRecord(const CheckHashRecord *record) {}
      virtual void showMove(const CheckMove& m) {}
      virtual void showMoveAndRecord(const CheckHashRecord *from,
				     const CheckMove& move, const CheckHashRecord *record) {}
      virtual void showMoves(const MoveVector& moves) {}
      virtual void writeln(const char *msg) {}
    };

    class RecordSet;
    /**
     * dot (www.graphviz.org) 用.
     * log の出力にはむかないと思われる．
     */
    class DotWriter : public TreeWriter
    {
      std::ostream& os;
      boost::scoped_ptr<RecordSet> visited;
    public:
      explicit DotWriter(std::ostream&, const char *graphname=0);
      ~DotWriter();
      const std::string header() const;
      void showRecord(const CheckHashRecord *record);
      void showMove(const CheckMove& m);
      void showMoveAndRecord(const CheckHashRecord *from,
			     const CheckMove& move, const CheckHashRecord *record);
      void showMoves(const MoveVector& moves);
      void writeln(const char *msg);
    };
    

    /**
     * Emacs の outline-mode 用
     */
    class OutlineWriter : public TreeWriter
    {
    public:
      OutlineWriter();
      virtual ~OutlineWriter();
      const std::string header() const;
    };

    class TreeStreamWriter : public OutlineWriter
    {
    protected:
      std::ostream *os;
    public:
      TreeStreamWriter(std::ostream *);
      ~TreeStreamWriter();
      void showRecord(const CheckHashRecord *record);
      void showMove(const CheckMove& m);
      void showMoveAndRecord(const CheckHashRecord *from,
			     const CheckMove& move, const CheckHashRecord *record);
      void showMoves(const MoveVector& moves);
      void writeln(const char *msg);
    };

    class TreeFileWriter : public TreeStreamWriter
    {
      std::ofstream file;
    public:
      TreeFileWriter(const char *filename);
      ~TreeFileWriter();
    };
    
  } // namespace checkmate
} // namespace osl


#endif /* _CHECK_TREEWRITER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
