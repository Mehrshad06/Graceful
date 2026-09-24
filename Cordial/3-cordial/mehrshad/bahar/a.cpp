#include <bits/stdc++.h>
using namespace std;

const int cor = 3;
int x[4], y[4], z[4], t[4];//   x[0]x  x[1]y  x[2]z   x[3]t
int M, N, K, T;
int a[4], b[4], c[4];
int A, B, C, D, E, F;

void abc()
{
   A = x[0]*y[0] + x[1]*y[1] + x[2]*y[2] + a[0] + b[1] + c[2] + z[0]*t[0] + z[1]*t[1] + z[2]*t[2];
   B = x[1]*y[0] + x[1]*y[2] + x[0]*y[1] + x[2]*y[1] + a[1] + b[0] + b[2] + c[1] + z[1]*t[0] + z[1]*t[2] + z[0]*t[1] + z[2]*t[1];
   C = x[0]*y[2] + x[2]*y[0] + z[0]*t[2] + z[2]*t[0] + a[2] + c[0];
}

void def()
{
   D = x[0] + y[0] + z[0] + t[0];
   E = x[1] + y[1] + z[1] + t[1];
   F = x[2] + y[2] + z[2] + t[2];
}

bool check()
{
   abc();
   def();
   for(int i = 0; i < 3; i++)
   {
      if(x[i] < 0) return 0;
      if(y[i] < 0) return 0;
      if(z[i] < 0) return 0;
      if(t[i] < 0) return 0;
      if(a[i] < 0) return 0;
      if(b[i] < 0) return 0;
      if(c[i] < 0) return 0;
   }
   if(abs(A - B) > 1) return 0;
   if(abs(A - C) > 1) return 0;
   if(abs(B - C) > 1) return 0;
   if(abs(E - D) > 1) return 0;
   if(abs(F - D) > 1) return 0;
   if(abs(F - E) > 1) return 0;
   if(x[0] + x[1] + x[2] != M) return 0;
   if(y[0] + y[1] + y[2] != N) return 0;
   if(z[0] + z[1] + z[2] != N) return 0;
   if(t[0] + t[1] + t[2] != K) return 0;
   if(a[0] + a[1] + a[2] != y[0]) return 0;
   if(b[0] + b[1] + b[2] != y[1]) return 0;
   if(c[0] + c[1] + c[2] != y[2]) return 0;
   if(a[0] + b[0] + c[0] != z[0]) return 0;
   if(a[1] + b[1] + c[1] != z[1]) return 0;
   if(a[2] + b[2] + c[2] != z[2]) return 0;
   return 1;
}

void print()
{
   cout << "------------(M, N, K, T)=(" << M << "," << N << "," << K << "," << T << ")------------\n";
   cout << "x:";
   for(int i = 0; i < 3; i++) cout << x[i] << " ";
   cout << "\ny:";
   for(int i = 0; i < 3; i++) cout << y[i] << " ";
   cout << "\nz:";
   for(int i = 0; i < 3; i++) cout << z[i] << " ";
   cout << "\nt:";
   for(int i = 0; i < 3; i++) cout << t[i] << " ";
   cout << "\na:";
   for(int i = 0; i < 3; i++) cout << a[i] << " ";
   cout << "\nb:";
   for(int i = 0; i < 3; i++) cout << b[i] << " ";
   cout << "\nc:";
   for(int i = 0; i < 3; i++) cout << c[i] << " ";
   abc();
   def();
   cout << "      A:" << A << " B:" << B << " C:" << C << " | D:" <<D << " E:" << E << " F:" << F << '\n';
   // cout << '\n';
}

void solve()
{
   int qq, qs,w;
   qq = M + K + 2 * N;
   qq /= 3;
   qs = M + K + 2 * N;
   qs = (qs + 2) / 3; 
   w = M * N + K * N + T * N; 
   // cout << "qq:" << qq << " qs:" << qs << " w:" << w << "\n";
   for(int x0 = 0; x0 <= M; x0++)
   {
      for(int x1 = 0; x1 <= M - x0; x1++)
      {
         x[0] = x0;
         x[1] = x1;
         x[2] = M - x0 - x1;
         for(int y0 = 0; y0 <= N; y0++)
         {
            for(int y1 = 0; y1 <= N - y0; y1++)
            {
               y[0] = y0;
               y[1] = y1;
               y[2] = N - y0 - y1;  
               for(int z0 = 0; z0 <= N; z0++)
               {
                  for(int z1 = 0; z1 <= N - z0; z1++)
                  {
                     z[0] = z0;
                     z[1] = z1;
                     z[2] = N - z0 - z1;
                     for(int mask = 0; mask < (1 << 3); mask++)
                     {
                        if(qs == qq) mask = (1 << 3) - 1;
                        for(int i = 0; i < 3; i++)
                        {
                           if((mask >> i)&1) t[i] = qq - x[i] - y[i] - z[i];
                           else t[i] = qs - x[i] - y[i] - z[i];
                        }
                        if(t[0] < 0 || t[1] <0 || t[2] < 0) continue;
                        for(int a0 = 0; a0 <= y[0]; a0++)
                        {
                           for(int a1 = 0; a1 <= y[0] - a0; a1++)
                           {
                              a[0] = a0;
                              a[1] = a1;
                              a[2] = y[0] - a0 - a1;
                              for(int b0 = 0; b0 <= y[1]; b0++)
                              {
                                 for(int b1 = 0; b1 <= y[1] - b0; b1++)
                                 {
                                    b[0] = b0;
                                    b[1] = b1;
                                    b[2] = y[1] - b0 - b1;
                                    for(int i = 0; i < 2; i++)
                                    {
                                       c[i] = z[i] - a[i] - b[i];
                                    }
                                    if(check()) print();
                                 }
                              }
                           }
                        }
                        // if(check()) 
                        // {
                        //    print();
                        // }
                        // print();
                     }
                  }
               }
            }
         }
      }
   }
}


int main()
{
   T = 1;
   N = M = K = 3;
   solve();
   // int test = 2;
   // for(M = 1; M <= test; M++)
   // {
   //    for(N = 1; N <= test; N++)
   //    {
   //       for(K = 0; K <= test; K++)
   //       solve();
   //    }
   // }
}



/*

------------(M, N, K, T)=(2,2,2,1)------------
x:1 0 1 
y:0 1 1 
z:1 1 0 
t:0 0 0 
a:0 0 0 
b:0 0 0 
c:0 0 0       A:1 B:2 C:1 | D:2 E:2 F:2
*/