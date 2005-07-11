#ifndef _ATTACK_BACK_ORACLE_POOL_H
#define _ATTACK_BACK_ORACLE_POOL_H
#include <osl/ntesuki/pdNtesukiRecord.h>
#include <osl/hash/hashKey.h>
#include <osl/stl/vector.h>
namespace osl
{
  namespace ntesuki
  {
    class AttackBackOraclePool
    {
      /** AttackBack に成功した手順 */
      vector<const PdNtesukiRecord *> success_list[PdNtesukiRecord::SIZE];
      /** AttackBack に失敗した手順 */
      vector<const PdNtesukiRecord *> fail_list[PdNtesukiRecord::SIZE];

      /*
       * 現在は \lambda 1 search までしか考えていないので．
       */
      typedef PdNtesukiRecord::Age Age;

    public:
      /**
       * 成功した手順を加える.
       * @param pass_left \lambda いくつの手順か.
       * @param key 手順の開始ノードの HashKey.
       */
      void addSuccess(int pass_left, const PdNtesukiRecord *record)
      {
	success_list[pass_left].push_back(record);
      }

      /**
       * 失敗した手順を加える.
       * @param pass_left \lambda いくつの手順か.
       * @param key 手順の開始ノードの HashKey.
       */
      void addFail(int pass_left, const PdNtesukiRecord *record)
      {
	fail_list[pass_left].push_back(record);
      }

      /**
       * 成功した手順
       */
      const PdNtesukiRecord* getSuccess(int pass_left, Age& age) const
      {
	if (age.getAttackBackSuccess() >= success_list[pass_left].size()) return NULL;
	const PdNtesukiRecord *record = success_list[pass_left][age.getAttackBackSuccess()];
	age.incAttackBackSuccess();
	return record;;
      }

      const PdNtesukiRecord* getFail(int pass_left, Age& age) const
      {
	if (age.getAttackBackFail() >= fail_list[pass_left].size()) return NULL;
	const PdNtesukiRecord *record = fail_list[pass_left][age.getAttackBackFail()];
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
