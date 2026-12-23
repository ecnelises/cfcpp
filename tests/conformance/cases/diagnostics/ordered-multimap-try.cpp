/* cf-test
purpose = "Exclude conditional emplacement from multimap."
clauses = ["multimap.overview"]
mode = "diagnose"
code = "E.lookup.member"
*/
#include <map>
void f(std::multimap<int, int> &m) { m.try_emplace(1, 2); } // cf-fail
