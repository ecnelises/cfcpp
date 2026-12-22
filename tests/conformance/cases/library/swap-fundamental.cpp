/* cf-test
purpose = "Swap traits distinguish mutable lvalues from rvalues, functions and arrays of unknown bound."
clauses = ["meta.unary.prop","meta.rel","utility.swap","swappable.requirements"]
mode = "run"
result = 42
hosted = true
*/
#include <utility>
static_assert(std::is_nothrow_swappable_v<int>);
static_assert(std::is_swappable_with_v<int&,int&>);
static_assert(!std::is_swappable_with_v<int,int>);
static_assert(!std::is_swappable_v<void>);
static_assert(!std::is_swappable_v<const int>);
static_assert(!std::is_swappable_v<int()>);
static_assert(!std::is_swappable_v<int[]>);
int main(){int a=0,b=42; std::swap(a,b);return a;}
