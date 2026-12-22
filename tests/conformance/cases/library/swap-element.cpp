/* cf-test
purpose = "Built-in arrays use argument-dependent lookup for their nonassignable elements."
clauses = ["utility.swap","swappable.requirements"]
mode = "run"
result = 42
hosted = true
*/
#include <utility>
struct X{int n; X& operator=(const X&)=delete;
    friend void swap(X& x, X& y) noexcept{std::swap(x.n,y.n);}
};
int main(){X x[2]{{5},{6}},y[2]{{16},{21}};std::swap(x,y);return x[0].n+x[1].n+y[0].n;}
