/* cf-test
purpose = "Retain a result declarator across both sets of template parameters."
clauses = ["module.import", "dcl.spec.auto", "temp.mem"]
mode = "run"
result = 42
units = ["units/semantic_result_method_template.cppm"]
*/
import semantic_result_method_template;

struct A {
  int value = 2;
};
int main() {
  Host<int> obj{40};
  A other;
  obj.pick(other) += obj.data;
  return other.value;
}
