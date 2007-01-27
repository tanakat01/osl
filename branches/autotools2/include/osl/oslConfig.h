/* oslConfig.h
 */
#ifndef OSL_OSLCONFIG_H
#define OSL_OSLCONFIG_H

#include <string>

namespace osl
{
  /** osl の実行環境に関する指定 */
  struct OslConfig
  {
    /** compile時に指定されたディレクトリを返す. まだ実行時の指定はできない */
    static const std::string& home();
    static const char * home_c_str();

    /** 標準の定跡ファイルを返す
     * @param filename specify to use non-standard file
     * (absolute path, or home()/data/filename otherwise)
     */
    static const char *openingBook(const std::string& filenamme="");
  private:
    static const std::string makeHome();
    static bool isGoodHome(const std::string&);
    static void trySetHome(std::string&, const std::string&);
  };
}

#endif /* OSL_OSLCONFIG_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
