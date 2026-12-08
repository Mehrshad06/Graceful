#!/bin/bash
for k in 9 10 11 12 13 14 15 16; do
  cp -f /dev/null labeling_result.json 2>/dev/null
  res=$(timeout 120 ./solvers/wf.exe $k 2>&1 | grep -iE "SUCCESS|No valid|IMPOSSIB" | head -1)
  if echo "$res" | grep -qi SUCCESS; then
    cp labeling_result.json found/n${k}.json 2>/dev/null
    echo "n=$k : GRACEFUL   ($res)"
  elif echo "$res" | grep -qi IMPOSSIB; then
    echo "n=$k : non-graceful by Rosa parity (solver pre-filter)"
  else
    echo "n=$k : no result within 120s  ($res)"
  fi
done
echo SWEEP_DONE
