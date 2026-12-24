/* cf-test
purpose = "Reject list initialization when a finite literal overflows the destination format."
clauses = ["dcl.init.list"]
mode = "diagnose"
code = "E.init.narrowing"
years = [23, 26]
*/
#include <stdfloat>
std::float32_t n{0x1p128f64}; // cf-fail
