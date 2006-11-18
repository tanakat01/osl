#ifndef _ATTACK_BACK_ORACLE_POOL_H
#define _ATTACK_BACK_ORACLE_POOL_H
#include <osl/ntesuki/ntesukiRecord.h>
#include <osl/hash/hashKey.h>
#include <osl/stl/vector.h>
namespace osl
{
  namespace ntesuki
  {
    class AttackBackOraclePool
    {
      /** AttackBack に成功した手順 */
      vector<const NtesukiRecord *> success_list[NtesukiRecord::SIZE];
      /** AttackBack に失敗した手順 */
      vector<const NtesukiRecord *> fail_list[NtesukiRecord::SIZE];

      /*
       * 現在は \lambda 1 search までしか考えていないので．
       */
      typedef NtesukiRecord::Age Age;

    public:
      /**
       * 成功した手順を加える.
       * @param pass_left \lambda いくつの手順か.
       * @param key 手順の開始ノードの HashKey.
       */
      void addSuccess(int pass_left, const NtesukiRecord *record)
      {
	success_list[pass_left].push_back(record);
      }

      /**
       * 失敗した手順を加える.
       * @param pass_left \lambda いくつの手順か.
       * @param key 手順の開始ノードの HashKey.
       */
      void addFail(int pass_left, const NtesukiRecord *record)
      {
	fail_list[pass_left].push_back(record);
      }

      /**
       * 成功した手順
       */
      const NtesukiRecord* getSuccess(int pass_left, Age& age) const
      {
	if (age.getAttackBackSuccess() >= success_list[pass_left].size()) return NULL;
	const NtesukiRecord *record = success_list[pass_left][age.getAttackBackSuccess()];
	age.incAttackBackSuccess();
	return record;;
      }

      const NtesukiRecord* getFail(int pass_left, Age& age) const
      {
	if (age.getAttackBackFail() >= fail_list[pass_left].size()) return NULL;
	const NtesukiRecord *record = fail_list[pass_left][age.getAttackBackFail()];
	age.incAttackBackFail();
	return record;
      }
    };
  }//ntesuki
} //osl

#endif /* _ATTACK_BACK_ORACLE_POOL_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
