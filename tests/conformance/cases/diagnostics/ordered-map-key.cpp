/* cf-test
purpose = "Disallow mutation of the key of a stored map element."
clauses = ["map.overview"]
mode = "diagnose"
code = "E.type.modify"
*/
#include <map>
void f(std::map<int, int> &m) { m.begin()->first = 2; } // cf-fail
