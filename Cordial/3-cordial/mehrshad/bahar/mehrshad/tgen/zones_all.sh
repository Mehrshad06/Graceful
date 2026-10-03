#!/bin/bash
# zones_all.sh n : for every classification cls/cls_n{n}_t*_G*.txt that contains zones or irregular lines,
# run gzone on each such class (D = diagonal, W = k-side wedge, V = m-side wedge), store the active tuples
# in zones/, and rerun gclassify with rows/columns extended to the largest zone threshold m0.
n=$1; mkdir -p zones
PAT='ZONE\|irregular line(s) between'
for f in cls/cls_n${n}_t*_G*.txt; do
  grep -q "$PAT" $f || continue
  b=$(basename $f .txt); t=$(echo $b | sed 's/.*_t\([0-9]*\)_G.*/\1/'); g=$(echo $b | sed 's/.*_G\([0-9]*\)/\1/')
  M=0; : > zones/${b}_summary.txt
  while read -r line; do
    al=$(echo "$line" | sed 's/.*m=\([0-9]\), k=\([0-9]\) (mod 6).*/\1/'); ka=$(echo "$line" | sed 's/.*m=\([0-9]\), k=\([0-9]\) (mod 6).*/\2/')
    if echo "$line" | grep -q "DIAGONAL"; then mode=D; c=0;
    elif echo "$line" | grep -q "YES for k<=2m"; then mode=W; c=$(( $(echo "$line" | sed 's/.*YES for k<=2m\([-+][0-9]*\).*/\1/') + 1 ));
    else mode=V; c=$(( $(echo "$line" | sed 's/.*YES for m<=2k\([-+][0-9]*\).*/\1/') + 1 )); fi
    out=zones/${b}_${al}_${ka}_${mode}.txt
    ./gzone.exe $n $t $g $al $ka $mode $c 40 $out > zones/${b}_${al}_${ka}_${mode}.log
    m0=$(grep "^m0 = " zones/${b}_${al}_${ka}_${mode}.log | sed 's/m0 = \([0-9]*\).*/\1/')
    mis=$(grep "mismatches" zones/${b}_${al}_${ka}_${mode}.log | sed 's/.*= //')
    act=$(grep "^active elements" zones/${b}_${al}_${ka}_${mode}.log)
    echo "class ($al,$ka) mode $mode c=$c : m0=$m0 ; $act ; window mismatches=$mis" >> zones/${b}_summary.txt
    [ "$m0" -gt "$M" ] && M=$m0
  done < <(grep "$PAT" $f)
  ./gclassify.exe $n $t $g 150 6 $f $M
  echo "zones done $b (m0max=$M)"
done
