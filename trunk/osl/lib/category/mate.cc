/* mate.cc
 */
#include "osl/category/mate.h"
// #include "osl/category/check.h"
#include "osl/category/promote.h"

const osl::category::ProbTable& osl::category::DirectAttackToKing8::probTable
(osl::category::Promote::probTable);
const osl::category::ProbTable& osl::category::SlowApproach::probTable
(osl::category::Promote::probTable);

/* ------------------------------------------------------------------------- */
