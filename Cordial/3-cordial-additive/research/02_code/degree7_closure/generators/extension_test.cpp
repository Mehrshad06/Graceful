#include<bits/stdc++.h>
using namespace std;using H=array<int,3>;
H add(H a,H b){for(int i=0;i<3;i++)a[i]+=b[i];return a;}
H conv(H a,H b){H c={};for(int i=0;i<3;i++)for(int j=0;j<3;j++)c[(i+j)%3]+=a[i]*b[j];return c;}
bool balanced(H h){return *max_element(h.begin(),h.end())-*min_element(h.begin(),h.end())<=1;}
vector<H> comps(int n){vector<H> r;for(int i=0;i<=n;i++)for(int j=0;j<=n-i;j++)r.push_back({i,j,n-i-j});return r;}
vector<H> balanced_comps(int n){auto r=comps(n);r.erase(remove_if(r.begin(),r.end(),[](H h){return !balanced(h);}),r.end());return r;}
int main(){
 ofstream fail("extension_failures.txt"),cert("extension_witnesses.txt");
 auto block=comps(7);int total=0,bad=0;
 for(int n=10;n<=12;n++)for(int m=1;m<=3;m++)for(int k=1;k<=3;k++){
  int cases=0,failed=0;
  for(H A:comps(m))for(H D:comps(k))for(H V:balanced_comps(2*n+m+k))for(H E:balanced_comps(n*(m+k+7))){
   cases++;H B,C;bool good=false;
   for(H b:block)for(H c:block){
    if(!balanced(add(add(V,b),c)))continue;
    H edge=add(add(E,conv(A,b)),add(conv(b,c),conv(c,D)));
    if(balanced(edge)){B=b;C=c;good=true;break;}
   }
   auto &out=good?cert:fail;
   out<<n<<" "<<m<<" "<<k<<" ";for(H h:{A,D,V,E})for(int x:h)out<<x<<" ";
   if(good){for(H h:{B,C})for(int x:h)out<<x<<" ";}
   out<<"\n";failed+=!good;
  }
  total+=cases;bad+=failed;cout<<n<<" "<<m<<" "<<k<<" "<<cases<<" "<<failed<<endl;
 }
 cout<<"TOTAL "<<total<<" FAILED "<<bad<<endl;
}

