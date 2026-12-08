#!/bin/bash
for n in $(seq 1 24); do
  G=$(( (3*n*n)/2 + 40 )); [ $G -lt 200 ] && G=200
  s=$(date +%s)
  ./classify3.exe $n $G 6 results2/cls_n$n.txt 2> results2/cls_n$n.err
  rc=$?
  echo "n=$n G=$G exit=$rc time=$(( $(date +%s)-s ))s  unresolved=$(grep -c UNRESOLVED results2/cls_n$n.txt) zones=$(grep -c ZONE results2/cls_n$n.txt) $(head -1 results2/cls_n$n.err)"
done
echo ALLDONE
