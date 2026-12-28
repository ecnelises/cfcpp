/* cf-test
purpose = "Reject a type-id that directly denotes a cv-qualified function in a type query."
clauses = ["expr.typeid", "dcl.fct"]
mode = "diagnose"
code = "E.typeid.function"
*/
#include <typeinfo>
using F = int() const volatile;
const auto &info = typeid(F); // cf-fail
