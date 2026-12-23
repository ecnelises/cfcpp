/* cf-test
purpose = "Exclude at from the equivalent-key map interface."
clauses = ["multimap.overview"]
mode = "diagnose"
code = "E.lookup.member"
*/
#include <map>
void f(std::multimap<int, int> &m) { m.at(1); } // cf-fail
