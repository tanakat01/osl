#ifndef _CHECKMATE_H_SEEED_FEATURES_H
#define _CHECKMATE_H_SEEED_FEATURES_H
#include "osl/state/numEffectState.h"
#include <iosfwd>
namespace osl
{
  namespace stat
  {
    class SparseInstance;
  } // namespace stat
  namespace checkmate
  {
    namespace h_seed
    {
      class Features
      {
      public:
	virtual ~Features();
	virtual void init(const NumEffectState& state, Player defender)=0;
	virtual void load(std::istream&)=0;
	virtual void save(std::ostream&) const=0;

	virtual const stat::SparseInstance makeInstance() const=0;
	virtual const char *name() const=0;
	virtual int maxIndex() const=0;
      };

      inline std::ostream& operator<<(std::ostream& os, const Features& f)
      {
	f.save(os);
	return os;
      }
      inline std::istream& operator>>(std::istream& is, Features& f)
      {
	f.load(is);
	return is;
      }
      
    } // namespace h_seed
  } // namespace checkmate
} // namespace osl

#endif /* _CHECKMATE_H_SEEED_FEATURES_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
