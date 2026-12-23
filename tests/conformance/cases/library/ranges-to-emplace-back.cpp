/* cf-test
purpose = "Prefer emplace_back when all append operations are available."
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
  void emplace_back(int i) { sum += i; }
  void push_back(int) { sum = -90; }
  int *end() { return nullptr; }
  void emplace(int *, int) { sum = -91; }
  void insert(int *, int) { sum = -92; }
};
int main() {
  int a[] = {20, 22};
  return std::ranges::to<Choice>(a).sum;
}
