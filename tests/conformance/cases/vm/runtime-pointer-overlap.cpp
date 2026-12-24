/* cf-test
purpose = "Preserve overlap checks when calling the copy function through a pointer."
clauses = ["expr.call", "cstring.syn"]
mode = "vm-ub"
code = "E.vm.ub.overlap"
*/
#include <cstring>
int main() {
  char data[] = "1234";
  auto copy = &std::memcpy;
  copy(data + 1, data, 3); // cf-fail
  return 0;
}
