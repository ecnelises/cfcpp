/* cf-test
purpose = "Deduce a trailing auto reference on an exported template."
clauses = ["module.import", "dcl.spec.auto", "dcl.fct"]
mode = "run"
result = 42
units = ["units/semantic_result_trailing.cppm"]
*/
import semantic_result_trailing;

struct S {
  int value = 40;
};
int main() {
  S s;
  select(s) += 2;
  return s.value;
}
