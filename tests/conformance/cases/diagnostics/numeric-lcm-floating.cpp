/* cf-test
purpose = "Require integer arguments to the least common multiple."
clauses = ["numeric.ops.lcm"]
mode = "diagnose"
code = "E.static_assert"
*/
#include <numeric>
#include <functional>
#include <iterator>
#include <limits>
#include <type_traits>
int main() { return std::lcm(2, 3.5); } // cf-fail
