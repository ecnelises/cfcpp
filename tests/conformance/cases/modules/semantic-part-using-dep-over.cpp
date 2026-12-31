/* cf-test
purpose = "Order two function templates introduced from the same namespace in an interface partition."
clauses = ["module.unit", "module.import", "namespace.udecl"]
mode = "run"
result = 42
units = ["units/semantic_part_using_dep_over_0.cppm","units/semantic_part_using_dep_over.cppm"]
*/
import semantic_part_using_dep_over;

int main() {
  int n = 17;
  return f(20) + f(&n);
}
