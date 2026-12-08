#include <bits/stdc++.h>
using namespace std;

// #define A ver[0]
// #define B ver[2 * n + 1]
#define pb push_back
#define pii pair<int,int>
#define F first
#define S second

const int mxn = 1e3 + 2, mxm = mxn * mxn + mxn, mxv = 2 * mxn + 2, INF = INT_MAX;
int n, m;
set<int> nused, dis; // not used lables, edges that we made;
int ver[mxv]; // 0     1...n    n+1...2n     2n+1
bool used[mxm]; // used[i] = true; if we used label i
vector<int> adj[mxv];// adj[i] = hamsayeha on the left side of i
int A, B, u[mxn], v[mxn];//  ver[A] ver[B] ver[u[i]] ver[v[i]]
int tedad = 0;// number of answers
vector<int> mx; // maximum v

void setup()
{
    // mx.pb(0);
    m = n * n + n;
    A = 0;
    B = 2 * n + 1;
    fill(ver, ver + mxv, -1);
    for(int i = 1; i < m; i++)
    {
        nused.insert(i);
    }
    ver[0] = 0;
    ver[1] = m;
    used[0] = used[m] = true;
    dis.insert(m);
    for(int i = 0; i < n; i++) 
    {
        adj[A].pb(u[i] = 1 + i);
        v[i] = 1 + n + i;
        adj[u[i]].pb(A);
        adj[v[i]].pb(B);
    }
    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < i; j++)
        {
            adj[u[i]].pb(v[j]);
            adj[v[i]].pb(u[j]);
        }
    }
}

int next(int ind)
{
    if(ind == 2 * n + 1) return n + 1;
    if(ind == 2 * n) return 1;
    if(ind > n) return ind - n + 1;
    return ind + n;
}
/*
0
1...n
n+1...2n
2n+1
*/

void print()
{
    tedad++;
    cout << "-------------------answer " << tedad << "--------------------\n";
    cout << ver[A] << '\n';
    for(int i = 0; i < n; i++)
    {
        cout << ver[u[i]] << " ";
    }
    cout << '\n';
    for(int i = 0; i < n; i++)
    {
        cout << ver[v[i]] << " ";
    }
    cout << '\n' << ver[B] << '\n';
}

void set_node(int ind, int x)
{
    if(v[1] <= ind && ind <= v[n - 1]) mx.pb(x);
    ver[ind] = x;
    used[x] = true;
    nused.erase(x);
    for(auto y : adj[ind])
    {
        dis.insert(abs(ver[y]-x));
    }
}

void unset_node(int ind, int x)
{
    if(v[1] <= ind && ind <= v[n - 1]) mx.pop_back();
    ver[ind] = -1;
    used[x] = false;
    nused.insert(x);
    for(auto y : adj[ind])
    {
        dis.erase(abs(ver[y]-x));
    }
}

bool check(int ind, int x)
{
    if(used[x]) return false;
    if(v[2] <= ind && ind <= v[n - 1] && x <= mx[mx.size() - 1]) return false;
    set<int> tmp;
    for(auto y : adj[ind])
    {
        if(dis.find(abs(ver[y]-x)) != dis.end()) return false;
        if(tmp.find(abs(ver[y]-x)) != tmp.end()) return false;
        tmp.insert(abs(ver[y] - x));
    }
    return true;
}


void solve(int ind)
{
    // cout << ind << " ";
    // cout << "\n" << ind << ":";//////////////////////////////////////////////////////////////////////////////////////////////////
    if(ind == 1)
    {
        print();
        return;
    }
    if(ind == 2 * n + 1)
    {
        for(int x = m - 1; x; x--)
        {
            if(check(ind, x))
            {
                // cout << "# ";
                set_node(ind, x);
                // cout << "(" << x << ")";
                solve(next(ind));
                unset_node(ind, x);
            }   
        }
        return;
    }
    set<int> tmp = nused;
    // cout << " nused:{";///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // for(auto x : tmp) cout << x << ",";///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // cout << "} dis:{";///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // for(auto x : dis) cout << x << ",";
    // cout << "}";///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    for(auto x : tmp)
    {
        // cout << "(" << ind << ":" << x << ")";////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        if(check(ind, x))
        {
            // cout << "# ";
            set_node(ind, x);
            // cout << "(" << x << ")";
            solve(next(ind));
            unset_node(ind, x);
        }
    }
    // cout << "}";
}

void debug()
{
    cout << "\n-------------------------------debug-------------------------------\n"; 
    cout << ver[A] << '\n';
    for(int i = 0; i < n; i++)
    {
        cout << ver[u[i]] << " ";
    }
    cout << '\n';
    for(int i = 0; i < n; i++)
    {
        cout << ver[v[i]] << " ";
    }
    cout << '\n' << ver[B] << '\n';
    cout << "nused:";
    for(auto x : nused) cout << " " << x;
    cout << "\ndis:";
    for(auto x : dis) cout << " " << x;
    for(int i = 0; i < 2 * n + 2; i++)
    {
        cout << '\n';
        cout << i << ":";
        for(auto x : adj[i]) cout << " " << x;
    }
    cout << "\n---------------------------------------------------------------\n"; 
}

int main()
{
    // freopen("3.txt", "w", stdout);
    cout << "enter n:";
    cin >> n;
    setup();
    // debug();
    solve(2 * n + 1);
    cout << "found " << tedad << " answer";
    if(tedad > 1) cout << 's';
    cout << '\n';
}