/* cf-test
purpose = "The fallback object swap exchanges two aggregates with nonthrowing implicit moves."
clauses = ["utility.swap","swappable.requirements"]
mode = "run"
result = 42
hosted = true
*/
#include <utility>
struct X { int n; }; static_assert(std::is_nothrow_swappable_v<X>);
int main(){X x{0},y{42};std::swap(x,y);return x.n;}
