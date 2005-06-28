/* endgameEval.h
 */
#ifndef EVAL_PPAIR_ENDGAMEEVAL_H
#define EVAL_PPAIR_ENDGAMEEVAL_H

#include "osl/eval/ppair/piecePairWithStand.h"
#include "osl/eval/ppair/piecePairTable.h"

namespace osl
{
  namespace eval
  {
    namespace ppair
    {
      class EndgameTable : public PiecePairTable<signed short>
      {
      public:
	EndgameTable();
	~EndgameTable();
	/**
	 * @return successful load
	 * @param filename PiecePairRawTable 用のファイル
	 */
	bool setUp(const char *filename) const;

	/** user must initialize this before use */
	static const EndgameTable Table;
      };

      /**
       * (obsolete) 評価関数: PiecePairRawEval に PieceEval の点数を
       * 玉の位置を考慮しながら加えたもの
       */
      class EndgameEval
	: public PiecePairWithStand<EndgameTable>
      {
      public:
	typedef PiecePairWithStand<EndgameTable> base_t;
	explicit EndgameEval(const SimpleState& state) 
	  : base_t(state)
	{
	}
      };
      
    } // namespace ppair
    using ppair::EndgameTable;
    using ppair::EndgameEval;
  } // namespace eval
} // namespace osl


#endif /* EVAL_PPAIR_ENDGAMEEVAL_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
