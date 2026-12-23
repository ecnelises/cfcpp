/* cf-test
purpose = "A string of length zero also exposes a terminator."
clauses = ["string.accessors"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <string>
int main() {
  std::string s;
  *s.data() = 'b'; // cf-fail
}
