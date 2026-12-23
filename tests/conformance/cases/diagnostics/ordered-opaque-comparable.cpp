/* cf-test
purpose = "Do not use a heterogeneous argument merely because comparisons exist."
clauses = ["associative.reqmts"]
mode = "diagnose"
code = "E.overload.none"
*/
#include <set>
struct X {};
bool operator<(int, X);
bool operator<(X, int);
void f(std::set<int> &s) { s.find(X{}); } // cf-fail
