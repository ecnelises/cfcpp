/* cf-test
purpose = "Reject a write through the const reference deduced by an imported function."
clauses = ["module.import", "dcl.spec.auto"]
mode = "diagnose"
units = ["units/semantic_result_reject_write.cppm"]
code = "E.type.modify"
*/
import semantic_result_reject_write;

int main() {
  int n = 40;
  get(n) += 2; // cf-fail
  return n;
}
