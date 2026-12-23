/* cf-test
purpose = "Assignment retains the category and clear restores the system category."
clauses = ["syserr.errcode.modifiers","syserr.errcode.observers"]
mode = "run"
result = 42
hosted = true
*/
#include <system_error>
#include <string>
int main() {
  std::error_code a;
  a.assign(7, std::generic_category());
  std::error_code b = a;
  b.clear();
  return a.value() == 7 && bool(a) && !b &&
                 b.category() == std::system_category() && a != b
             ? 42
             : 1;
}
