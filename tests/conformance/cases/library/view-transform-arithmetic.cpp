/* cf-test
purpose = "Use ordering, subtraction, addition and postincrement on a transformed range."
clauses = ["range.transform.iterator"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <type_traits>
int main() {
  int a[] = {2, 4, 6};
  auto r = std::views::transform(a, [](int x) { return x * 7; });
  auto i = r.begin();
  auto old = i++;
  ++i;
  return i - old == 2 && i == old + 2 && old < i && (i <=> old) > 0 ? *i : 1;
}
