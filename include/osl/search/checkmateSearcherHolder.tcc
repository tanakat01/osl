/* checkmateSearcherHolder.tcc
 */
#ifndef OSL_CHECKMATESEARCHERHOLDER_TCC
#define OSL_CHECKMATESEARCHERHOLDER_TCC

#include "osl/search/checkmateSearcherHolder.h"
#include "osl/stl/hash_map.h"
#include "osl/stl/pointerHash.h"
#include "osl/misc/lightMutex.h"
#include <boost/shared_ptr.hpp>

template <class Checkmate>
struct osl::search::CheckmateSearcherHolder<Checkmate>::Table
  : public hash_map<const Worker*, boost::shared_ptr<Checkmate> >
{
  typedef hash_map<const Worker*, boost::shared_ptr<Checkmate> > base_t;
  typedef misc::LightMutex Mutex;
  Mutex mutex;
  const Checkmate *seed;

  explicit Table(const Checkmate& seed)
    : seed(&seed)
  {
  }
  Checkmate *clone(const Worker *key)
  {
    Mutex::scoped_lock lk(mutex);
    boost::shared_ptr<Checkmate>& result = base_t::operator[](key);
    if (! result)
      result.reset(new Checkmate(*seed));
    return result.get();
  }
  void clear()
  {
    Mutex::scoped_lock lk(mutex);
    // 別スレッド行きの方が良いか
    base_t::clear();
  }
};

template <class Checkmate>
osl::search::CheckmateSearcherHolder<Checkmate>::
CheckmateSearcherHolder(const Checkmate& seed)
  : table(new Table(seed))
{
}

template <class Checkmate>
osl::search::CheckmateSearcherHolder<Checkmate>::
~CheckmateSearcherHolder()
{
}

template <class Checkmate>
Checkmate *
osl::search::CheckmateSearcherHolder<Checkmate>::
clone(const Worker *key)
{
  return table->clone(key);
}

template <class Checkmate>
void osl::search::CheckmateSearcherHolder<Checkmate>::
clear()
{
  table->clear();
}

#endif /* OSL_CHECKMATESEARCHERHOLDER_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
