/* cf-test
purpose = "Require a function template definition before using its undeduced return type."
clauses = ["module.import", "temp.inst", "dcl.spec.auto"]
units = ["units/semantic_fwd_result.cppm"]
mode = "diagnose"
code = "E.sema"
*/
import semantic_fwd_result;
int g() {
  return f(0); // cf-fail
}
