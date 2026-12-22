/* cf-test
purpose = "Wrapped address and indirection operators compose"
clauses = ["const.wrap.class"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <utility>
int main() { return (*&std::cw<42>).value; }
