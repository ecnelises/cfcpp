/* cf-test
purpose = "Construct from a common range with legacy input iterators."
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
struct Record {
  int n;
  Record(int *first, int *last) : n(*first + last[-1]) {}
};
int main() {
  int a[] = {20, 22};
  return std::ranges::to<Record>(a).n;
}
