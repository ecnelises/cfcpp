/* cf-test
purpose = "Use an explicitly instantiated function template with a parameter pack."
clauses = ["module.interface", "temp.inst", "temp.explicit", "basic.link"]
units = ["units/semantic_instantiated_pack.cppm"]
mode = "run"
result = 42
*/
import semantic_instantiated_pack;
int main() { return total(21, 21); }
