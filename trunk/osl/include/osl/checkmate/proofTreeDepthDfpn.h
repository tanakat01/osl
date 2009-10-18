/* proofTreeDepthDfpn.h
 */
#ifndef OSL_PROOFTREEDEPTHDFPN_H
#define OSL_PROOFTREEDEPTHDFPN_H

#include "osl/hash/hashKey.h"
#include <boost/scoped_ptr.hpp>
namespace osl
{
  namespace state
  {
    class NumEffectState;
  }
  namespace checkmate
  {
    class CheckHashRecord;
    class DfpnTable;
    /**
     * 詰までの手数を数える.
     * 詰将棋ルーチン次第で，無駄合なども含まれるため
     * 人間の感覚と一致するとは限らない．
     */
    class ProofTreeDepthDfpn
    {
      class Table;
      boost::scoped_ptr<Table> table;
    public:
      explicit ProofTreeDepthDfpn(const DfpnTable& table);
      ~ProofTreeDepthDfpn();
      int depth(const HashKey& key, const state::NumEffectState& state, bool is_or_node) const;
    private:
      int orNode(const HashKey& key) const;
      int andNode(const HashKey& key) const;
    };
  } // namespace checkmate
}


#endif /* OSL_PROOFTREEDEPTHDFPN_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
