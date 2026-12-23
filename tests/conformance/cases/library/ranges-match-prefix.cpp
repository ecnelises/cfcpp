/* cf-test
purpose = "Check prefix and suffix under independent projections."
clauses = ["alg.starts.with","alg.ends.with"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_ranges_starts_ends_with = 202106}
*/
#include <algorithm>
#include <type_traits>
#include <utility>
struct S {
  int k;
};
int main() {
  S a[] = {{40}, {2}, {3}};
  int first[] = {40, 2};
  int last[] = {2, 3};
  return std::ranges::starts_with(a, first, {}, &S::k) &&
                 std::ranges::ends_with(a, last, {}, &S::k) &&
                 !std::ranges::ends_with(first, last)
             ? 42
             : 1;
}
