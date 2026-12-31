/* cf-test
purpose = "Write through an imported reference to a deduced pointer."
clauses = ["module.import", "dcl.spec.auto", "dcl.ptr", "dcl.ref"]
mode = "run"
result = 42
units = ["units/semantic_result_slot.cppm"]
*/
import semantic_result_slot;

struct S {
  int *ptr;
};
int main() {
  int n = 42;
  S s{};
  slot(s) = &n;
  return *s.ptr;
}
