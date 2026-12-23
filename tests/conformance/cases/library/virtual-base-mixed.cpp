/* cf-test
purpose = "Ambiguous access does not prevent identifying a virtual base in a mixed hierarchy."
clauses = ["meta.rel","class.mi"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <type_traits>
struct A {};
struct B : virtual A {};
struct C : A {};
struct D : B, C {};
static_assert(std::is_virtual_base_of_v<A, D>);
static_assert(!std::is_convertible_v<D *, A *>);
static_assert(std::is_base_of_v<A, D>);
int main() { return 42; }
