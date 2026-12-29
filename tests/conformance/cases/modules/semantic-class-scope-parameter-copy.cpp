/* cf-test
purpose = "Bind a named reference parameter of an imported defaulted copy constructor."
clauses = ["module.import", "except.spec"]
units = ["units/semantic_class_scope_parameter_copy.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_parameter_copy;
int main() {
  X<int> x;
  return noexcept(X<int>(x)) ? 42 : 1;
}
