/* cf-test
purpose = "An implementation helper reachable from an exported template stays hidden from importer lookup"
clauses = ["module.import", "module.reach", "meta.reflection.define.aggregate"]
mode = "diagnose"
code = "E.lookup.name"
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
units = ["units/generated.cppm"]
*/
import generated;
int main() {
  Row r{9, 32};
  return adjust(r.value); // cf-fail
}
