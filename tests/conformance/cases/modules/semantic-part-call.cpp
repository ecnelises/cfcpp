/* cf-test
purpose = "Call a function provided by the interface partition from the primary interface."
clauses = ["module.unit", "module.import", "basic.def.odr"]
mode = "run"
result = 42
units = ["units/semantic_part_call_0.cppm","units/semantic_part_call.cppm"]
*/
import semantic_part_call;

int main() { return use(40); }
