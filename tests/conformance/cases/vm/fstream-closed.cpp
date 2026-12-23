/* cf-test
purpose = "A closed file buffer has no associated native handle."
clauses = ["filebuf.members","file.native"]
mode = "vm-ub"
years = [26]
code = "E.vm.ub.precondition"
*/
#include <fstream>
int main() {
  std::filebuf b;
  b.native_handle(); // cf-fail
}
