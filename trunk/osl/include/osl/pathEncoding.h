/* pathEncoding.h
 */
#ifndef _PATH_ENCODING_H
#define _PATH_ENCODING_H

#include "osl/move.h"
#include "osl/misc/carray.h"
#include "osl/misc/carray2d.h"
#include <iosfwd>
namespace osl
{
  class PathEncodingTable
  {
  public:
    static const size_t MaxEncodingLength = 256;
  private:
    typedef CArray<CArray2d<unsigned long long, Position::SIZE, PTYPE_SIZE>, 
		   MaxEncodingLength> array_t;
    array_t values;
  public:
    PathEncodingTable();
    ~PathEncodingTable();
    unsigned long long get(size_t depth, Position pos, Ptype ptype) const
    {
      return values[depth](pos.index(), ptype-PTYPE_MIN);
    }
    /**
     * @return É¬¤º´ñ¿ô
     */
    unsigned long long get(size_t depth, Move m) const
    {
      const Position from = m.from();
      const Position to = m.to();
      const Ptype fromPtype = m.oldPtype();
      const Ptype toPtype = m.ptype();
      depth %= 256;
      return get(depth, from, fromPtype) + get(depth, to, toPtype) + 1;
    }
  };
  extern const PathEncodingTable Path_Encoding_Table;
  class PathEncoding
  {
    unsigned long long path;
    int depth;
  public:
    explicit PathEncoding(int d=0) : path(0), depth(d)
    {
    }
    explicit PathEncoding(Player turn, int d=0)
      : path((turn == BLACK) ? 0 : 1), depth(d)
    {
    }
    PathEncoding(const PathEncoding& org, Move m)
      : path(org.path), depth(org.depth)
    {
      pushMove(m);
    }
    Player getTurn() const { return (path % 2) ? WHITE : BLACK; }
    void pushMove(Move m)
    {
      assert((m.player() == getTurn()) || (m.isPass()));
      path += Path_Encoding_Table.get(depth, m);
      ++depth;
    }
    void popMove(Move m)
    {
      --depth;
      path -= Path_Encoding_Table.get(depth, m);
      assert((m.player() == getTurn()) || (m.isPass()));
    }
    unsigned long long getPath() const { return path; }
    int getDepth() const { return depth; }
  };

  inline bool operator==(const PathEncoding& l, const PathEncoding& r)
  {
    return l.getPath() == r.getPath();
  }
  inline bool operator!=(const PathEncoding& l, const PathEncoding& r)
  {
    return !(l == r);
  }
  std::ostream& operator<<(std::ostream&, const PathEncoding&);
} // namespace osl

#endif /* _PATH_ENCODING_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
