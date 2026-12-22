/* cf-test
purpose = "A hidden friend permits constexpr swap without any move assignment operator."
clauses = ["utility.swap","basic.lookup.argdep","swappable.requirements"]
mode = "run"
result = 42
hosted = true
*/
#include <utility>
struct X {
    int n;
    constexpr X(int v):n(v){}
    X(const X&)=delete;
    X& operator=(const X&)=delete;
    friend constexpr void swap(X& x, X& y) noexcept {std::swap(x.n,y.n);}
};
static_assert(!std::is_move_constructible_v<X>);
static_assert(std::is_swappable_v<X>);
static_assert(std::is_nothrow_swappable_v<X>);
constexpr int f(){X x(1), y(41);using std::swap;swap(x,y);return x.n + y.n;}
static_assert(f()==42);
int main(){return f();}
