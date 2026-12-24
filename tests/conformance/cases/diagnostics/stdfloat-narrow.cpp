/* cf-test
purpose = "Reject a nonconstant list conversion to a floating type of lower rank."
clauses = ["dcl.init.list", "conv.rank"]
mode = "diagnose"
code = "E.init.narrowing"
years = [23, 26]
*/
#include <stdfloat>
std::float32_t f(std::float64_t x) {
  std::float32_t y{x}; // cf-fail
  return y;
}
