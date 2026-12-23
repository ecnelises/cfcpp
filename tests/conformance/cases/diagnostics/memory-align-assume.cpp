/* cf-test
purpose = "Reject a non-power-of-two constant alignment."
clauses = ["ptr.align"]
mode = "diagnose"
code = "E.static_assert"
*/
#include <memory>
int *f(int *ptr) { return std::assume_aligned<3>(ptr); } // cf-fail
