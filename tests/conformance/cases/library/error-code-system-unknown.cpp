/* cf-test
purpose = "A system code with no portable mapping keeps both its value and category."
clauses = ["syserr.errcat.objects", "syserr.compare"]
mode = "run"
result = 42
hosted = true
*/
#include <system_error>
int main() {
  int values[] = {-1, 0x61234567};
  for (int n : values) {
    auto &system = std::system_category();
    std::error_code code(n, system);
    auto cond = code.default_error_condition();
    if (cond.value() != n || cond.category() != system || cond != code)
      return 1;
    if (code == std::error_condition(n, std::generic_category()))
      return 2;
  }
  return 42;
}
