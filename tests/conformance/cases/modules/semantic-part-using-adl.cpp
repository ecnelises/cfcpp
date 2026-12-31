/* cf-test
purpose = "Find an introduced function through the argument's associated namespace."
clauses = ["module.unit", "module.import", "namespace.udecl"]
mode = "run"
result = 42
units = ["units/semantic_part_using_adl_0.cppm","units/semantic_part_using_adl.cppm"]
*/
import semantic_part_using_adl;

int main() {
  M::X x;
  return f(x);
}
