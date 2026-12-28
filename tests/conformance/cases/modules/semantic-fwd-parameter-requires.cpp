/* cf-test
purpose = "Keep a function parameter in scope in a trailing constraint across an import."
clauses = ["temp.over.link", "temp.inst", "module.import", "temp.constr.decl"]
units = ["units/semantic_fwd_parameter_requires.cppm"]
mode = "run"
result = 42
*/
import semantic_fwd_parameter_requires;
int g() { return f(42); }
template<class U>
int f(U x)
  requires(sizeof(x) > 1)
{
  return x;
}
int main() { return g(); }
