// gassemble src out [font.ttf] : replaces <!--INC:path--> (relative to report/) and embeds the font.  Run from mehrshad/.
#include <bits/stdc++.h>
using namespace std;
static string readAll(const string& p){ ifstream f(p,ios::binary); if(!f) return ""; stringstream s; s<<f.rdbuf(); return s.str(); }
static string b64(const string& in){ static const char* T="ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    string o; int val=0,bits=-6; for(unsigned char c:in){ val=(val<<8)+c; bits+=8; while(bits>=0){ o.push_back(T[(val>>bits)&63]); bits-=6; } }
    if(bits>-6) o.push_back(T[((val<<8)>>(bits+8))&63]); while(o.size()%4) o.push_back('='); return o; }
int main(int argc,char**argv){
    string src=readAll(argv[1]); if(src.empty()){ fprintf(stderr,"no source\n"); return 1; }
    string out; size_t pos=0;
    while(true){ size_t a=src.find("<!--INC:",pos); if(a==string::npos){ out+=src.substr(pos); break; }
        out+=src.substr(pos,a-pos); size_t b=src.find("-->",a); string path=src.substr(a+8,b-(a+8));
        string c=readAll("report/"+path); if(c.empty()) fprintf(stderr,"missing include %s\n",path.c_str()); out+=c; pos=b+3; }
    if(argc>3){ string ttf=readAll(argv[3]); if(ttf.empty()) fprintf(stderr,"font not found\n");
        else { size_t u=out.find("url(\"file:///"); size_t e=out.find("\")",u); if(u!=string::npos&&e!=string::npos) out.replace(u,e+2-u,"url(data:font/ttf;base64,"+b64(ttf)+") format(\"truetype\")"); } }
    ofstream f(argv[2],ios::binary); f<<out; printf("assembled %zu bytes\n",out.size());
}
