/* cf-test
purpose = "Deduce return types after a provider-side template call."
clauses = ["module.interface", "temp.inst", "temp.explicit", "basic.link"]
units = ["units/semantic_instantiated_deduced.cppm"]
mode = "run"
result = 42
*/
import semantic_instantiated_deduced;
int main() { return sent() + add(10); }
