/* cf-test
purpose = "Define a global function template declared in an imported linkage specification."
clauses = ["module.unit", "basic.link", "temp.over.link"]
units = ["units/attach_global_function.cppm"]
mode = "run"
result = 42
*/
import attach_global_function;
template<class U> int f(U n) { return n; }
int main() { return f(42); }
