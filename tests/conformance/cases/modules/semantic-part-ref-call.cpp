/* cf-test
purpose = "Rebuild a reference-returning call in a default without copying the referent."
clauses = ["module.unit", "module.import", "dcl.fct.default"]
mode = "run"
result = 42
units = ["units/semantic_part_ref_call_0.cppm","units/semantic_part_ref_call.cppm"]
*/
import semantic_part_ref_call;

int main() {
  step();
  return step();
}
