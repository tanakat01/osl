/* pathEncoding.h
 */
#ifndef _PATH_ENCODING_H
#define _PATH_ENCODING_H

#include "osl/move.h"
#include "osl/carray2d.h"
namespace osl
{
  class PathEncodingTable
  {
  public:
    static const size_t MaxEncodingLength = 256;
  private:
    typedef CArray<CArray2d<unsigned long long, POSITION_SIZE, PTYPE_SIZE>, 
		   MaxEncodingLength> array_t;
    array_t values;
  public:
    PathEncodingTable();
    ~PathEncodingTable();
    unsigned long long get(size_t depth, Position pos, Ptype ptype) const
    {
      return values[depth](pos, ptype-PTYPE_MIN);
    }
    unsigned long long get(size_t depth, Move m) const
    {
      const Position from = getFrom(m);
      const Position to = getTo(m);
      const Ptype fromPtype = getOldPtype(m);
      const Ptype toPtype = getPtype(m);
      depth %= 256;
      return get(depth, from, fromPtype) + get(depth, to, toPtype);
    }
  };
  extern PathEncodingTable pathEncodingTable;
  class PathEncoding
  {
    unsigned long long path;
  public:
    PathEncoding() : path(0)
    {
    }
    void pushMove(size_t depth, Move m)
    {
      path += pathEncodingTable.get(depth, m);
    }
    void popMove(size_t depth, Move m)
    {
      path -= pathEncodingTable.get(depth, m);
    }
    unsigned long long getPath() const { return path; }
  };

  inline bool operator==(const PathEncoding& l, const PathEncoding& r)
  {
    return l.getPath() == r.getPath();
  }
  inline bool operator!=(const PathEncoding& l, const PathEncoding& r)
  {
    return !(l == r);
  }
} // namespace osl

#endif /* _PATH_ENCODING_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
