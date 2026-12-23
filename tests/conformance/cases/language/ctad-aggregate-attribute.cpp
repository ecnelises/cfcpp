/* cf-test
purpose = "Member attributes do not appear in aggregate deduction parameter types."
clauses = ["over.match.class.deduct", "dcl.type.class.deduct"]
mode = "run"
result = 42
*/
#include <type_traits>
template <class X, class Y> struct Duo {
  [[no_unique_address]] X first{};
  [[no_unique_address]] Y second{};
};
struct Empty {};
constexpr auto p = Duo{Empty{}, 42L};
static_assert(std::is_same_v<decltype(p), const Duo<Empty, long>>);
int main() { return p.second; }
