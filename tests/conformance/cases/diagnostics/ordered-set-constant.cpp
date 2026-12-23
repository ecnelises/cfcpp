/* cf-test
purpose = "Disallow mutation of a set element through an iterator."
clauses = ["set.overview","associative.reqmts"]
mode = "diagnose"
code = "E.type.modify"
*/
#include <set>
void f(std::set<int> &s) { *s.begin() = 2; } // cf-fail
