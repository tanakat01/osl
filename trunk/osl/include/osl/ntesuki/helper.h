/* helper.h
 */
#ifndef _OSL_NTESUKI_HELPER
#define _OSL_NTESUKI_HELPER
namespace osl
{
  namespace ntesuki
  {
    template <class Search,Player P>
    class AttackHelper
    {
      unsigned int proofLimit, disproofLimit, passLeft;
      Search* searcher;
      int distance;
    public:
      AttackHelper(Search* searcher,
		   unsigned int proofLimit,
		   unsigned int disproofLimit,
		   unsigned int passLeft,
		   int distance)
	: proofLimit(proofLimit), disproofLimit(disproofLimit),
	  passLeft(passLeft), searcher(searcher), distance(distance)
      {
      }
	
      void operator()(Position p)
      {
	(*searcher).template defense<PlayerTraits<P>::opponent>
	  (proofLimit, disproofLimit, passLeft, p, distance);
      }
    }; // AttackHelper

    template <class Search,Player P>
    class DefenseHelper
    {
      unsigned int proofLimit, disproofLimit, passLeft;
      Search* searcher;
      int distance;
    public:
      DefenseHelper(Search* searcher,
		    unsigned int proofLimit,
		    unsigned int disproofLimit,
		    unsigned int passLeft,
		    int distance)
	: proofLimit(proofLimit), disproofLimit(disproofLimit),
	  passLeft(passLeft), searcher(searcher), distance(distance)
      {
      }
	
      void operator()(Position p)
      {
	(*searcher).template attack<PlayerTraits<P>::opponent>
	  (proofLimit, disproofLimit, passLeft, p, distance);
      }
    };// DefenseHelper

    inline
    unsigned int addWithSaturation(unsigned int limit, 
				   unsigned int l, unsigned int r)
    {
      if (limit < l)
	return limit;
      const unsigned int sum = l+r;
      if (limit < sum)
	return limit;
      // guard against overflow
      if (sum < l)
	return limit;
      assert(r <= sum);
      return sum;
    }
  } //ntesuki
} //osl


#endif /* _OSL_NTESUKI_HELPER */

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
