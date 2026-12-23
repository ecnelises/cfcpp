/* cf-test
purpose = "Prefer a direct range constructor over the tagged constructor."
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
  Record(int (&a)[2]) : n(a[0] + a[1]) {}
  Record(std::from_range_t, int (&)[2]) : n(0) {}
};
int main() {
  int a[] = {20, 22};
  return std::ranges::to<Record>(a).n;
}
