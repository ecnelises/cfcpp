/* cf-test
purpose = "Compare nested arithmetic in the constraints of an imported declaration and its definition."
clauses = ["temp.over.link", "temp.inst", "module.import", "temp.constr.decl"]
units = ["units/semantic_fwd_head.cppm"]
mode = "run"
result = 42
*/
import semantic_fwd_head;
int early() { return f(42); }
template<class U>
  requires(sizeof(U) + 1 > 2)
int f(U x) {
  return x;
}
int main() { return early(); }
