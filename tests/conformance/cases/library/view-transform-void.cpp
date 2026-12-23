/* cf-test
purpose = "Do not construct a view for a projection returning void."
clauses = ["range.transform.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <type_traits>
struct F {
  void operator()(int) const;
};
template <class R>
concept Good = requires(R &r) { std::views::transform(r, F{}); };
static_assert(!Good<int[3]>);
int main() { return 42; }
