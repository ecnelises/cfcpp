/* cf-test
purpose = "Inspect a declared result in sizeof without requiring a definition."
clauses = ["temp.over.link", "temp.inst", "module.import"]
units = ["units/semantic_fwd_unevaluated.cppm"]
mode = "run"
result = 42
*/
import semantic_fwd_unevaluated;
static_assert(sizeof(f(0)) == sizeof(int));
int main() { return 42; }
