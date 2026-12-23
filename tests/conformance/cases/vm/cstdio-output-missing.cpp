/* cf-test
purpose = "Reject a missing argument after consuming a field width."
clauses = ["cstdio.syn","c.files"]
mode = "vm-ub"
code = "E.vm.ub.format"
*/
#include <cstdio>
int main() { return std::printf("%*d", 7); } // cf-fail
