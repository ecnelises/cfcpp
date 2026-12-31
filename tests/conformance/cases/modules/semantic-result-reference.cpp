/* cf-test
purpose = "Update a hidden base field through an imported auto reference result."
clauses = ["module.import", "dcl.spec.auto", "expr.ref"]
mode = "run"
result = 42
units = ["units/semantic_result_reference.cppm"]
*/
import semantic_result_reference;

struct Base {
  int value = 2;
};
struct D : Base {
  int value = 9;
};
int main() {
  D d;
  base_field(d) += 40;
  return d.value == 9 ? d.Base::value : 0;
}
