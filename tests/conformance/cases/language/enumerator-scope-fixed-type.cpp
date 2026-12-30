/* cf-test
purpose = "Use the fixed unsigned underlying type until the closing brace, then the enum type."
clauses = ["dcl.enum", "dcl.type.decltype"]
mode = "run"
result = 42
*/
#include <type_traits>
namespace Q {
enum E : unsigned long long {
  A = 40,
  B = Q::A + (std::is_same_v<decltype(Q::A), unsigned long long> ? 2 : 1)
};
static_assert(std::is_same_v<decltype(Q::A), E>);
} // namespace Q
int main() { return Q::B; }
