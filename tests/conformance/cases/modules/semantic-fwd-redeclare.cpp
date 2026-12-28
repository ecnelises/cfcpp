/* cf-test
purpose = "Keep the identity of an imported template through another declaration and then its definition."
clauses = ["temp.over.link", "temp.inst", "module.import"]
units = ["units/semantic_fwd_redeclare.cppm"]
mode = "run"
result = 42
*/
import semantic_fwd_redeclare;
template<class W> int f(W);
int use() { return f(42); }
template<class U> int f(U x) { return x; }
int main() { return use(); }
