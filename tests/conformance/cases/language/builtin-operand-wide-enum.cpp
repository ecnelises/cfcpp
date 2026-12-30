/* cf-test
purpose = "Preserve the wide underlying type of a fixed unscoped enumeration."
clauses = ["over.built", "conv.prom"]
mode = "run"
result = 42
*/
#include <type_traits>
enum E : unsigned long long { v = 42 };
struct C {
  operator E() const { return v; }
};
static_assert(std::is_same_v<decltype(+C{}), unsigned long long>);
int main() { return +C{}; }
