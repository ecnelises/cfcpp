/* cf-test
purpose = "Reject an imported function template declaration when its trailing constraint is false."
clauses = ["module.import", "temp.inst", "temp.constr.decl"]
units = ["units/semantic_fwd_unsatisfied.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_fwd_unsatisfied;
int g() {
  return f(0); // cf-fail
}
