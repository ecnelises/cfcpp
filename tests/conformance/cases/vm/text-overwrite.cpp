/* cf-test
purpose = "The overwrite operation must not report more than the supplied capacity."
clauses = ["string.capacity"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
years = [23,26]
*/
#include <string>
int main() {
  std::string s = "abc";
  s.resize_and_overwrite( // cf-fail
      3, [](char *, std::size_t n) { return n + 1; });
}
