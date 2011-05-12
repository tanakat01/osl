/* binaryIO.h
 */
#ifndef OSL_BINARYIO_H
#define OSL_BINARYIO_H
#include <vector>
#include <iosfwd>

namespace osl
{
  namespace misc
  {
    struct BinaryIO
    {
      static void read(std::istream&, std::vector<int>& data);
      static void write(std::ostream&, const std::vector<int>& data);

      static void read(std::istream&, std::vector<double>& data);
      static void write(std::ostream&, const std::vector<double>& data);
    };
  }    
}

#endif /* OSL_BINARYIO_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
