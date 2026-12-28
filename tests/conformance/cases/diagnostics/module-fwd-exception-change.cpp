/* cf-test
purpose = "Reject a potentially throwing definition after a nonthrowing forward declaration in an interface."
clauses = ["temp.over.link", "temp.inst", "module.import", "except.spec"]
units = ["units/semantic_fwd_exception_change.cppm"]
mode = "diagnose"
code = "E.except.spec"
*/
import semantic_fwd_exception_change;
template<class U> int f(U x) noexcept(false) { // cf-fail
  return x;
}
