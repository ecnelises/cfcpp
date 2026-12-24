/* cf-test
purpose = "Even an exactly representable constant cannot implicitly lose extended conversion rank."
clauses = ["conv.double"]
mode = "diagnose"
code = "E.type.conversion"
years = [23, 26]
*/
#include <stdfloat>
std::float32_t x = 1.0f64; // cf-fail
