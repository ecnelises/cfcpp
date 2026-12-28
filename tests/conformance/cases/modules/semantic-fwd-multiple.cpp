/* cf-test
purpose = "Complete two specializations requested before a definition with renamed template parameters."
clauses = ["temp.over.link", "temp.inst", "module.import"]
units = ["units/semantic_fwd_multiple.cppm"]
mode = "run"
result = 42
*/
import semantic_fwd_multiple;
int a() { return code(12) + code(short(30)); }
template<class U> int code(U n) { return int(n); }
int main() { return a(); }
