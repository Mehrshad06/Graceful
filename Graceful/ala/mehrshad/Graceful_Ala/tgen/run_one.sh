#!/bin/bash
# run_one.sh m n t k TIME  -> runs/m_n_t_k.txt
./gsearch.exe $1 $2 $3 $4 --time $5 > runs/$1_$2_$3_$4.txt 2>&1
