/* cf-test
purpose = "Import a constrained primary after an explicit instantiation definition."
clauses = ["module.interface", "temp.inst", "temp.explicit", "basic.link"]
units = ["units/semantic_instantiated_constrain.cppm"]
mode = "run"
result = 42
*/
import semantic_instantiated_constrain;
int main() { return add(21); }
