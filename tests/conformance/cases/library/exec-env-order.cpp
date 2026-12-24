/* cf-test
purpose = "Choose the first environment with a matching query"
clauses = ["exec.env"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>

namespace ex = std::execution;
struct A {};
struct B {};
constexpr ex::env e{ex::prop{A{}, 19}, ex::prop{B{}, 23}, ex::prop{B{}, 42}};
static_assert(e.query(B{}) == 23);
static_assert(noexcept(e.query(A{})));
int main() { return e.query(A{}) + e.query(B{}); }
