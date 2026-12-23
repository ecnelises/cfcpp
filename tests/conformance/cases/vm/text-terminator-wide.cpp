/* cf-test
purpose = "Reject a nonzero high byte in the wide terminator."
clauses = ["string.accessors"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <string>
int main() {
  std::wstring s = L"x";
  auto p = s.data();
  p[s.size()] = L'\u0100'; // cf-fail
  return 1;
}
