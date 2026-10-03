#!/bin/bash
# ext_one.sh n t k TIME : A-extension ansatz (m=1, a=q, B labels = {0..n-1})
n=$1; t=$2; k=$3; T=$4
q=$(( n*(1+t+k) ))
./gsearch.exe 1 $n $t $k --fix A=0:$q --range B 0 $((n-1)) --time $T > ext/${n}_${t}_${k}.txt 2>&1
