// Assembles report/ala_t1_fa.src.html -> report/ala_t1_fa.html
//  * <!--INC:path-->  is replaced by the content of report/<path>
//  * <!--INC:frag/cls_all.html-->  = concatenation of report/frag/cls_n1..cls_nNMAX.html
//  * the @font-face url(...) of XB Yas is replaced by an embedded base64 data URI
#include <bits/stdc++.h>
using namespace std;
static string readAll(const string& p){ ifstream f(p,ios::binary); if(!f) return ""; stringstream s; s<<f.rdbuf(); return s.str(); }
static string b64(const string& in){ static const char* T="ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    string o; int val=0,bits=-6; for(unsigned char c:in){ val=(val<<8)+c; bits+=8; while(bits>=0){ o.push_back(T[(val>>bits)&63]); bits-=6; } }
    if(bits>-6) o.push_back(T[((val<<8)>>(bits+8))&63]); while(o.size()%4) o.push_back('='); return o; }
int main(int argc,char**argv){
    int NMAX=argc>1?atoi(argv[1]):24; string fontPath=argc>2?argv[2]:"";
    string src=readAll("report/ala_t1_fa.src.html"); if(src.empty()){ fprintf(stderr,"no source\n"); return 1; }
    string out; size_t pos=0;
    while(true){ size_t a=src.find("<!--INC:",pos); if(a==string::npos){ out+=src.substr(pos); break; }
        out+=src.substr(pos,a-pos); size_t b=src.find("-->",a); string path=src.substr(a+8,b-(a+8));
        if(path=="frag/cls_all.html"){ for(int n=1;n<=NMAX;n++) out+=readAll("report/frag/cls_n"+to_string(n)+".html"); }
        else { string c=readAll("report/"+path); if(c.empty()) fprintf(stderr,"missing include %s\n",path.c_str()); out+=c; }
        pos=b+3; }
    if(!fontPath.empty()){ string ttf=readAll(fontPath);
        if(ttf.empty()) fprintf(stderr,"font not found: %s\n",fontPath.c_str());
        else { size_t u=out.find("url(\"file:///"); size_t e=out.find("\")",u);
            if(u!=string::npos&&e!=string::npos) out.replace(u,e+2-u,"url(data:font/ttf;base64,"+b64(ttf)+") format(\"truetype\")"); } }
    ofstream f("report/ala_t1_fa.html",ios::binary); f<<out; printf("assembled %zu bytes\n",out.size());
}
