/* cf-test
purpose = "Use an imported default function argument both before and after the template definition."
clauses = ["temp.over.link", "temp.inst", "module.import", "dcl.fct.default"]
units = ["units/semantic_fwd_parameter_default.cppm"]
mode = "run"
result = 42
*/
import semantic_fwd_parameter_default;
int use() { return f(40); }
template<class U> int f(U x, int y) { return int(x) + y; }
int main() { return use() == f(40) ? use() : 1; }
