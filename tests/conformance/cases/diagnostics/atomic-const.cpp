/* cf-test
purpose = "Reject a cv-qualified atomic value type."
clauses = ["atomics.types.generic"]
mode = "diagnose"
code = "E.static_assert"
*/
#include <atomic>
std::atomic<const int> counter(1); // cf-fail
