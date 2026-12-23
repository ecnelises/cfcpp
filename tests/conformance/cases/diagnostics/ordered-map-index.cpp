/* cf-test
purpose = "Disallow a potentially inserting subscript on a constant map."
clauses = ["map.access"]
mode = "diagnose"
code = "E.overload.none"
*/
#include <map>
void f(const std::map<int, int> &m) { m[1] = 2; } // cf-fail
