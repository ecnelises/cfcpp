/* cf-test
purpose = "Do not allow random access through a bidirectional map iterator."
clauses = ["map.overview"]
mode = "diagnose"
code = "E.type.binary"
*/
#include <map>
void f(std::map<int, int> &m) { auto i = m.begin() - 1; } // cf-fail
