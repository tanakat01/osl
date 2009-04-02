#!/bin/sh
#
# .csa filesから.kifファイルを作る
# たとえば、2chkifの棋譜を.kifに変換する
#

# 出力ファイル名
filename=2chkif.kif

#
# ここに（エラーチェック済みの）.ki2 filesがあるとする
#
indir=/dev/shm/2chkifu

#
# .kifを作成
#
bjam release csa-to-kisen && \
find "$indir" -maxdepth 1 -name "*.ki2" \
| ../../build/sample/record/gcc-4.3.3/release/address-model-64/architecture-x86/instruction-set-athlon64/qt3support-on/smp-on/csa-to-kisen -o "$filename.kif" 2>&1 | tee "$filename.log"

exit 0
