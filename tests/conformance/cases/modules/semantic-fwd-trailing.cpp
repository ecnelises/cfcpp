/* cf-test
purpose = "Compare a trailing constraint after rebuilding an imported signature."
clauses = ["temp.over.link", "temp.inst", "module.import", "temp.constr.decl"]
units = ["units/semantic_fwd_trailing.cppm"]
mode = "run"
result = 42
*/
import semantic_fwd_trailing;
int early() { return f(42); }
template<class U>
int f(U x)
  requires(sizeof(U) + 1 > 2)
{
  return x;
}
int main() { return early(); }
