/* cf-test
purpose = "A non-exported introduction does not provide unqualified lookup to the importer."
clauses = ["module.unit", "module.import", "namespace.udecl"]
mode = "diagnose"
units = ["units/semantic_part_using_ext_0.cppm","units/semantic_part_using_ext.cppm"]
code = "E.lookup.name"
*/
import semantic_part_using_ext;

int main() {
  return f(40); // cf-fail
}
