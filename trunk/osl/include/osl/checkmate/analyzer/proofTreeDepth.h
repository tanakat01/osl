#ifndef _PROOFTREEDEPTH_H
#define _PROOFTREEDEPTH_H
#include <boost/scoped_ptr.hpp>
namespace osl
{
  namespace checkmate
  {
    class CheckHashRecord;
    namespace analyzer
    {
      /**
       * 詰までの手数を数える.
       * 詰将棋ルーチン次第で，無駄合なども含まれるため
       * 人間の感覚と一致するとは限らない．
       */
      class ProofTreeDepth
      {
	class Table;
	boost::scoped_ptr<Table> table;
      public:
	ProofTreeDepth();
	~ProofTreeDepth();
	unsigned int depth(const CheckHashRecord *record, bool is_or_node) const;
      private:
	unsigned int orNode(const CheckHashRecord *record) const;
	unsigned int andNode(const CheckHashRecord *record) const;
      };
    } // namespace analyzer
  } // namespace checkmate
}

#endif /* _PROOFTREEDEPTH_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
