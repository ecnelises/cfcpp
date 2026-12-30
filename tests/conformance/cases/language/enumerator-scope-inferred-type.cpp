/* cf-test
purpose = "Keep the initializer type until a non-fixed enumeration is complete."
clauses = ["dcl.enum", "dcl.type.decltype"]
mode = "run"
result = 42
*/
#include <type_traits>
namespace Q {
enum E { A = 40, B = Q::A + (std::is_same_v<decltype(Q::A), int> ? 2 : 1) };
static_assert(std::is_same_v<decltype(Q::A), E>);
} // namespace Q
int main() { return Q::B; }
