/* cf-test
purpose = "Exclude range insertion before C++23."
clauses = ["associative.reqmts"]
mode = "diagnose"
code = "E.lookup.member"
years = [20]
*/
#include <set>
void f(std::set<int> &s) {
  int a[] = {1};
  s.insert_range(a); // cf-fail
}
