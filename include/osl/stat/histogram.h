/* histogram.h
 */
#ifndef _HISTOGRAM_H
#define _HISTOGRAM_H

#include <boost/scoped_array.hpp>
#include <iosfwd>
namespace osl
{
  namespace stat
  {
    /**
     * ヒストグラム
     * 今のところ開始は0から
     */
    class Histogram
    {
      boost::scoped_array<size_t> data;
      size_t length;
      size_t width;
    public:
      Histogram(size_t w, size_t len);
      ~Histogram();
      size_t safeIndex(size_t i) const
      {
	return (i >= length) ? length-1 : i;
      }
      size_t& frequency(size_t i) { return data[safeIndex(i)]; }
      void add(size_t value) { ++frequency(value/width); }
      size_t frequency(size_t i) const { return data[safeIndex(i)]; }
      void show(std::ostream& os) const;

      /** 結果を合算する length や width が異なっていたら何もしない*/
      void merge(const Histogram&);
    };
  } // namespace stat
} // namespace osl

#endif /* _HISTOGRAM_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
