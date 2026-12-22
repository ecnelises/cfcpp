/* cf-test
purpose = "The reference wrapper constructor rejects a temporary even for a const referent."
clauses = ["refwrap.const"]
mode = "diagnose"
code = "E.overload.none"
*/
#include <functional>
std::reference_wrapper<const int> r(42); // cf-fail
