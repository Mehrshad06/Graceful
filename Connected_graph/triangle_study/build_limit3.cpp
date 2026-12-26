#include <algorithm>
#include <array>
#include <bitset>
#include <fstream>
#include <iostream>
#include <vector>
#include <map>
#include <string>
using namespace std;
using State=array<int,4>;
using Row=bitset<1369>; constexpr int LIMIT=3;
vector<State> states;
int indices[2401];
Row balanced;
int width(int a,int b){return max({0,a,b})-min({0,a,b});}
int code(State s){
 int out=0;
 for(int x:s){if(x < -LIMIT || x>LIMIT)return -1;out=7*out+x+3;}
 return out;
}
State turn(State s,int t){
 auto [a,b,c,d]=s;
 if(t==1)return {-b,a-b,d-c,-c};
 if(t==2)return {b-a,-a,-d,c-d};
 return s;
}
State add(State a,State b){for(int i=0;i<4;i++)a[i]+=b[i];return a;}
State unit(int c){return c==0?State{0,0,1,0}:c==1?State{0,0,0,1}:State{0,0,-1,-1};}
void include(vector<int>& out,State s){int i=code(s);if(i>=0&&indices[i]>=0)out.push_back(indices[i]);}
vector<Row> family;
vector<array<int,3>> expressions;
map<string,int> expressionOf;
int nextOperation=-1,nextLeft=-1,nextRight=-1;
void saveExpressions(int final){
 ofstream out("outputs/triangle_study/failure_limit3.json");
 out<<"{\"final\":"<<final<<",\"expressions\":[";
 bool first=true;
 for(auto e:expressions){if(!first)out<<',';first=false;out<<'['<<e[0]<<','<<e[1]<<','<<e[2]<<']';}
 out<<"]}\n";
}
bool insert(Row row){
 for(auto& x:family)if((x&row)==x)return false;
 int id=expressions.size();
 expressions.push_back({nextOperation,nextLeft,nextRight});
 expressionOf[row.to_string()]=id;
 if((balanced&row).none()){saveExpressions(id);throw runtime_error("No balanced state");}
 family.erase(remove_if(family.begin(),family.end(),[&](Row x){return (x&row)==row;}),family.end());
 family.push_back(row);
 return true;
}
int main(int argc, char** argv){
 fill(indices,indices+2401,-1);
 for(int a=-LIMIT;a<=LIMIT;a++)for(int b=-LIMIT;b<=LIMIT;b++)for(int c=-LIMIT;c<=LIMIT;c++)for(int d=-LIMIT;d<=LIMIT;d++){
  if(max(width(a,b),width(c,d))>LIMIT)continue;
  State s={a,b,c,d};indices[code(s)]=states.size();
  if(max(width(a,b),width(c,d))<=1)balanced.set(states.size());
  states.push_back(s);
 }
 vector<vector<array<vector<int>,3>>> transitions(states.size(),vector<array<vector<int>,3>>(states.size()));
 for(int i=0;i<int(states.size());i++)for(int j=0;j<int(states.size());j++){
  auto a=states[i],b=states[j];
  include(transitions[i][j][0],add(add(a,b),{-1,0,0,0}));
  for(int t=0;t<3;t++)include(transitions[i][j][1],add(add(a,turn(b,t)),unit(t)));
  for(int t=0;t<3;t++)for(int u=0;u<3;u++){
   State s={1,0,0,0};
   s=add(s,add(turn(a,t),turn(b,u)));
   s=add(s,add(unit(t),add(unit(u),unit((t+u)%3))));
   include(transitions[i][j][2],s);
  }
 }
 Row start;start.set(indices[code({1,0,0,0})]);insert(start);
 bool changed=true;
 while(changed){
  changed=false;auto snapshot=family;
  for(auto& a:snapshot)for(auto& b:snapshot)for(int operation=0;operation<3;operation++){
   Row out;
   for(auto i=a._Find_first();i<a.size();i=a._Find_next(i))
   for(auto j=b._Find_first();j<b.size();j=b._Find_next(j))for(int index:transitions[i][j][operation])out.set(index);
   nextOperation=operation;
   nextLeft=expressionOf.at(a.to_string());nextRight=expressionOf.at(b.to_string());
   changed|=insert(out);
  }
  cout<<family.size()<<endl;
 }
 ofstream out(argc == 2 ? argv[1] : "certificate_limit3.json");
 out<<'[';bool firstRow=true;
 for(auto row:family){
  if(!firstRow)out<<',';firstRow=false;out<<'[';bool first=true;
  for(int i=0;i<int(states.size());i++)if(row[i]){
   if(!first)out<<',';first=false;auto s=states[i];
   out<<'['<<s[0]<<','<<s[1]<<','<<s[2]<<','<<s[3]<<']';
  }
  out<<']';
 }out<<"]\n";
}


