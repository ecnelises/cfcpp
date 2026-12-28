/* cf-test
purpose = "Reject a changed dependent exception condition when completing a global template across an import."
clauses = ["temp.over.link", "temp.inst", "module.import", "except.spec"]
units = ["units/semantic_fwd_condition_change.cppm"]
mode = "diagnose"
code = "E.except.spec"
*/
import semantic_fwd_condition_change;
template<class U> int f(U x) noexcept(sizeof(U) < 1) { // cf-fail
  return x;
}
