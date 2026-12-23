/* cf-test
purpose = "Disallow writing a mapped value through a constant map iterator."
clauses = ["map.overview"]
mode = "diagnose"
code = "E.type.modify"
*/
#include <map>
void f(const std::map<int, int> &m) { m.begin()->second = 2; } // cf-fail
