/* cf-test
purpose = "Introduce an object, a record and a function through a single declaration."
clauses = ["module.unit", "module.import", "namespace.udecl"]
mode = "run"
result = 42
units = ["units/semantic_part_using_combined_0.cppm","units/semantic_part_using_combined.cppm"]
*/
import semantic_part_using_combined;

int main() {
  S s{39};
  return f(s.v) + bias;
}
