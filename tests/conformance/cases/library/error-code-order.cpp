/* cf-test
purpose = "Compare signed values after matching the error categories."
clauses = ["syserr.compare"]
mode = "run"
result = 42
hosted = true
*/
#include <system_error>
#include <string>
int main() {
  std::error_code a(-1, std::generic_category()), b(5, std::generic_category());
  std::error_condition first(-2, std::system_category()),
      last(-1, std::system_category());
  return a < b && b > a && a != b && (a <=> b) < 0 && first < last &&
                 last >= first
             ? 42
             : 1;
}
