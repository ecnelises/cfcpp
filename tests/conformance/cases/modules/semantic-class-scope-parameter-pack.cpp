/* cf-test
purpose = "Bind an empty and a nonempty function parameter pack in sizeof ellipsis."
clauses = ["module.import", "except.spec", "temp.variadic"]
units = ["units/semantic_class_scope_parameter_pack.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_parameter_pack;
int main() {
  X<int> x;
  return noexcept(x.f(1, 2)) && !noexcept(x.f()) ? 42 : 1;
}
