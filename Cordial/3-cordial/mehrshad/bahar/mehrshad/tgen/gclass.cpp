// gclass n t gi M mmod kmod mod : print YES/NO map for points with m%mod==mmod? (all residues if mod=0) within [1,M]^2, restricted to class Z (N=E=0 mod 3) and given parities
#include "gcore.h"
using namespace gc;
int main(int argc,char**argv){ int n=atoi(argv[1]),t=atoi(argv[2]),gi=atoi(argv[3]),M=atoi(argv[4]),pm=atoi(argv[5]),pk=atoi(argv[6]);
 auto Gs=enumerate(n,t); auto P=computeProfile(Gs[gi-1]);
 printf("n=%d t=%d G%d  class Z (N=E=0 mod3), m%%2=%d k%%2=%d ; rows m, cols k: '#'=NO '.'=YES ' '=not in class\n",n,t,gi,pm,pk);
 for(int m=1;m<=M;m++){ string row; for(int k=1;k<=M;k++){ long long N=m+2*n+k,E=(long long)n*(m+k+t); bool inZ=(N%3==0&&E%3==0&&m%2==pm&&k%2==pk); if(!inZ){row+=' ';continue;} row+= solveG(m,k,P)?'.':'#'; } printf("%3d %s\n",m,row.c_str()); } }
