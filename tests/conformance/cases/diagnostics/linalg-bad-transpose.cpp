/* cf-test
purpose = "A transpose requires a rank-two view."
clauses = ["linalg.transp.transposed"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
*/
#include <linalg>
int data[2];
auto v = std::linalg::transposed(std::mdspan(data)); // cf-fail
