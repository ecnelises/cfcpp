/* cf-test
purpose = "Call a global function template before and after completing the imported declaration."
clauses = ["module.unit", "basic.link", "temp.over.link"]
units = ["units/attach_global_early_call.cppm"]
mode = "run"
result = 42
*/
import attach_global_early_call;
int get() { return f(40); }
template<class U> int f(U x) { return x + 2; }
int main() { return get() == f(40) ? get() : 1; }
