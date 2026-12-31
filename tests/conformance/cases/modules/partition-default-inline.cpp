/* cf-test
purpose = "Reuse the defaults inside an exported inline wrapper."
clauses = ["module.import", "dcl.fct.default"]
mode = "run"
result = 42
units = ["units/part_defaults_inline_core.cppm","units/part_defaults_inline.cppm"]
*/
import part_defaults_inline;

int main() { return proxy(); }
