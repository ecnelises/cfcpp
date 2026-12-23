/* cf-test
purpose = "Transform each element after reducing iterator strength."
clauses = ["range.as.input.view","range.transform.view"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <ranges>
#include <type_traits>
int main() {
  int a[] = {10, 11};
  auto v = a | std::views::as_input |
           std::views::transform([](int i) { return i * 2; });
  int s = 0;
  for (int i : v)
    s += i;
  return s;
}
