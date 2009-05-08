#!/bin/sh
#
# .csa filesから.kifファイルを作る
# たとえば、Floodgateの対戦で、gps_l vs bonanzaのすべての棋譜を.kifに変換する
#

# 出力ファイル名
filename=gps_l_vs_bona

#
# ~/cprojects/gpsshogi/wdoor-kifuにFloodgateのすべての棋譜があるとして、
# gps_l vs bonanaの棋譜を書き出す
#
# ruby1.8 ~/rubyprojects/shogi-server/utils/csa-filter.rb --players gps_l,bonanza ~/cprojects/gpsshogi/wdoor-kifu > $filename.files

#
# その棋譜リストをもとに、.kifを作成
#
bjam release csa-to-kisen && \
cat $filename.files | ../../build/sample/record/gcc-4.3.3/release/address-model-64/architecture-x86/instruction-set-athlon64/qt3support-on/smp-on/csa-to-kisen -o $filename.kif 2>&1 | tee wdoor-to-kisen.log

exit 0
