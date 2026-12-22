/* cf-test
purpose = "An ordering comparison returns a constant boolean wrapper"
clauses = ["const.wrap.class"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <utility>
int main() { return (std::cw<2> < std::cw<3>).value ? 42 : 0; }
