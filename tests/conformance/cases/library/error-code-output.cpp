/* cf-test
purpose = "Insert the category name, a colon and the numeric value."
clauses = ["syserr.errcode.nonmembers"]
mode = "run"
result = 42
hosted = true
stdout = "generic:42\n"
*/
#include <system_error>
#include <string>
#include <iostream>
int main() {
  std::error_code e(42, std::generic_category());
  std::cout << e << '\n';
  return e.value();
}
