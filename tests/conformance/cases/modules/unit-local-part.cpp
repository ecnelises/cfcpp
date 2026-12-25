/* cf-test
purpose = "An implementation partition shares module-linkage names and retains its own internal storage."
clauses = ["module.import", "module.unit", "basic.link"]
mode = "run"
result = 42
units = ["units/local_part.cppm", "units/local_part_api.cppm"]
*/
import local_part;
int main() { return inspect(); }
