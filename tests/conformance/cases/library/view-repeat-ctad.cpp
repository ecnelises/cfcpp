/* cf-test
purpose = "Deduction from two arguments retains both the element and the bound"
clauses = ["range.repeat.view"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
int main() {
  std::ranges::repeat_view r(40, 2);
  return r.front() + r.size();
}
