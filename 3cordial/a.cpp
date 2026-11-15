#include <bits/stdc++.h>
using namespace std;

int x[5], y[5], z[5], w[5];
int a[5][5];
int N, M , K, T;
int sn[5];
int se[5];

void supdate()
{
    se[0] = se[1] = se[2] = 0;
    for(int i = 0; i < 3; i++)
    {
        sn[i] = x[i] + y[i] + z[i] + w[i];
    }
    for(int i = 0; i < 3; i++)
    {
        for(int j  = 0; j < 3; j++)
        {
            se[abs(i - j)] += x[i] * y[j];
            se[abs(i - j)] += z[i] * w[j];
            se[abs(i - j)] += a[i][j];
        }
    }
}

void print(bool found = 1)
{
    cout << "--------------------------------------(M=" << M << " N=" << N << " K=" << K << " T=" << T << ")--------------------------------------\n";
    if(!found) 
    {
        cout << "not found!!!\n";
        return;
    }
    cout << "x:{";
    for(int i = 0; i < 3; i++) cout << x[i] << ",";
    cout << "}\ny:{";
    for(int i = 0; i < 3; i++) cout << y[i] << ",";
    cout << "}\nz:{";
    for(int i = 0; i < 3; i++) cout << z[i] << ",";
    cout << "}\nw:{";
    for(int i = 0; i < 3; i++) cout << w[i] << ",";
    cout << "}\na:\n";
    for(int i = 0; i < 3; i++)
    {
        for(int j = 0; j < 3; j++)
        {
            cout << a[i][j] << " ";

        }
        cout << '\n';
    }
}

bool check()
{
    supdate();
    for(int i = 0; i < 3; i++)
    {
        for(int j = 0; j < 3; j++)
        {
            if(abs(sn[i] - sn[j]) > 1) return 0;
            if(abs(se[i] - se[j]) > 1) return 0;
        }
    }
    if(x[0] + x[1] + x[2] != M) return 0;
    if(y[0] + y[1] + y[2] != N) return 0;
    if(z[0] + z[1] + z[2] != N) return 0;
    if(w[0] + w[1] + w[2] != K) return 0;
    if(a[0][0] + a[0][1] + a[0][2] != y[0]) return 0;
    if(a[1][0] + a[1][1] + a[1][2] != y[1]) return 0;
    if(a[2][0] + a[2][1] + a[2][2] != y[2]) return 0;
    if(a[0][0] + a[1][0] + a[2][0] != z[0]) return 0;
    if(a[0][1] + a[1][1] + a[2][1] != z[1]) return 0;
    if(a[0][2] + a[1][2] + a[2][2] != z[2]) return 0;
    for(int i = 0; i < 3; i++)
    {
        for(int j = 0; j < 3; j++)
        {
            if(a[i][j] < 0) return 0;
        }
        if(x[i] < 0) return 0;
        if(y[i] < 0) return 0;
        if(z[i] < 0) return 0;
        if(w[i] < 0) return 0;
    }
    print();
    return 1;
}


void solve()
{
    // cin >> M >> N >> K;
    // T = 1;
    bool found = 0;
    for(x[0] = 0; x[0] <= M && !found; x[0]++)
        for(x[1] = 0; x[1] + x[0] <= M && !found; x[1]++)
        {
            x[2] = M - x[0] - x[1];
            for(y[0] = 0; y[0] <= N && !found; y[0]++)
                for(y[1] = 0; y[1] + y[0] <= N && !found; y[1]++)
                {
                    y[2] = N - y[0] - y[1];       
                    for(z[0] = 0; z[0] <= N && !found; z[0]++)
                        for(z[1] = 0; z[1] + z[0] <= N && !found; z[1]++)
                        {
                            z[2] = N - z[0] - z[1];
                            for(w[0] = 0; w[0] <= K && !found; w[0]++)
                                for(w[1] = 0; w[1] + w[0] <= K && !found; w[1]++)
                                {
                                    w[2] = K - w[0] - w[1];
                                    for(a[0][0] = 0; a[0][0] <= y[0] && a[0][0] <= z[0] && !found; a[0][0]++)
                                        for(a[0][1] = 0; a[0][0] + a[0][1] <= y[0] && a[0][1] <= z[1] && !found; a[0][1]++)
                                        {
                                            a[0][2] = y[0] - a[0][0] - a[0][1];
                                            if(a[0][2] > z[2]) continue;
                                            for(a[1][0] = 0; a[1][0] <= y[1] && a[0][0] + a[1][0] <= z[0] && !found; a[1][0]++)
                                                for(a[1][1] = 0; a[1][0] + a[1][1] <= y[1] && a[0][1] + a[1][1] <= z[1] && !found; a[1][1]++)
                                                {
                                                    a[1][2] = y[1] - a[1][0] - a[1][1];
                                                    a[2][0] = z[0] - a[0][0] - a[1][0];
                                                    a[2][1] = z[1] - a[0][1] - a[1][1];
                                                    a[2][2] = z[2] - a[0][2] - a[1][2];
                                                    // if(x[0] == 0 && x[1] == 0 && x[2] == 3 && y[0] == 2 && y[1] == 0 && y[2] == 1 && z[0] == 2 && z[1] == 1 && z[2] == 0 && w[0] == 0 && w[1] == 3)
                                                    // {
                                                    //     supdate();
                                                    //     print();
                                                    //     cout << sn[0] << " " << sn[1] << " " << sn[2] << '\n';
                                                    //     cout << se[0] << " " << se[1] << " " << se[2] << '\n';
                                                    // }
                                                    if(check()) return;
                                                }
                                        
                                        
                                        }
                                        
                                }
                            
                        }
                    
                }
            
        }
    print(0);
}



int main()
{
    T = 1;
    freopen("AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA.txt", "w", stdout);
    int test = 9;
    for(M = 1; M < test; M++)
    {
        for(N = 1; N < test; N++)
        {
            for(K = 1; K < test; K++)
            {
                solve();
            }
        }
    }
}