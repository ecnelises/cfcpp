/* cf-test
purpose = "Reject a null stream argument for fgetc."
clauses = ["cstdio.syn","c.files"]
mode = "vm-ub"
code = "E.vm.ub.stream"
*/
#include <cstdio>
int main() { return std::fgetc(nullptr); } // cf-fail
