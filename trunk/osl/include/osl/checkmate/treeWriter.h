/* treeWriter.h
 */
#ifndef _CHECK_TREEWRITER_H
#define _CHECK_TREEWRITER_H

#include "osl/move.h"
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
      const std::string header() const;
      int getDepth() const { return depth; }
      virtual void showRecord(const CheckHashRecord *record) {}
      virtual void showMove(const CheckMove& m) {}
      virtual void showMoveAndRecord(const CheckMove& move, const CheckHashRecord *record) {}
      virtual void showMoves(const MoveVector& moves) {}
      virtual void writeln(const char *msg) {}
    };

    class TreeStreamWriter : public TreeWriter
    {
    protected:
      std::ostream *os;
    public:
      TreeStreamWriter(std::ostream *);
      ~TreeStreamWriter();
      void showRecord(const CheckHashRecord *record);
      void showMove(const CheckMove& m);
      void showMoveAndRecord(const CheckMove& move, const CheckHashRecord *record);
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
