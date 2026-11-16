#pragma once
#include <gmpxx.h>
#include <string>
#include <type_traits>
// Arbitrary precision integers; no rounding or overflow in Fourier-Motzkin proof.
class I {
 mpz_class v;
 static I make(const mpz_class&x){I z;z.v=x;return z;}
public:
 I()=default;
 template<class T,std::enable_if_t<std::is_integral_v<T>,int> =0>I(T x):v(std::to_string(x)){}
 explicit operator bool()const{return v!=0;}
 friend I operator+(const I&a,const I&b){return make(a.v+b.v);}friend I operator-(const I&a,const I&b){return make(a.v-b.v);}friend I operator-(const I&a){return make(-a.v);}friend I operator*(const I&a,const I&b){return make(a.v*b.v);}friend I operator/(const I&a,const I&b){return make(a.v/b.v);}friend I operator%(const I&a,const I&b){return make(a.v%b.v);}
 I&operator+=(const I&b){v+=b.v;return *this;} I&operator-=(const I&b){v-=b.v;return *this;} I&operator*=(const I&b){v*=b.v;return *this;} I&operator/=(const I&b){v/=b.v;return *this;}
 friend bool operator<(const I&a,const I&b){return a.v<b.v;}friend bool operator>(const I&a,const I&b){return a.v>b.v;}friend bool operator<=(const I&a,const I&b){return a.v<=b.v;}friend bool operator>=(const I&a,const I&b){return a.v>=b.v;}friend bool operator==(const I&a,const I&b){return a.v==b.v;}friend bool operator!=(const I&a,const I&b){return a.v!=b.v;}
};

