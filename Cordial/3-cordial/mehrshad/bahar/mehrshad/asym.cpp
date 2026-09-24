// Asymptotic status: for k = K + t (K huge, multiple of 6) report which residues t mod 6 fail.
// Also classify: "FP" = explained by far-parity (m even, n odd, and the failing k are exactly
// those with every balanced target having e1 !≡ v1 (mod 2)).
#include "solver.h"
static bool farParityBlocked(int m,int n,long long k){
    if(m%2||n%2==0) return false;
    long long N=m+2LL*n+k,E=(long long)n*(m+k+1);
    for(auto [v1,dl]:balancedTargets(N))for(auto [e1,De]:balancedTargets(E)) if(((e1-v1)%2+2)%2==0) return false;
    return true;
}
int main(int argc,char**argv){
    int n1=atoi(argv[1]),n2=atoi(argv[2]),MM=atoi(argv[3]); long long K=6000000;
    for(int n=n1;n<=n2;n++){auto core=buildCore(n); printf("n=%d:",n); int cnt=0;
        for(int m=1;m<=MM;m++){ string bad,why; for(int t=0;t<6;t++){ long long k=K+t;
                bool y=solveAla(m,n,(int)k,core,nullptr); bool fp=farParityBlocked(m,n,k);
                if(!y){ bad+=char('0'+t); if(!fp) why+=char('0'+t);} else if(fp) printf(" [CONTRA m=%d t=%d]",m,t);}
            if(!why.empty()){printf(" m=%d{%s}",m,why.c_str());cnt++;}
        } printf("   (#m with non-far-parity asymptotic NO: %d)\n",cnt); fflush(stdout);}
}
