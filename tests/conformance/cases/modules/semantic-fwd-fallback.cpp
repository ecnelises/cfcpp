/* cf-test
purpose = "Allow a non-template overload when a forward declaration has unsatisfied constraints."
clauses = ["temp.over.link", "temp.inst", "module.import", "temp.constr.decl"]
units = ["units/semantic_fwd_fallback.cppm"]
mode = "run"
result = 42
*/
import semantic_fwd_fallback;
template<class U>
int f(U x)
  requires(sizeof(U) > 1)
{
  return x;
}
int main() { return f(41) + f('a'); }
