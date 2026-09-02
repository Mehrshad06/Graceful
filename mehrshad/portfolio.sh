#!/bin/bash
# Long portfolio search for the open cases; logs any true graceful labeling.
for n in 7 9 8 11 13 12; do
  found=0
  for s in $(seq 1 40); do
    out=$(./anneal3.exe $n $s 18 2>/dev/null)
    if echo "$out" | grep -q "GRACEFUL"; then
      echo "############ FOUND n=$n seed=$s ############"
      echo "$out"; found=1; break
    fi
  done
  [ $found -eq 0 ] && echo ">>>> n=$n : no graceful labeling found in portfolio (min-cost search)"
done
echo "PORTFOLIO DONE"
