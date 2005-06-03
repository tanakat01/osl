/* seedMap.h
 */
#ifndef _SEED_MAP_H
#define _SEED_MAP_H

#include <boost/scoped_ptr.hpp>
namespace osl
{
  namespace checkmate
  {
    namespace h_seed
    {
      class Features;
      class SeedMap
      {
	class Table;
	boost::scoped_ptr<Table> table;
      public:
	SeedMap();
	~SeedMap();
      private:
	/**
	 * 所有権移転
	 * @param f new したものを渡す
	 */
	void addUnique(Features *f);
      public:
	Features* find(const char *name) const;
      };
    } // namespace h_seed
  } // namespace checkmate
} // namespace osl

#endif /* _SEED_MAP_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
