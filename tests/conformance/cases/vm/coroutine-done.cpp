/* cf-test
purpose = "Require a suspended coroutine when calling done."
clauses = ["coroutine.handle","dcl.fct.def.coroutine"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <coroutine>
int main() {
  std::coroutine_handle<> h;
  return h.done(); // cf-fail
}
