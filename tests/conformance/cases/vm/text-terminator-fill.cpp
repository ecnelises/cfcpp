/* cf-test
purpose = "Reject memset across the exposed string terminator."
clauses = ["string.accessors"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <string>
#include <cstring>
int main() {
  std::string a = "ab";
  std::memset(a.data(), 'b', 3); // cf-fail
}
