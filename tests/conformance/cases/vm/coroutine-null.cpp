/* cf-test
purpose = "Reject resuming an empty handle."
clauses = ["coroutine.handle","dcl.fct.def.coroutine"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <coroutine>
int main() {
  std::coroutine_handle<> h;
  h.resume(); // cf-fail
}
