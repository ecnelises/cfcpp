/* cf-test
purpose = "Fall back to appending elements to an empty destination."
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
  int n = 0;
  void push_back(int x) { n += x; }
};
int main() {
  int a[] = {20, 22};
  return std::ranges::to<Values>(a).n;
}
