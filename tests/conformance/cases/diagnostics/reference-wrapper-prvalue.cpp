/* cf-test
purpose = "The deleted rvalue overload prevents ref from storing the address of a temporary."
clauses = ["refwrap.helpers"]
mode = "diagnose"
code = "E.overload.deleted"
*/
#include <functional>
auto wrapper = std::ref(42); // cf-fail
