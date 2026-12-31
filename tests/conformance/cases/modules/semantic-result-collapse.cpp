/* cf-test
purpose = "Collapse an auto rvalue reference return initialized by an lvalue."
clauses = ["module.import", "dcl.spec.auto", "dcl.ref"]
mode = "run"
result = 42
units = ["units/semantic_result_collapse.cppm"]
*/
import semantic_result_collapse;

int main() {
  int x = 40;
  borrow(x) += 2;
  return x;
}
