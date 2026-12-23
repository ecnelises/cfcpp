/* cf-test
purpose = "Access a file after closing it."
clauses = ["cstdio.syn","c.files"]
mode = "vm-ub"
code = "E.vm.ub.stream"
*/
#include <cstdio>
int main() {
  auto f = std::tmpfile();
  std::fclose(f);
  return std::getc(f); // cf-fail
}
