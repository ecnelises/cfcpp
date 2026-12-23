/* cf-test
purpose = "Exclude insertion with assignment from multimap."
clauses = ["multimap.overview"]
mode = "diagnose"
code = "E.lookup.member"
*/
#include <map>
void f(std::multimap<int, int> &m) { m.insert_or_assign(1, 2); } // cf-fail
