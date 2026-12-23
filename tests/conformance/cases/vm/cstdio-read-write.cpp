/* cf-test
purpose = "Write immediately after reading a byte from an update stream."
clauses = ["cstdio.syn","c.files"]
mode = "vm-ub"
code = "E.vm.ub.stream-order"
*/
#include <cstdio>
int main() {
  auto f = std::tmpfile();
  std::putc(1, f);
  std::rewind(f);
  std::getc(f);
  return std::putc(2, f); // cf-fail
}
