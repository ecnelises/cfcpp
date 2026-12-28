/* cf-test
purpose = "Reject an imported ordinary function template in a constant expression."
clauses = ["module.reach", "temp.inst", "expr.const"]
units = ["units/semantic_ordinary_runtime.cppm"]
mode = "diagnose"
code = "E.constexpr"
*/
import semantic_ordinary_runtime;
static_assert(step(41) == 42); // cf-fail
int main() { return 42; }
