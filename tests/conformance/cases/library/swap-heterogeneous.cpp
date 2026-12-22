/* cf-test
purpose = "Heterogeneous swap traits check viability and noexcept in both directions independently."
clauses = ["meta.rel","swappable.requirements"]
mode = "run"
result = 42
hosted = true
*/
#include <utility>
struct A{};struct B{};
void swap(A&,B&) noexcept;
void swap(B&,A&);
static_assert(std::is_swappable_with_v<B&,A&>);
static_assert(!std::is_nothrow_swappable_with_v<A&,B&>);
static_assert(!std::is_swappable_with_v<const A&,B&>);
int main(){return 42;}
