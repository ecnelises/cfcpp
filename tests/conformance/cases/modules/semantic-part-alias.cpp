/* cf-test
purpose = "Retain the namespace alias type in a cross-partition overload."
clauses = ["module.unit", "module.import", "dcl.typedef"]
mode = "run"
result = 42
units = ["units/semantic_part_alias_0.cppm","units/semantic_part_alias.cppm"]
*/
import semantic_part_alias;

int main() { return N::sum(); }
