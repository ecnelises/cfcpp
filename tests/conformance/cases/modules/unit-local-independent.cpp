/* cf-test
purpose = "Allow another translation unit of the module to define its own static objects, functions and anonymous namespace."
clauses = ["module.import", "module.unit", "basic.link"]
mode = "run"
result = 42
units = ["units/local_source.cppm", "units/local_impl.cppu"]
*/
import local_source;
int main() { return inspect(); }
