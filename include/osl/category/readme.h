namespace osl
{
  /**
   * 実現確率に基づく指手生成
   * 
   * このディレクトリには，探索で用いるための指手生成コードがある．
   * 現在提供されているクラスは以下の2種類:
   * - FWMoveGen 全ての手を等確率で生成
   * - StandardMoveGenerator 色々なものの組み合わせ
   * 
   * 探索用指手生成クラスは，部分的な指手生成クラス(カテゴリ)を組み合わせて
   * 作る．組合わせには CategoryList を使う．
   * 
   * カテゴリにはいくつかの種類がある:
   * - 確率による種類 (see categoryTraits.h)
   *   FIXED, STANDARD, SPECIAL
   * - 機能による種類
   *   分類 (isInCategory), 生成 (generate)
   *   両方出来るものも可．
   * 
   * 探索との組み合わせ:
   * - 手を生成可能なカテゴリを， CategoryList でつなげると探索で使用可能となる
   * - 分類しかできないカテゴリも Classify と組み合わせることで使用可能となる
   *   Classify は，全ての手を生成した後で分類しながら確率をつける
   *     
   * カテゴリの使い方
   * - CategoryUtil
   *   FIXED/STANDARD/SPECIAL の種類によるinterface の違いを吸収する．
   *   - 手を作るためには以下のようにする．
   *     CategoryUtil<カテゴリ>::generate(const CategoryEnv&, MoveLogProbVector&);
   *   - CategoryUtil::getIndexIf その手が表の何番目の確率を使うかを返す
   *     自動調整用
   * - CategoryListUtil
   *   CategoryList を操作するための関数が用意されている
   * 
   * カテゴリの名前:
   * - Immediate と付くクラスは 直前の指手に対する何か。
   *   長くなるので，名前を表す文字列に ! をつけて Immediate でないバージョンと
   *   区別することがある
   * 
   * カテゴリの作り方
   * - 名前を決める getName() を実装する
   * - 確率の種類(FIXED, ...)を決めて，データファイルを作る
   * - 機能を決める
   * -- 分類させる場合は， isInCategory() を実装する
   * -- 生成させる場合は， generate() を実装する
   * - GPS将棋で使う場合は，StandardMoveGenerator の適当な場所に組み込む
   *
   * カテゴリ集の作り方
   * - 各カテゴリを CategoryList でつなげる．先頭から順に使われる
   * - 分類しかできないものは，Classify の中にいれること．
   * - サンプル: StandardMoveGenerator, FWMoveGen
   * 
   * コンパイル時間の削減:
   * 探索関係のコードはそれだけで，コンパイルに時間がかかるので
   * 手生成のコードとは分けてコンパイルしたい．
   * - 各カテゴリの generate は重そうなら .tcc や .cc に分離する
   * - 探索は CategoryListUtil::generate を定義を知らずに使用することにする
   * - standardMoveGenerator.cc や fullWidth.cc で 
   *   CategoryListUtil::gatherAllMoves,generate と 
   *   各カテゴリの generate を instantiate する
   */
  namespace category
  {
  }
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
