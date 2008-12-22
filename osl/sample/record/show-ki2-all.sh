#!/usr/bin/zsh

dir="${1:-../../../2chkifu}"

for i in $dir/*.(ki2|KI2)
do
  basename="$(basename $i)"
  echo $i
  "$(dirname $0)/show-ki2" <(nkf -Se "$i")
  #./show-ki2 -q $i
  if [ $? -ne 0 ];then
    exit 1
  fi
done
