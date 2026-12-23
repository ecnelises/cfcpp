/* cf-test
purpose = "Exclude subscripting from a multimap."
clauses = ["multimap.overview"]
mode = "diagnose"
code = "E.lookup.member"
*/
#include <map>
void f(std::multimap<int, int> &m) { m[1] = 2; } // cf-fail
