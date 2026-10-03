#!/bin/bash
# sa_ext_one.sh n t k TIME : A-extension ansatz via annealing, up to 3 seeds
for seed in 1 2 3; do
  ./sa.exe 1 $1 $2 $3 --ext --time $4 --seed $seed > sa_ext/$1_$2_$3.txt 2>&1
  if grep -q FOUND sa_ext/$1_$2_$3.txt; then exit 0; fi
done
