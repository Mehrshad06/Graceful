/* Find a bipartition-preserving asymmetric core using nauty 2.9.3. */
#include "nauty.h"
#include <stdio.h>
#include <string.h>
int main(int argc,char**argv){
 if(argc!=3)return 2;
 FILE*f=fopen(argv[1],"r"),*out=fopen(argv[2],"w");if(!f||!out)return 2;
 graph g[MAXN*MAXM];int lab[MAXN],ptn[MAXN],orbits[MAXN];
 static DEFAULTOPTIONS_GRAPH(options);statsblk stats;
 options.defaultptn=FALSE;
 char s[10000];long index=0;
 while(fgets(s,sizeof(s),f)){
  index++;int N=s[0]-63;if(N<2||N%2||N>MAXN)return 2;int n=N/2,m=SETWORDSNEEDED(N);
  EMPTYGRAPH(g,m,N);int edgebit=0;
  for(int j=1;j<N;j++)for(int i=0;i<j;i++,edgebit++)if(((s[1+edgebit/6]-63)>>(5-edgebit%6))&1)ADDONEEDGE(g,i,j,m);
  for(int i=0;i<N;i++){lab[i]=i;ptn[i]=1;}ptn[n-1]=ptn[N-1]=0;
  densenauty(g,lab,ptn,orbits,&options,&stats,m,N,NULL);
  if(stats.grpsize1==1.0&&stats.grpsize2==0){fprintf(out,"class_1based=%ld\ngraph6=%s",index,s);fprintf(out,"bipartition_preserving_group_order=1\n");fclose(out);fclose(f);return 0;}
 }
 fclose(f);fclose(out);return 3;
}
