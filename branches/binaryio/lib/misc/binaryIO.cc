/* binaryIO.cc
 */
#include "osl/misc/binaryIO.h"
#include <boost/serialization/serialization.hpp>
#include <boost/serialization/vector.hpp>
#include <boost/archive/binary_iarchive.hpp>
#include <boost/archive/binary_oarchive.hpp>
#include <boost/iostreams/filtering_streambuf.hpp>
#include <boost/iostreams/filter/bzip2.hpp>
#include <iostream>

namespace osl
{
  namespace
  {
    template <class T>
    void read_vector(std::istream& is, std::vector<T>& data)
    {
      boost::iostreams::filtering_streambuf<boost::iostreams::input> filter;
      filter.push(boost::iostreams::bzip2_decompressor());
      filter.push(is);
      std::istream in(&filter);

      boost::archive::binary_iarchive ia(in);
      ia >> data;
    }
    template <class T>
    void write_vector(std::ostream& os, const std::vector<T>& data)
    {
      boost::iostreams::filtering_streambuf<boost::iostreams::output> filter;
      filter.push(boost::iostreams::bzip2_compressor());
      filter.push(os);
      std::ostream out(&filter);
    
      boost::archive::binary_oarchive oa(out);
      oa << data;
    }
  }
}

void osl::misc::BinaryIO::read(std::istream& is, std::vector<int>& data)
{
  read_vector(is, data);
}
void osl::misc::BinaryIO::write(std::ostream& os, const std::vector<int>& data)
{
  write_vector(os, data);
}

void osl::misc::BinaryIO::read(std::istream& is, std::vector<double>& data)
{
  read_vector(is, data);
}
void osl::misc::BinaryIO::write(std::ostream& os, const std::vector<double>& data)
{
  write_vector(os, data);
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
