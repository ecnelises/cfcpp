/* cf-test
purpose = "Prefer the tagged constructor over a pair of iterators and pass the extra argument."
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
  Record(std::from_range_t, int (&a)[2], int b) : n(a[0] + a[1] + b) {}
  Record(int *, int *, int) : n(0) {}
};
int main() {
  int a[] = {20, 18};
  return std::ranges::to<Record>(a, 4).n;
}
