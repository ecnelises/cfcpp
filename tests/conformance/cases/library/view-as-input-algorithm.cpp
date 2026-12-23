/* cf-test
purpose = "Return the final single-pass iterator and output from ranges copy."
clauses = ["range.as.input.iterator"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <ranges>
#include <type_traits>
#include <algorithm>
int main() {
  int a[] = {20, 22}, b[2] = {};
  auto v = a | std::views::as_input;
  auto result = std::ranges::copy(v, b);
  return result.in == v.end() && result.out == b + 2 ? b[0] + b[1] : 1;
}
