/* cf-test
purpose = "Project a size query for every element of an imported alias pack."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_mapped_alias_pack.cppm"]
mode = "run"
result = 42
*/
import semantic_mapped_alias_pack;
int main() { return choose(0); }
