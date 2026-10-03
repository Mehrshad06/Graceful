#!/bin/bash
# run gclassify for every core class with n in [$1,$2]
for n in $(seq $1 $2); do for t in $(seq 1 $n); do
  cnt=$(./gcount.exe $n $t)
  for gi in $(seq 1 $cnt); do ./gclassify.exe $n $t $gi 150 6 cls/cls_n${n}_t${t}_G${gi}.txt; echo "done n=$n t=$t G$gi"; done
done; done
