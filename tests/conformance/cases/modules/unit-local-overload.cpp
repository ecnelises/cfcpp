/* cf-test
purpose = "An inaccessible static overload cannot win over a module-linkage function."
clauses = ["module.import", "module.unit", "basic.link"]
mode = "run"
result = 42
units = ["units/local_source.cppm", "units/local_overload.cppu"]
*/
import local_source;
int main() { return inspect(); }
