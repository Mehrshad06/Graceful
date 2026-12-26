// All six-column profiles for degrees 7 and 8. No graph is tested.
#include<bits/stdc++.h>
using namespace std;
using H=array<int,3>;
int main(){
 for(int d:{7,8}){
  vector<H> types;
  for(int i=0;i<=d;i++)for(int j=0;j<=d-i;j++)types.push_back({i,j,d-i-j});
  int required[3]={};
  for(int i=-2*d;i<=2*d;i++)for(int j=-2*d;j<=2*d;j++)
   if(i*i+j*j+(i+j)*(i+j)<=2*d*d)required[(i-j+30*d)%3]++;
  long long total[3]={},full[3]={};int best[3]={};
  #pragma omp parallel for num_threads(5) schedule(dynamic)
  for(int first=0;first<types.size();first++){
   H h[6];h[0]=types[first];int t[3]={},f[3]={},b[3]={};
   function<void(int,int)> rec=[&](int j,int start){
    if(j<6){for(int i=start;i<types.size();i++){h[j]=types[i];rec(j+1,i);}return;}
    int m=0;for(auto v:h)m+=v[1]+2*v[2];m%=3;t[m]++;
    int w[]={0,0,1,1,2,2};bool seen[49][49]={};int cnt=0;
    do{
     int x=0,y=0;
     for(int i=0;i<6;i++)x+=h[i][w[i]],y+=h[i][(w[i]+1)%3];
     if(seen[x][y])continue;
     seen[x][y]=true;x-=2*d;y-=2*d;
     cnt+=x*x+y*y+(x+y)*(x+y)<=2*d*d;
    }while(next_permutation(w,w+6));
    b[m]=max(b[m],cnt);f[m]+=cnt==required[m];
   };
   rec(1,first);
   #pragma omp critical
   for(int i=0;i<3;i++){total[i]+=t[i];full[i]+=f[i];best[i]=max(best[i],b[i]);}
  }
  for(int i=0;i<3;i++)cout<<"d "<<d<<" m "<<i<<" total "<<total[i]<<" full "<<full[i]<<" maximum "<<best[i]<<" required "<<required[i]<<endl;
 }
}
