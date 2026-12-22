/* cf-test
purpose = "The subtraction operator constructs a wrapper of the difference"
clauses = ["const.wrap.class"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <utility>
int main() { return (std::cw<50> - std::cw<8>).value; }
