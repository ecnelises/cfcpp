/* cf-test
purpose = "Distinguish long and long long even when both occupy eight bytes."
clauses = ["cstdio.syn","c.files"]
mode = "vm-ub"
code = "E.vm.ub.format"
*/
#include <cstdio>
int main() { return std::printf("%lld", 42L); } // cf-fail
