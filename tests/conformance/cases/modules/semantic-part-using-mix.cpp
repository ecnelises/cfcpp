/* cf-test
purpose = "Preserve an ordinary function and a function template introduced by the same using-declaration."
clauses = ["module.unit", "module.import", "namespace.udecl"]
mode = "run"
result = 42
units = ["units/semantic_part_using_mix_0.cppm","units/semantic_part_using_mix.cppm"]
*/
import semantic_part_using_mix;

int main() { return f(10) + f(27L); }
