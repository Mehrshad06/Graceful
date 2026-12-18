/* Side-preserving canonical keys, for cross-checking the old graph lists. */
#include "nauty.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(int argc,char**argv){
 if(argc!=5){fprintf(stderr,"canonicalize side input output mode(M/G)\n");return 2;}int n=atoi(argv[1]),N=2*n;
 if(n<1||N>32)return 2;FILE*in=fopen(argv[2],"r"),*out=fopen(argv[3],"w");if(!in||!out)return 2;char line[16384];long long rows=0;
 while(fgets(line,sizeof(line),in)){graph g[32],can[32];int lab[32],ptn[32],orbits[32];statsblk stats;DEFAULTOPTIONS_GRAPH(options);
  EMPTYGRAPH(g,1,N);for(int i=0;i<N;i++){lab[i]=i;ptn[i]=(i!=n-1&&i!=N-1);}
  if(argv[4][0]=='G'){if((unsigned char)line[0]-63!=N)return 2;int bitIndex=0;for(int j=1;j<N;j++)for(int i=0;i<j;i++,bitIndex++)if((((unsigned char)line[1+bitIndex/6]-63)>>(5-bitIndex%6))&1)ADDONEEDGE(g,i,j,1);}
  else{char*p=line;for(int i=0;i<n;i++){while(*p==' '||*p=='\t')p++;for(int j=0;j<n;j++){if(*p!='0'&&*p!='1')return 2;if(*p++=='1')ADDONEEDGE(g,i,n+j,1);}}}
  options.getcanon=TRUE;options.defaultptn=FALSE;densenauty(g,lab,ptn,orbits,&options,&stats,1,N,can);
  for(int i=0;i<N;i++)fprintf(out,"%08x",(unsigned int)can[i]);fprintf(out,"\n");rows++;
 }fprintf(stderr,"canonicalized=%lld\n",rows);fclose(in);fclose(out);return 0;
}
