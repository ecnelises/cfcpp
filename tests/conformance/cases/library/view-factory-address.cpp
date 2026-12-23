/* cf-test
purpose = "Obtain the element address even with a deleted address-of operator"
clauses = ["range.single.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
struct T {
  int n;
  T *operator&() = delete;
};
int main() {
  r::single_view s(T{42});
  const auto &t = s;
  static_assert(std::same_as<decltype(t.begin()), const T *>);
  return t.data()->n;
}
