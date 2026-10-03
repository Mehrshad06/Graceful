#include "gcore.h"
int main(int c,char**v){ printf("%zu\n", gc::enumerateCached(atoi(v[1]),atoi(v[2])).size()); }
