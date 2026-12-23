/* cf-test
purpose = "Exclude heterogeneous key erasure before C++23."
clauses = ["associative.reqmts"]
mode = "diagnose"
code = "E.overload.none"
years = [20]
*/
#include <set>
#include <functional>
struct X {};
bool operator<(int, X);
bool operator<(X, int);
void f(std::set<int, std::less<>> &s) { s.erase(X{}); } // cf-fail
