#include "osl/trace.h"
OSL_TRACE;

/* seedMap.cc
 */
#include "osl/checkmate/h_seed/seedMap.h"
#include "osl/checkmate/h_seed/features.h"
#include "osl/checkmate/h_seed/nearKing24.h"
#include "osl/checkmate/h_seed/effectKing24.h"
#include <map>
#include <string>

namespace osl
{
  namespace checkmate
  {
    namespace h_seed
    {
      class SeedMap::Table : public std::map<std::string, Features*>
      {
      };
    } // namespace h_seed
  } // namespace checkmate
} // namespace osl


osl::checkmate::h_seed::
SeedMap::SeedMap()
  : table(new Table())
{
  addUnique(new NearKing24Linear());
  addUnique(new NearKing24Squares());
  addUnique(new EffectKing24());
}

osl::checkmate::h_seed::
SeedMap::~SeedMap()
{
  for (Table::iterator p=table->begin(); p!=table->end(); ++p)
    delete p->second;
}

void osl::checkmate::h_seed::
SeedMap::addUnique(Features *f)
{
  Features*& store = (*table)[f->name()];
  assert(store == 0);
  store = f;
}

osl::checkmate::h_seed::Features* osl::checkmate::h_seed::
SeedMap::find(const char *name) const
{
  const Table::const_iterator p=table->find(name);
  if (p == table->end())
    return 0;
  return p->second;
}


/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
