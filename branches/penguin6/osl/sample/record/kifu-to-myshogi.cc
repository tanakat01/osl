/* kifu-to-myshogi.cc
 */
#include "osl/record/myshogi.h"
#include "osl/record/kakinoki.h"
#include "osl/apply_move/applyMove.h"
#include <iostream>
using namespace std;
int main(int argc, char **argv) {
  if (! argv[1] || ! osl::KakinokiFile::isKakinokiFile(argv[1]))
    return 1;
  std::string filename = argv[1];
  const osl::KakinokiFile file(filename);
  const osl::record::Record record = file.getRecord();
  osl::vector<osl::Move> moves = record.getMoves();
  osl::NumEffectState state = record.getInitialState();
  for (size_t i=0; i<moves.size(); ++i) {
    osl::NumEffectState next(state);
    osl::ApplyMoveOfTurn::doMove(next, moves[i]);
    std::cout << osl::record::myshogi::show(next, moves[i], state, true) << "\n";
    state = next;
  }
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
