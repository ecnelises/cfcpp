/* cf-test
purpose = "Reject unsigned long long without a promotion to int."
clauses = ["c.math.abs"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
#include <cstdlib>
int main() { return std::abs(42ULL); } // cf-fail
