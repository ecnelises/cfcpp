/* cf-test
purpose = "Exclude projections returning void from predicate adaptors."
clauses = ["range.filter.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <type_traits>
struct Bad {
  void operator()(int) const;
};
template <class R>
concept Can = requires(R &r) { std::views::filter(r, Bad{}); };
static_assert(!Can<int[2]>);
int main() { return 42; }
