/* cf-test
purpose = "Order ordinary function templates with an associated size constraint."
clauses = ["module.reach", "temp.inst", "temp.constr.order"]
units = ["units/semantic_ordinary_overload.cppm"]
mode = "run"
result = 42
*/
import semantic_ordinary_overload;
int main() { return pick(39) + pick('a'); }
