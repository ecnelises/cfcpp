/* cf-test
purpose = "A comparison of bool and a distinct arithmetic type is ill-formed."
clauses = ["expr.spaceship"]
mode = "diagnose"
code = "E.compare.operands"
*/
#include <compare>
auto bad = true <=> 1; // cf-fail
