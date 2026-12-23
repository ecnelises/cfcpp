/* cf-test
purpose = "Keep terminator protection when a character reference escapes into a function."
clauses = ["string.access"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <string>
void set(char &c) { c = '1'; } // cf-fail
int main() {
  std::string s(25, 'a');
  set(s[s.size()]);
}
