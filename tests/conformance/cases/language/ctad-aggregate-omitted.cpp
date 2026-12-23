/* cf-test
purpose = "A trailing default member initializer does not contribute a deduction parameter."
clauses = ["over.match.class.deduct", "dcl.type.class.deduct"]
mode = "run"
result = 42
*/
#include <type_traits>
template <class A, class B = A> struct Range {
  A begin;
  B end{};
};
constexpr Range r{.begin = 42L};
static_assert(std::is_same_v<decltype(r), const Range<long>>);
int main() { return r.begin + r.end; }
