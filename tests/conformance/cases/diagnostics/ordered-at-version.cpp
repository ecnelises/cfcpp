/* cf-test
purpose = "Exclude heterogeneous checked access before C++26."
clauses = ["map.access"]
mode = "diagnose"
code = "E.overload.none"
years = [20,23]
*/
#include <map>
#include <functional>
struct X {};
bool operator<(int, X);
bool operator<(X, int);
void f(std::map<int, int, std::less<>> &m) { m.at(X{}); } // cf-fail
