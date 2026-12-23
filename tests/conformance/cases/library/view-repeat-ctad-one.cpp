/* cf-test
purpose = "A one-argument deduction guide defaults the bound to unreachable"
clauses = ["range.repeat.view"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <ranges>
int main() {
  std::ranges::repeat_view r(42);
  return *r.begin();
}
