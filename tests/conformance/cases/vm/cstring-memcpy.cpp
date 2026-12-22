/* cf-test
purpose = "Memcpy detects overlapping source and destination ranges in one array"
clauses = ["cstring.syn"]
mode = "vm-ub"
code = "E.vm.ub.overlap"
*/
#include <cstring>
int main() {
  char a[] = "abc";
  std::memcpy(a, a + 1, 3); // cf-fail
}
