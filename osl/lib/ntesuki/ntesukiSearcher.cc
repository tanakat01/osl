#include "osl/ntesuki/ntesukiSearcher.tcc"

template int osl::ntesuki::NtesukiSearcher::search<BLACK>();
template int osl::ntesuki::NtesukiSearcher::search<WHITE>();

template class osl::ntesuki::NtesukiSearcher::StateModifier<BLACK>;
template class osl::ntesuki::NtesukiSearcher::StateModifier<WHITE>;


