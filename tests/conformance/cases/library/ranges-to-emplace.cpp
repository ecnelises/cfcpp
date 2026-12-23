/* cf-test
purpose = "Prefer positional emplace when no back insertion is available."
clauses = ["range.utility.conv.to"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = {__cpp_lib_ranges_to_container = 202202}
*/
#include <ranges>
#include <vector>
#include <type_traits>
struct Choice {
  int sum = 0;
  int *end() { return nullptr; }
  void emplace(int *, int i) { sum += i; }
  void insert(int *, int) { sum = -92; }
};
int main() {
  int a[] = {20, 22};
  return std::ranges::to<Choice>(a).sum;
}
