// Candidate far-regime criterion (r=0 route, divisor form):
//   YES  <=>  exists balanced targets (v1,e1) and q in [1,n] with
//             K1 = n*v1 - e1,  q | K1,  j = K1/q,  j ≡ n-m-1 (mod 2),  n-m-1 <= j <= n+m-1,
//             p=(j+m-n+1)/2,  s = v1-p-q in [0,k].
// Compare with the exact solver for k >= 2m+T; report smallest T per n with no disagreement.
#include "solver.h"
static bool farCrit(int m,int n,int k){
    long long N=m+2LL*n+k,E=(long long)n*(m+k+1);
    for(auto [v1,dl]:balancedTargets(N))for(auto [e1,De]:balancedTargets(E)){
        long long K1=(long long)n*v1-e1;
        for(int q=1;q<=n;q++){ if(K1%q)continue; long long j=K1/q;
            if(((j-(n-m-1))%2+2)%2)continue; if(j<n-m-1||j>n+m-1)continue;
            long long p=(j+m-n+1)/2, s=v1-p-q; if(s<0||s>k)continue; return true;}
    }
    return false;
}
int main(int argc,char**argv){
    int n1=atoi(argv[1]),n2=atoi(argv[2]),MM=atoi(argv[3]),KK=atoi(argv[4]);
    for(int n=n1;n<=n2;n++){ auto core=buildCore(n);
        // for each m, find largest k (<=KK, k>=m) where exact != crit; record k-2m
        int worst=-100000; int wm=0,wk=0; long long fnY=0,fnN=0;
        for(int m=1;m<=MM;m++){ for(int k=KK;k>=m;k--){ bool ex=solveAla(m,n,k,core,nullptr), fc=farCrit(m,n,k);
                if(ex!=fc){ if(k-2*m>worst){worst=k-2*m;wm=m;wk=k;} if(ex)fnY++; else fnN++; break; } } }
        printf("n=%2d: agreement for all k>=2m+T with T=%d (last disagreement m=%d k=%d)\n",n,worst+1,wm,wk); fflush(stdout);
    }
}
