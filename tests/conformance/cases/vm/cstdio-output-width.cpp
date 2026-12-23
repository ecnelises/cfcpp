/* cf-test
purpose = "Require int after promotion for a variable field width."
clauses = ["cstdio.syn","c.files"]
mode = "vm-ub"
code = "E.vm.ub.format"
*/
#include <cstdio>
int main() { return std::printf("%*d", 2L, 3); } // cf-fail
