/* cf-test
purpose = "Require a duration specialization for time components."
clauses = ["time.hms.overview"]
mode = "diagnose"
code = "E.static_assert"
*/
#include <chrono>
std::chrono::hh_mm_ss<int> bad; // cf-fail
