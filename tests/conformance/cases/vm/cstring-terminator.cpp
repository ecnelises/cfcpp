/* cf-test
purpose = "A string length scan cannot leave the input array to find its terminator"
clauses = ["cstring.syn"]
mode = "vm-ub"
code = "E.vm.ub.bounds"
*/
#include <cstring>
int main() {
  char a[2] = {'a', 'b'};
  return std::strlen(a); // cf-fail
}
