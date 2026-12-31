/* cf-test
purpose = "A private using-enum-declaration does not introduce the enumerators in a client."
clauses = ["module.unit", "module.import", "enum.udecl"]
mode = "diagnose"
units = ["units/semantic_part_using_ue_none_0.cppm","units/semantic_part_using_ue_none.cppm"]
code = "E.lookup.name"
*/
import semantic_part_using_ue_none;

int main() {
  return int(x); // cf-fail
}
