/* cf-test
purpose = "Do not allow random access through a bidirectional set iterator."
clauses = ["set.overview"]
mode = "diagnose"
code = "E.type.binary"
*/
#include <set>
void f(std::set<int> &s) { auto i = s.begin() + 1; } // cf-fail
