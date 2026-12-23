/* cf-test
purpose = "Read immediately after writing without a position change or flush."
clauses = ["cstdio.syn","c.files"]
mode = "vm-ub"
code = "E.vm.ub.stream-order"
*/
#include <cstdio>
int main() {
  auto f = std::tmpfile();
  std::putc(1, f);
  return std::getc(f); // cf-fail
}
