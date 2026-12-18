# Verify Amir's handwritten formula

Core: p disjoint K(t,t), p positive odd, n=p*t, m=t*h; t,h,k positive.

Compile in this directory:
```
g++ -std=c++17 -O2 verify_amir.cpp -o verify_amir.exe
```

PowerShell examples:
```
.erify_amir.exe --test
.erify_amir.exe --construct 3 2 2 5
.erify_amir.exe --construct 3 1 1 1 --message
python independent_verify.py
```

The --message flag checks the different D formula typed in the message. It is intentionally rejected in the counterexample. Default construction uses the correct D formula already written in the handwritten PDF. Each result includes an explicit verified boolean and diagnostic. Whole-graph verification has a resource limit q<=3,000,000; the written theorem has no such computational limit.
