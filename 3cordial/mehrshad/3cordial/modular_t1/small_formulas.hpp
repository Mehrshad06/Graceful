#pragma once
#include <algorithm>
#include <stdexcept>
#include <vector>
namespace smallrule {
using ll=long long;
inline bool no(int n,ll m,ll k){if(m>k)std::swap(m,k);if(n==1||n==2)return false;
 if(n==3)return (m%2==0&&k%2==0&&(m+k)%6==0)||(m>=4&&m%2==0&&k>=2*m+3&&(k-2*m-3)%6==0)||(m==1&&((k>=9&&k%3==0)||(k>=11&&k%3==2)))||(m==2&&k>=10&&k%3==1)||(m==3&&(k==7||(k>=13&&k%3==1)));
 if(n==4)return (m==1&&(k==9||k==15||(k>=21&&k%3==0)))||(m==2&&(k==12||k==15||(k>=21&&k%3==0)))||(m==3&&(k==7||k==13||(k>=19&&k%3==1)))||(m==5&&(k==5||k==11||(k>=17&&k%3==2)));
 if(n==5){if(m%2==0&&k%2==0&&(m+k)%6==2)return true;if(m>=16&&m%2==0&&k>=2*m+5&&(k-2*m-5)%6==0)return true;if(m==1)return k==26||(k>=35&&k%3==2);if(m==6&&k==17)return true;ll threshold=-1;if(m==2)threshold=24;if(m==4)threshold=28;if(m==6)threshold=32;if(m==8)threshold=30;if(m==10)threshold=28;if(m==12)threshold=26;if(m==14)threshold=30;return threshold>=0&&k>=threshold&&(m+k)%3==2;}
 if(n==6){struct Row{ll m,threshold;int r;std::vector<ll>points;};for(auto row:{Row{1,32,2,{14,20,23,26}},Row{2,43,1,{13,22,28,31,34,37}},Row{3,54,0,{6,12,24,27,30,33,36,39,42,45,48}},Row{4,41,2,{11,23,26,29,32}},Row{5,52,1,{10,22,28,34,37,40,43,46}},Row{7,50,2,{14,20,26,32,38,41,44}},Row{9,48,0,{18,24,30,33,36,42}},Row{11,46,1,{22,28,34,40}},Row{13,44,2,{26,32,38}},Row{15,42,0,{30,36}}})if(m==row.m){if(k>=row.threshold&&k%3==row.r)return true;for(ll x:row.points)if(k==x)return true;return false;}return false;}
 throw std::runtime_error("closed rule supports n=1..6");
}
}

