/* cf-test
purpose = "Deduce the return type only once an imported function template has a definition."
clauses = ["temp.over.link", "temp.inst", "module.import"]
units = ["units/semantic_fwd_deduced.cppm"]
mode = "run"
result = 42
*/
import semantic_fwd_deduced;
template<class U> auto value(U x) { return x; }
int main() { return value(42); }
