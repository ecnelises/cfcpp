/* cf-test
purpose = "Read the value stored by the variable template"
clauses = ["const.wrap.class"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <utility>
int main() { return std::cw<42>.value; }
