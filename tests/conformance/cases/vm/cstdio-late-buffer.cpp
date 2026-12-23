/* cf-test
purpose = "Reject a change of buffering after using the file."
clauses = ["cstdio.syn","c.files"]
mode = "vm-ub"
code = "E.vm.ub.stream-order"
*/
#include <cstdio>
int main() {
  auto f = std::tmpfile();
  std::fputc(1, f);
  return std::setvbuf(f, nullptr, _IONBF, 0); // cf-fail
}
