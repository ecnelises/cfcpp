/* cf-test
purpose = "An extended source requires an explicit cast to a lower-rank standard type."
clauses = ["conv.double"]
mode = "diagnose"
code = "E.type.conversion"
years = [23, 26]
*/
#include <stdfloat>
float f(std::float64_t value) {
  return value; // cf-fail
}
