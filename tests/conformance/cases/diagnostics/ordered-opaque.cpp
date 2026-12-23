/* cf-test
purpose = "Disallow lookup with an unrelated type and opaque comparator."
clauses = ["associative.reqmts"]
mode = "diagnose"
code = "E.overload.none"
*/
#include <set>
struct X {};
void f(std::set<int> &s) { s.find(X{}); } // cf-fail
