/* cf-test
purpose = "Reserved storage beyond the visible array is not user-accessible."
clauses = ["string.accessors"]
mode = "vm-ub"
code = "E.vm.ub.bounds"
*/
#include <string>
int main() {
  std::string a = "abc";
  a.reserve(40);
  auto p = a.data();
  p[4] = 0; // cf-fail
}
