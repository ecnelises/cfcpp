/* cf-test
purpose = "Rebind a dependent default argument to the parameter names of the definition."
clauses = ["temp.over.link", "temp.inst", "module.import", "dcl.fct.default"]
units = ["units/semantic_fwd_dependent_default.cppm"]
mode = "run"
result = 42
*/
import semantic_fwd_dependent_default;
int use() { return f(38); }
template<class U> int f(U x, int y) { return int(x) + y; }
int main() { return use() == f(38) ? use() : 1; }
