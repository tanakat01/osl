#include "osl/trace.h"
OSL_TRACE;

/* standardMoveGenerator.cc
 */
#include "osl/category/standardMoveGenerator.h"
#include "osl/category/categoryListUtil.h"
#include "osl/category/categoryListUtil.tcc"
#include "osl/category/classify.tcc"
#include "osl/category/probTable.tcc"
#include "osl/numEffectState.h"

namespace osl
{
  namespace category
  {
    // explicit instantiation
    template void CategoryListUtil::
    gatherAllMoves<StandardMoveGenerator>(const CategoryEnv&, MoveLogProbSet&);
#ifdef __APPLE__
    template void CategoryListUtil::generate<KingEscape>(CategoryEnv const&, MoveLogProbVector&);
    template void CategoryListUtil::generate<JoiningPawns>(CategoryEnv const&, MoveLogProbVector&);
    template void CategoryListUtil::generate<ContinueCapture>(CategoryEnv const&, MoveLogProbVector&);
    template void CategoryListUtil::generate<ImmediateEscape>(CategoryEnv const&, MoveLogProbVector&);
    template void CategoryListUtil::generate<AddEffectToLastMove>(CategoryEnv const&, MoveLogProbVector&);
    template void CategoryListUtil::generate<DropAfterOpposingPawn>(CategoryEnv const&, MoveLogProbVector&);
    template void CategoryListUtil::generate<SilverHeadOfLastKnight>(CategoryEnv const&, MoveLogProbVector&);
    template void CategoryListUtil::generate<ImmediateAntiPawnPromotion>(CategoryEnv const&, MoveLogProbVector&);
    template void CategoryListUtil::generate<Check>(CategoryEnv const&, MoveLogProbVector&);
    template void CategoryListUtil::generate<Escape<(Ptype)14> >(CategoryEnv const&, MoveLogProbVector&);
    template void CategoryListUtil::generate<Escape<(Ptype)15> >(CategoryEnv const&, MoveLogProbVector&);
    template void CategoryListUtil::generate<Capture<(Ptype)11> >(CategoryEnv const&, MoveLogProbVector&);
    template void CategoryListUtil::generate<Capture<(Ptype)12> >(CategoryEnv const&, MoveLogProbVector&);
    template void CategoryListUtil::generate<Capture<(Ptype)13> >(CategoryEnv const&, MoveLogProbVector&);
    template void CategoryListUtil::generate<Capture<(Ptype)14> >(CategoryEnv const&, MoveLogProbVector&);
    template void CategoryListUtil::generate<Capture<(Ptype)15> >(CategoryEnv const&, MoveLogProbVector&);
    template void CategoryListUtil::generate<Capture<(Ptype)9> >(CategoryEnv const&, MoveLogProbVector&);
    template void CategoryListUtil::generate<StandardClassifier>(CategoryEnv const&, MoveLogProbVector&);
    template void CategoryListUtil::generate<TakeBack>(CategoryEnv const&, MoveLogProbVector&);
    template void osl::category::Classify<osl::category::CategoryList<osl::category::Escape<(osl::Ptype)9>, osl::category::CategoryList<osl::category::Escape<(osl::Ptype)13>, osl::category::CategoryList<osl::category::Capture<(osl::Ptype)10>, osl::category::CategoryList<osl::category::AddEffectToLastEffect, osl::category::CategoryList<osl::category::StabInTheBack, osl::category::CategoryList<osl::category::Promote, osl::category::CategoryList<osl::category::SideAttack, osl::category::CategoryList<osl::category::SideAttackDrop, osl::category::CategoryList<osl::category::AddEffect, osl::category::CategoryList<osl::category::AddSupport, osl::category::CategoryList<osl::category::DirectAttackToKing8, osl::category::CategoryList<osl::category::DirectDefenseToKing8, osl::category::CategoryList<osl::category::SilverHeadOfKnight, osl::category::CategoryList<osl::category::SlowApproach, osl::category::CategoryList<osl::category::Escape<(osl::Ptype)12>, osl::category::CategoryList<osl::category::Escape<(osl::Ptype)11>, osl::category::CategoryList<osl::category::Escape<(osl::Ptype)10>, osl::category::CategoryList<osl::category::AntiPromotion, osl::category::CategoryList<osl::category::EnteringKing, osl::category::CategoryList<osl::category::PtypePosition, osl::category::NullCategory> > > > > > > > > > > > > > > > > > > > >::generate(osl::category::CategoryEnv const&, osl::MoveLogProbVector&);
#endif

  } // namespace category
} // namespace category

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
