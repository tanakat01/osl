/* configuration.h
 */
#ifndef OSL_BRINKMATE_CONFIGURATION_H
#define OSL_BRINKMATE_CONFIGURATION_H

namespace osl
{
  namespace brinkmate
  {
    struct Configuration
    {
      /** n手必死まで探す */
      int depth;
      /** 詰めろの選別に使うノード数: 少ないと false negativeになる */
      int threatmate_node;
      /** 即詰に使うノード数: 少ないと false negativeになる */
      int checkmate_node;
      /** 受け側からの王手を読む数: 少ないと false positive になる */
      int defense_checkmove_count;
      /** 受け側からの即詰を読むノード数: 少ないと false positive になる */
      int defense_checkmate_node;

      Configuration() : depth(0), threatmate_node(0), checkmate_node(0),
			defense_checkmove_count(0), defense_checkmate_node(0)
      {
      }
    };
  } // namespace brinkmate
} // namespace osl

#endif /* OSL_BRINKMATE_CONFIGURATION_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
