/* cf-test
purpose = "Reject a nonzero terminator installed by a bulk copy."
clauses = ["string.accessors"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <string>
#include <cstring>
int main() {
  std::string a = "ab";
  std::memcpy(a.data(), "abc", 3); // cf-fail
}
