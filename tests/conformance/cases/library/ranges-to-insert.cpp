/* cf-test
purpose = "Append by inserting at the end when no back insertion is available."
clauses = ["range.utility.conv.to"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_ranges_to_container = 202202}
*/
#include <ranges>
#include <vector>
#include <type_traits>
struct Values {
  using value_type = int;
  int a[3];
  int n = 0;
  int *begin() { return a; }
  int *end() { return a + n; }
  int *insert(int *i, int val) {
    if (i != end())
      return a;
    *i = val;
    ++n;
    return i;
  }
};
int main() {
  int a[] = {10, 32};
  auto c = std::ranges::to<Values>(a);
  return c.n == 2 ? c.a[0] + c.a[1] : 1;
}
