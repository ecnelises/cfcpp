/* cf-test
purpose = "A constant wrapper converts to its value by const reference"
clauses = ["const.wrap.class"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <utility>
int main() { return std::cw<42>; }
