#!/bin/bash
for a in "15 -9 22 1393" "17 5 15 2077" "21 -15 26 4429" "23 5 16 5847"; do set -- $a
  s=$(date +%s)
  ./zonedesc.exe $1 $2 $(( $4 + 30 )) 
  ./zonerows.exe $1 $2 $3 $4
  echo "n=$1 total time $(( $(date +%s)-s ))s"
done
echo ZONEDONE
