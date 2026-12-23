/* cf-test
purpose = "Reject closing an invalidated file handle."
clauses = ["cstdio.syn","c.files"]
mode = "vm-ub"
code = "E.vm.ub.stream"
*/
#include <cstdio>
int main() {
  auto f = std::tmpfile();
  std::fclose(f);
  return std::fclose(f); // cf-fail
}
