/* cf-test
purpose = "Keep a single candidate when redeclaring an imported global function template."
clauses = ["module.unit", "basic.link", "temp.over.link"]
units = ["units/attach_global_prototype.cppm"]
mode = "run"
result = 42
*/
import attach_global_prototype;
template<class U> int f(U);
int main() { return f(42); }
