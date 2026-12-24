/* cf-test
purpose = "A deleted customization prevents swapping and a potentially throwing customization affects only the nothrow trait."
clauses = ["meta.unary.prop","swappable.requirements"]
mode = "run"
result = 42
hosted = true
*/
#include <utility>
struct A { friend void swap(A&,A&)=delete; };
struct B { friend void swap(B&,B&) {} };
static_assert(!std::is_swappable_v<A>);
static_assert(std::is_swappable_v<B> && !std::is_nothrow_swappable_v<B>);
static_assert(!std::is_swappable_v<A[2]>);
static_assert(std::is_swappable_v<B[2][3]>);
static_assert(!std::is_nothrow_swappable_v<B[2][3]>);
static_assert(!std::is_swappable_v<const int[2]>);
int main(){return 42;}
