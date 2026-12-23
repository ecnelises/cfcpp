/* cf-test
purpose = "Reuse the first matching position on repeated forward begin calls."
clauses = ["range.filter.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <type_traits>
int calls = 0;
struct P {
  bool operator()(int x) const {
    ++calls;
    return x > 40;
  }
};
int main() {
  int a[] = {1, 5, 17, 42};
  auto v = a | std::views::filter(P{});
  auto i = v.begin();
  int seen = calls;
  auto j = v.begin();
  return seen == 4 && calls == seen && i == j ? *j : 1;
}
