/* cf-test
purpose = "Retain one generated class when importing the interface both directly and through a re-export"
clauses = ["module.import", "module.reach", "meta.reflection.define.aggregate", "temp.inst"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
units = ["units/generated.cppm", "units/generated_bridge.cppm"]
*/
import generated_bridge;
import generated;
int main() {
  Row r{9, 32};
  return total(r);
}
