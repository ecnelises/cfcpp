/* cf-test
purpose = "Reject an unsigned int outside the integral promotion exception."
clauses = ["c.math.abs"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
#include <cstdlib>
int main() { return std::abs(42U); } // cf-fail
