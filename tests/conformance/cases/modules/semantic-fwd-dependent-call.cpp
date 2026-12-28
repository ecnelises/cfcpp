/* cf-test
purpose = "Call a previously declared template from the dependent body of another imported template."
clauses = ["temp.over.link", "temp.inst", "module.import"]
units = ["units/semantic_fwd_dependent_call.cppm"]
mode = "run"
result = 42
*/
import semantic_fwd_dependent_call;
template<class U> int f(U x) { return x + 1; }
int main() { return g(41); }
