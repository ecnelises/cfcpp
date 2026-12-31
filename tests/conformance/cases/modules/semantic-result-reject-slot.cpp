/* cf-test
purpose = "Check assignments against the pointed-to type of an imported auto pointer reference."
clauses = ["module.import", "dcl.spec.auto"]
mode = "diagnose"
units = ["units/semantic_result_reject_slot.cppm"]
code = "E.type.conversion"
*/
import semantic_result_reject_slot;

struct S {
  int *ptr;
};
int main() {
  S s{};
  double y = 2;
  slot(s) = &y; // cf-fail
}
