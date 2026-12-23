/* cf-test
purpose = "Reject flushing an input-only stream."
clauses = ["cstdio.syn","c.files"]
mode = "vm-ub"
code = "E.vm.ub.stream-order"
*/
#include <cstdio>
int main() { return std::fflush(stdin); } // cf-fail
