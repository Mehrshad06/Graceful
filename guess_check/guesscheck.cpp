#include<bits/stdc++.h>
using namespace std;

#define pb push_back
#define pii pair<int,int>
#define F first
#define S second 
#define int long long
#define piii pair<int, pii>

const int mxn = 1e3 + 1, mxm = mxn*(mxn+1), mxv = 2 * mxn + 2, INF = 1e17;
int n, m;
int A, B;
int u[mxn], v[mxn], ver[mxv];
set<int> dis, nodes;
bool mark[mxm];
int tedad;
bool started = false;

void setup()
{
    fill(u, u + n, -1);
    fill(v, v + n, -1);
    A = B = -1;
    fill(ver, ver + 2 * n + 2, -1);
    m = n * (n + 1);
    fill(mark, mark + m + 1, 0);
}

bool add_dis(int x, int y)
{
    if(dis.find(abs(x - y)) == dis.end())
    {
        dis.insert(abs(x - y));
        return 1;
    }
    return 0;
}

void set_dist()
{
    if(A != -1)
    {
        for(int i = 0; i < n; i++)
        {
            if(u[i] != -1)
            {
                if(!add_dis(A, u[i]))
               {
                    cout << "!!   " << A << ", " << u[i] << "   !! ";
                    cout << "gerefti maro?";
                    exit(0);
                }
            }
        }
    }
    if(B != -1)
    {
        for(int i = 0; i < n; i++)
        {
            if(v[i] != -1)
            {
                if(!add_dis(B, v[i]))
                {
                    cout << "!!   " << B << ", " << v[i] << "   !! ";   
                    cout << "gerefti maro?";
                    exit(0);
                }
            }
        }
    }
    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < n; j++)
        {
            if(i == j || v[j] == -1 || u[i] == -1) continue;
            if(!add_dis(v[j], u[i]))
            {
                cout << "!!   " << v[j] << ", " << u[i] << "   !! ";  
                cout << "gerefti maro?";
                exit(0);
            }
        }
    }
}

void print()
{
    if(started) tedad++;
    cout << "---------------------";
    if(started) cout << "answer " << tedad;
    cout <<  "---------------------";
    cout << '\n' << A << '\n';
    for(int i = 0; i < n; i++) cout << u[i] << " ";
    cout << '\n';
    for(int i = 0; i < n; i++) cout << v[i] << " ";
    cout << '\n' << B << '\n';
}

bool check(int ind, int x)
{
    if(mark[x]) return 0;
    set<int> s;
    
    if(ind == 0)
    {
        for(int i = 0; i < n; i++)
        {
            if(u[i] != -1) 
            {
                if(dis.find(abs(x - u[i])) != dis.end()) return 0;
                if(s.find(abs(x - u[i])) != s.end()) return 0;
                s.insert(abs(x - u[i]));
            }
        }
    }
    if(0 < ind && ind <= n)
    {
        if(s.find(abs(x - A)) != s.end()) return 0;
        if(dis.find(abs(x - A)) != dis.end()) return 0;
        s.insert(abs(x - A));
        for(int i = 0; i < n; i++)
        {
            if(v[i] != -1 && i != ind - 1) 
            {
                if(dis.find(abs(x -v[i])) != dis.end()) return 0;
                if(s.find(abs(x -v[i])) != s.end()) return 0;
                s.insert(abs(x - v[i]));
            }
        }
    }
    if(ind > n && ind <= 2 * n)
    {
        if(s.find(abs(x - B)) != s.end()) return 0;
        if(dis.find(abs(x - B)) != dis.end()) return 0;
        s.insert(abs(x - B));
        for(int i = 0; i < n; i++)
        {
            if(u[i] != -1 && i != ind - n - 1) 
            {
                if(dis.find(abs(x -u[i])) != dis.end()) return 0;
                if(s.find(abs(x - u[i])) != s.end()) return 0;
                s.insert(abs(x - u[i]));
            }
        }   
    }
    if(ind == 2 * n + 1)
    {
        for(int i = 0; i < n; i++)
        {
            if(v[i] != -1)
            {
                if(dis.find(abs(x - v[i])) != dis.end()) return 0;
                if(s.find(abs(x - v[i])) != s.end()) return 0;
                s.insert(abs(x - v[i]));
            } 
        }
    }
    return 1;
}

void set_node(int ind, int x)
{
    mark[x] = 1;
    ver[ind] = x;
    if(ind == 0)
    {
        for(int i = 0; i < n; i++)
        {
            if(u[i] != -1) dis.insert(abs(x - u[i]));
        }
        A = x;
    }
    if(0 < ind && ind <= n)
    {
        u[ind - 1] = x;
        dis.insert(abs(x - A));
        for(int i = 0; i < n; i++)
        {
            if(v[i] != -1 && i != ind - 1) dis.insert(abs(x - v[i]));
        }
    }
    if(ind > n && ind <= 2 * n)
    {
        v[ind - n - 1] = x;
        dis.insert(abs(x - B));
        for(int i = 0; i < n; i++)
        {
            if(u[i] != -1 && i != ind - n - 1) dis.insert(abs(x - u[i]));
        }   
    }
    if(ind == 2 * n + 1)
    {
        for(int i = 0; i < n; i++)
        {
            if(v[i] != -1) dis.insert(abs(x - v[i]));
        }
        B = x;
    }
}


void unset_node(int ind, int x)
{
    mark[x] = 0;
    ver[ind] = -1;
    if(ind == 0)
    {
        for(int i = 0; i < n; i++)
        {
            if(u[i] != -1) dis.erase(abs(x - u[i]));
        }
        A = -1;
    }
    if(0 < ind && ind <= n)
    {
        u[ind - 1] = -1;
        dis.erase(abs(x - A));
        for(int i = 0; i < n; i++)
        {
            if(v[i] != -1 && i != ind - 1) dis.erase(abs(x - v[i]));
        }
    }
    if(ind > n && ind <= 2 * n)
    {
        v[ind - n - 1] = -1;
        dis.erase(abs(x - B));
        for(int i = 0; i < n; i++)
        {
            if(u[i] != -1 && i != ind - n - 1) dis.erase(abs(x - u[i]));
        }   
    }
    if(ind == 2 * n + 1)
    {
        for(int i = 0; i < n; i++)
        {
            if(v[i] != -1) dis.erase(abs(x - v[i]));
        }
        B = -1;
    }
}


void solve(int ind)
{
    if(ind == 2 * n + 2)
    {
        print();
        return;
    }
    if(ver[ind] != -1)
    {
        solve(ind + 1);
        return;
    }
    for(int i = 0; i <= m; i++)
    {
        // cout << ind << "?" << i << "|";
        if(check(ind, i))
        {
            set_node(ind, i);
            // cout << "{" << ind << ',' << i << "}:(";
            // for(auto x : dis) cout << x << ",";
            // cout << ")->\n";
            solve(ind + 1);
            // cout << "nah\n";
            unset_node(ind, i);
        }
    }
}

void checkmode()
{
    for(int i = 0; i < 2 * n + 2; i++)
    {
        cin >> ver[i];
        mark[ver[i]] = 1;
    }
    A = ver[0];
    B = ver[2 * n + 1];
    for(int i = 0; i < n; i++)
    {
        u[i] = ver[i + 1];
        v[i] = ver[i + n + 1];
    }
}

int32_t main()
{
    cout << "enter n:";
    cin >> n;
    setup();
    cout << "enter (-1) to start the search or (-2) to enter checkmode\n";
    while(1)
    {
        cout << "enter node (A, ui, vi, B) and number:";
        string node;
        int x;
        cin >> node;
        if(node == "-1")
        {
            print();
            break;
        }
        if(node == "-2")
        {
            checkmode();
            break;
        }
        int ind = 0;
        if(node[0] == 'u' || node[0] == 'v' || node[0] == 'U' || node[0] == 'V')
        {
            cin >> ind;
        } 
        cin >> x;
        if(mark[x])
        {
            cout << "we already used " << x << "!\n";
            continue;
        }
        if(node == "A" || node == "a") ver[0] = A = x;
        if(node == "B" || node == "b") ver[2 * n + 1] = B = x;
        if(node[0] == 'u' || node[0] == 'U') ver[ind + 1] = u[ind] = x;
        if(node[0] == 'v' || node[0] == 'V') ver[1 + n + ind] = v[ind] = x;
        mark[x] = 1;
        print();
    }
    started = true;
    set_dist();
    // print();
    solve(0);
    cout << "found " << tedad << '\n';
}

/*
3
A 0 B 9 u 0 12 u 1 11 u 2 10
*/

/*
A
u[0] u[1] u[2] u[3] ....... u[n - 1]
v[0] v[1] v[2] v[3] ....... v[n - 1]
B
*/

/*
0
1    2   3  ...... n
n+1 n+2 n+3 ...... 2n
2n + 1
*/

/*
3
A 0 u 0 12 u 1 11 u 2 10 v 0 2 v 1 8
*/


/*
8
A 0
u 0 72
u 1 71
u 2 70
u 3 69
u 4 68
u 5 67
u 6 66
u 7 65

v 0 21
v 1 14
v 2 63
v 3 54
v 4 45
v 5 37
v 6 8
v 7 29

B 44

*/