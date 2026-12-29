/* cf-test
purpose = "A reference parameter binds only an array of the declared extent."
clauses = ["module.import", "dcl.array", "class.mem"]
units = ["units/semantic_class_binding_member_parameter.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_member_parameter;
int main() {
  int x[4] = {42};
  return X<int>{}.f(x);
}
