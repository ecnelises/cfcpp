/* cf-test
purpose = "Use a private instantiated template inside an exported non-inline function."
clauses = ["module.interface", "temp.inst", "temp.explicit", "basic.link"]
units = ["units/semantic_instantiated_internal.cppm"]
mode = "run"
result = 42
*/
import semantic_instantiated_internal;
int main() { return calculate(40); }
