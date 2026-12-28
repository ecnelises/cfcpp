/* cf-test
purpose = "Keep a specialization formed in a private helper out of the exported overload list."
clauses = ["module.interface", "temp.inst", "temp.explicit", "basic.link"]
units = ["units/semantic_instantiated_private.cppm"]
mode = "run"
result = 42
*/
import semantic_instantiated_private;
int main() { return add(21); }
