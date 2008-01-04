#!/usr/bin/zsh

# correct 28648
for i in ../../../2chkifu/*.KI2
do
  basename=$(basename $i)
  #if [[ ${basename%.KI2} < "32053" ]] then
  #  continue
  #fi
  echo $i
  #./show-ki2 <(nkf -Se $i)
  ./show-ki2 -q $i
  if [ $? -ne 0 ];then
    exit 1
  fi
done

# find ~/cprojects/gpsshogi/2chkifu -maxdepth 1 -name "*.KI2" | xargs ../../build/sample/record/gcc-4.2.3/release/address-model-64/architecture-x86/instruction-set-athlon64/qt3support-on/smp-on/threading-multi/show-ki2 -q
