/* cf-test
purpose = "Reject unsigned long where a promotion to int is unavailable."
clauses = ["c.math.abs"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
#include <cmath>
int main() { return std::abs(42UL); } // cf-fail
