#include <osl/record.h>
#include <osl/csa.h>
#include <iomanip>
#include "effectTest.h"
using namespace osl;

void effectTest::setUp(){
#if __GNUC__==2
  std::istrstream 
#else
  std::istringstream 
#endif
  iss(
"P1+NY+TO *  *  *  * -OU-KE-KY\n"
"P2 *  *  *  *  * -GI-KI *  *\n"
"P3 * +RY *  * +UM * -KI-FU-FU\n"
"P4 *  * +FU-FU *  *  *  *  *\n"
"P5 *  * -KE * +FU *  * +FU *\n"
"P6-KE *  * +FU+GI-FU *  * +FU\n"
"P7 *  * -UM *  *  *  *  *  *\n"
"P8 *  *  *  *  *  *  *  *  * \n"
"P9 * +OU * -GI *  *  *  * -NG\n"
"P+00HI00KI00KE00KY00FU00FU00FU00FU00FU00FU\n"
"P-00KI00KY00FU00FU\n"
"P-00AL\n"
"+\n");
  ICsaRecordStream irs(iss);
  Record rec;
  irs.load(&rec);
  state=irs.getState();
}

void effectTest::testShow(){
  std::cout << "Ruke Mask=0x" << std::setbase(16) << PtypeTraits<RUKE>::moveMask << std::endl;
  std::cout << "Ruke Mask=0x" << std::setbase(16) << ptypeTable.getMoveMask(RUKE)<< std::endl;
  for(int i=PTYPEO_MIN;i<=PTYPEO_MAX;i++){
    PtypeO ptypeO=static_cast<PtypeO>(i);
    std::cout << ptypeO << ",0x" << std::setbase(16) <<
      ptypeOToEffectPass.getEffectPass(ptypeO) << std::endl;
  }
}
void effectTest::testGen(){
  NumBitmapEffectTable effectTable(state);
  std::cout << state;
  std::cout << effectTable;
}
