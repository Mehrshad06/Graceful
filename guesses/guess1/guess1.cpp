#include<bits/stdc++.h>
using namespace std;

#define pb push_back
#define pii pair<int,int> 
#define F first
#define S second
#define int long long

const int mxn = 1e5 + 3, INF = 1e15, MOD = 1e9 + 7;
int n;
set<int> as, nums, tmm;
vector<pii> v;
int tedad;

void print(int node)
{
    cout << "--------------------------------------------------\n";
    // cout << " | tmm:";
    // for(auto q : tmm) cout << q << " ";
    // cout << " | v:";
    // for(auto q : v) cout << "{"  << q.F << ',' << q.S << "}";
    vector<pii> tmmp = v;
    sort(tmmp.begin(), tmmp.end());
    // cout << "nodes:";
    for(auto q : tmmp) cout << q.S << " ";
    // cout << " | nums:";
    // for(auto q : nums) cout << q << " ";
    cout << '\n';
    // cout << "node: ";
    cout << node << '\n';
    tedad++;
}

bool check(int node)
{
    if(as.find(node) != as.end()) return 0;
    set<int> tmmp;
    for(auto q : as)
    {
        tmmp.insert(abs(q - node));
    }
    if(tmm != tmmp) 
        return 0;
    print(node);
    return 1;
}

void paye()
{
    // cout << " | tmm:";
    // for(auto qq : tmm) cout << qq << " ";
    int node = 0;
    int q = *tmm.begin();
    for(auto qq : as)
    {
        if(check(qq - q)) return;
        if(check(qq + q)) return;
    }
}

//1 ... n^2
// up_nodes n^2+1 .. n^2+n
void f(int ind, int li) //int = max index that 1 to ind are unused
{
    // set<int> qqq;
    // qqq.insert(4);
    // qqq.insert(6);
    // qqq.insert(11);
    // qqq.insert(14);
    // if(as == qqq) 
    //     print(-1);
    // cout << "f(" << ind << ',' << li << ")";///////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // print(-1);//////////////////////////////////////////////////////////////////////////////////////////////////////////////
    if(ind <= 0 && nums.size()!= n) return;
    if(nums.size() == n)
    {
        // cout << "\npaye! ";
        // print(-1);
        int tmmp = ind;
        while(ind)
        {
            tmm.insert(ind);
            ind--;
        }
        ind = tmmp;
        // cout << "(hellnah) ";
        paye();
        while(ind)
        {
            tmm.erase(ind);
            ind--;
        }
        return;
    }
    int start, end, a;
    //num[range] = n ---> [ind - n + 2, ind + 1]
    start = ind - n + 3;
    if(li == 2 && nums.find(n-1) == nums.end() && start > 0)
    {
        // cout <<"(first)";//////////////////////////////////////////////////////////////////////////////////////////////////////////////
        end = ind + 2;
        a = n*n + 1- start;
        as.insert(a);
        nums.insert(n - 1);
        v.pb({n - 1, a});
        bool ch = 0;
        if(tmm.find(end) != tmm.end())
        {
            ch = 1;
            tmm.erase(end);
        }
        f(start - 1, n - 1);
        if(ch)
        {
            ch = 0;
            tmm.insert(end);
        }
        as.erase(a);
        nums.erase(n - 1);
        v.pop_back();
    }
    start = ind - n + 2;
    // if(start <= 0) break;
    if(nums.find(n) == nums.end() && start > 0)
    {
        // cout << "(second)";//////////////////////////////////////////////////////////////////////////////////////////////////////////////
        nums.insert(n);
        end = ind + 1;
        a = n*n + 1 - start;
        if(as.find(a) != as.end()) 
        {
            nums.erase(n);
        }
        else
        {
            as.insert(a);
            v.pb({n, a});
            if(li == 1)
            {
                tmm.erase(ind);
            }
            f(start - 1, n);
            if(li == 1)
            {
                tmm.insert(ind);
            }
            nums.erase(n);
            as.erase(a);
            v.pop_back();
        }
    }
    int j = 0;
    while(j <= 4 && start > 1)
    {
        // cout << "\n{j:" << j << "}";//////////////////////////////////////////////////////////////////////////////////////////////////////////////
        end = ind - j;
        for(int i = 0; i < j; i++) tmm.insert(ind - i);
        start = end - n + 1;
        if(start <= 0) break;
        a = n*n + 1 - start;
        as.insert(a);
        // cout << "[" << start << ',' << end << "]:";//////////////////////////////////////////////////////////////////////////////////////////////////////////////
        for(int i = 2; i <= n; i++)
        {
            // cout << " " << start << "i:" << i << " ";//////////////////////////////////////////////////////////////////////////////////////////////////////////////
            if(nums.find(i) == nums.end())
            {
                // cout << "{" << i << ',' << a << ',' << start + i - 1 << ',' << start -1 << "}"; //////////////////////////////////////////////////////////////////////////////////////////////////////////////
                nums.insert(i);
                v.pb({i, a});
                tmm.insert(start + i - 1);
                bool ch = 0;
                if(tmm.find(end) != tmm.end() && i != n)
                {
                    ch = 1;
                    tmm.erase(end);
                }
                f(start - 1, i);
                if(ch)
                {
                    ch = 0;
                    tmm.insert(end);
                }
                nums.erase(i);
                v.pop_back();
                tmm.erase(start + i - 1);
            }
        }
        int i = 1;
        // cout << " " << start << "i:" << i << " ";//////////////////////////////////////////////////////////////////////////////////////////////////////////////
        // cout << "{" << i << ',' << a << ',' << start + i - 1 << ',' << start -1 << "}"; //////////////////////////////////////////////////////////////////////////////////////////////////////////////
        if(nums.find(i) == nums.end())
        {
            nums.insert(i);
            v.pb({i, a});
            tmm.insert(start + i - 1);
            
            bool ch = 0;
            if(tmm.find(end) != tmm.end())
            {
                ch = 1;
                tmm.erase(end);
            }
            f(start, i);
            if(ch)
            {
                ch = 0;
                tmm.insert(end);
            }
            nums.erase(i);
            v.pop_back();
            tmm.erase(start + i - 1);
        }
        as.erase(a);
        for(int i = 0; i < j; i++) tmm.erase(ind - i);
        j++;
    }
}


int32_t main()
{
    // freopen("out.txt", "w", stdout);
    cin >> n;
    cout << "fixed nodes are:\n" << 0 << '\n';
    for(int i = n * n + n; i > n * n; i--) cout << i << " ";
    cout << "\nother nodes could be:\n------------------------------------------";
    f(n * n, INF);
    cout << "overall we found "<< tedad << " way";
    if(tedad > 1) cout << "s";
    cout << " for labeling.\n";
}
