/* cf-test
purpose = "Reject zero as a template alignment argument."
clauses = ["ptr.align"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
*/
#include <memory>
bool f(int *ptr) { return std::is_sufficiently_aligned<0>(ptr); } // cf-fail
