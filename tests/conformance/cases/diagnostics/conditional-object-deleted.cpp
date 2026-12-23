/* cf-test
purpose = "An unselected lvalue must still be copyable in the unevaluated operand."
clauses = ["expr.cond", "class.copy.ctor", "dcl.type.decltype"]
mode = "diagnose"
code = "E.copy.deleted"
*/
struct X {
  X() = default;
  X(const X &) = delete;
};
X x;
using R = decltype(false ? x : X{}); // cf-fail
