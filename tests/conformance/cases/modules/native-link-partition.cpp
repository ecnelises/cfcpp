/* cf-test
purpose = "Link an interface partition and its primary module under one owner."
clauses = ["module.unit", "module.import", "module.interface", "basic.link"]
units = ["units/native_link_part_values.cppm", "units/native_link_part.cppm"]
mode = "run"
result = 42
*/
import interop.part;
int main() { return read({40}); }
