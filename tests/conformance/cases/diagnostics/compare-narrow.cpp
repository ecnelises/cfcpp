/* cf-test
purpose = "A negative value cannot undergo the narrowing implicit conversion to unsigned in a three-way comparison."
clauses = ["expr.spaceship"]
mode = "diagnose"
code = "E.init.narrowing"
*/
#include <compare>
auto bad = -1 <=> 1u; // cf-fail
