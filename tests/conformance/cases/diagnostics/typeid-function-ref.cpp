/* cf-test
purpose = "A ref-qualifier on the function itself makes a type query ill-formed even in an unevaluated operand."
clauses = ["expr.typeid", "dcl.fct"]
mode = "diagnose"
code = "E.typeid.function"
*/
#include <typeinfo>
using F = int(long) && noexcept;
using Query = decltype(typeid(F)); // cf-fail
