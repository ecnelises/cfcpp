/* cf-test
purpose = "Reject an overlong pattern and accept the empty suffix."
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
int main() {
  int a[] = {40};
  int b[] = {40, 2};
  return !std::ranges::starts_with(a, b) && !std::ranges::ends_with(a, b) &&
                 std::ranges::ends_with(a, a + 1, b, b)
             ? 42
             : 1;
}
