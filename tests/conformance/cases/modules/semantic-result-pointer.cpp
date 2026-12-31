/* cf-test
purpose = "Preserve the pointer layer and deduce its pointee from a return expression."
clauses = ["module.import", "dcl.spec.auto", "dcl.ptr"]
mode = "run"
result = 42
units = ["units/semantic_result_pointer.cppm"]
*/
import semantic_result_pointer;

int main() {
  int x = 40;
  *address(x) += 2;
  return x;
}
