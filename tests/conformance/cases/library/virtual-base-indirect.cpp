/* cf-test
purpose = "Identify a cv-qualified, privately inherited virtual base and indirect virtual edges."
clauses = ["meta.rel","class.mi"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <type_traits>
struct A {};
struct B : private virtual A {};
struct C : B {};
static_assert(std::is_virtual_base_of<A, B>::value);
static_assert(std::is_virtual_base_of_v<const A, volatile C>);
static_assert(!std::is_virtual_base_of_v<A, A> &&
              !std::is_virtual_base_of_v<B, C>);
int main() { return 42; }
