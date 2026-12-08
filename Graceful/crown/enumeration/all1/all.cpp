#include<bits/stdc++.h>
using namespace std;

#define pb push_back
#define pii pair<int,int>
#define F first
#define S second 


const int mxn =202, mxm = 505, INF = INT_MAX;
int t[mxn];
bool yal[500][500];
vector<int> adj[mxn];
set<int> nodes;
int n, m;
pii p[mxm];
int tedad;

//jadidddddddddddddddddddddddddddddddddddddddddddddddddddddd

void print();
bool add(int a, int x);
void dead(int a, int x);
bool check();
void select(int x);

int main()
{
    // if(tedad) return 0;
    // freopen("out3.txt", "w", stdout);
    cin >> n;
    m = n * n + n;
    cout << "n:" << n << " m:" << m << ":\n";/////////////////////////////////////////////////////////////////////////////////////////////////
    select(m);
    cout << "\ntedad:" << tedad << '\n';
}


void print()
{
    cout << "yals: ";
    for(int i = 1; i <= m; i++)
    {
        cout << i << ":{" << p[i].F << ',' << p[i].S << "} ";
    }
    cout << "\n----------------------------------------------------------------------------------------\n";
}

bool add(int a, int x)
{
    int u = a;
    int v = x + a;
    if(t[u] >= n || t[v] >= n) return 0;
    adj[u].pb(v);
    adj[v].pb(u);
    t[u]++;
    t[v]++;
    yal[u][v] = yal[v][u] = 1;
    nodes.insert(u);
    nodes.insert(v);
    p[x] = {a, a + x};
    return 1;
}

void dead(int a, int x)
{
    int u = a;
    int v = x + a;
    adj[u].pop_back();
    adj[v].pop_back();
    t[u]--;
    t[v]--;
    yal[u][v] = yal[v][u] = 0;
    if(!t[u]) nodes.erase(u);
    if(!t[v]) nodes.erase(v);
    p[x] = {-1, -1};
}

bool check()
{
    int total_nodes = nodes.size();

    for (int v : nodes) 
        if (t[v] != n) 
            return 0;
    if(nodes.size() != 2 * n + 2) return 0;
    
    bool is_U[5005] = {false};
    bool is_V[5005] = {false};
    bool is_in_nodes[5005] = {false};
    
    for (int v : nodes) {
        is_in_nodes[v] = true;
    }

    int A = *nodes.begin();
    
    for (int neighbor : adj[A]) {
        is_U[neighbor] = true;
    }
    
    // ۳. پیدا کردن راس B
    int B = -1;
    for (int v : nodes) {
        if (v == A || is_U[v]) {
            continue; // راس A و اعضای U نمی‌توانند B باشند
        }
        
        // راس B نباید به هیچ عضوی از U متصل باشد
        bool connects_to_U = false;
        for (int neighbor : adj[v]) {
            if (is_U[neighbor]) {
                connects_to_U = true;
                break;
            }
        }
        
        if (!connects_to_U) {
            B = v;
            break; // راس B پیدا شد
        }
    }
    
    // اگر راس B پیدا نشد یعنی گراف شرایط را ندارد
    if (B == -1) {
        return false;
    }
    
    for (int neighbor : adj[B]) {
        if (neighbor == A || is_U[neighbor]) {
            return false;
        }
        is_V[neighbor] = true;
    }
    
    // ۵. بررسی نهایی ساختار دو بخشی و اتصالات بین U و V
    // برای هر راس u در U، همسایگانش باید شامل A و n-1 عضو از V باشند (بدون داشتن یال به U یا B)
    for (int v : nodes) {
        if (is_U[v]) {
            bool has_A = false;
            for (int neighbor : adj[v]) {
                if (neighbor == A) {
                    has_A = true;
                } else if (is_U[neighbor]) {
                    return false; // خطای یال داخلی درون بخش U
                } else if (neighbor == B) {
                    return false; // راس بخش U نباید به B وصل باشد
                } else if (!is_V[neighbor]) {
                    return false; // همسایه باید حتما عضو V باشد
                }
            }
            if (!has_A) {
                return false; // هر عضو U باید حتما به A وصل باشد
            }
        }
        
        // به طور مشابه برای بخش V
        if (is_V[v]) {
            bool has_B = false;
            for (int neighbor : adj[v]) {
                if (neighbor == B) {
                    has_B = true;
                } else if (is_V[neighbor]) {
                    return false; // خطای یال داخلی درون بخش V
                } else if (neighbor == A) {
                    return false; // راس بخش V نباید به A وصل باشد
                } else if (!is_U[neighbor]) {
                    return false; // همسایه باید حتما عضو U باشد
                }
            }
            if (!has_B) {
                return false; // هر عضو V باید حتما به B وصل باشد
            }
        }
    }
    int u[mxn], v[mxn];
    int ind = 0;
    for(auto x : adj[A]) u[ind++] = x;
    for(auto x : adj[B]) 
    {
        for(int i = 0; i < n; i++)
        {
            if(!yal[x][u[i]])
            {
                v[i] = x;
                break;
            }
        }
    }
    //print
    // cout << "--------------------------\n";
    cout << A << "\n";
    for(int i = 0; i < n; i++) cout << u[i] << " ";
    cout << '\n';
    for(int i = 0; i < n; i++) cout << v[i] << " ";
    cout << '\n';
    cout << B << '\n';
    print();
    tedad++;
}


void select(int x) // a,a+x   a+1,a+x+1   ...
{
    // if(tedad) exit(0);
    if(x == 0)
    {
        // print();/////////////////////////////////////////////////////////////////////////////////////////////////
        check();
        return;
    }
    int a = 0;
    while(a + x <= m)
    {
        if(add(a, x))
        {
            if(nodes.size() <= 2 * n + 2) select(x - 1);
            dead(a, x);
        }
        a++;
    }
}
