#!/bin/bash
n=$1; W=$2; D=${3:-6}
rm -f cnt_${n}_*.txt
for ((r=0;r<W;r++)); do
  ./cw2.exe $n --countall --split $D $r $W --time 100000 > cnt_${n}_${r}.txt 2>&1 &
done
wait
awk '{for(i=1;i<=NF;i++) if($i==":"){print $(i+1)}}' cnt_${n}_*.txt | awk "{s+=$1} END {print s}"
