/* cf-test
purpose = "Use a qualified pseudo-destructor after substituting a scalar type."
clauses = ["module.reach", "temp.dep", "expr.prim.id.dtor"]
units = ["units/semantic_dtor_scalar.cppm"]
mode = "run"
result = 42
*/
import semantic_dtor_scalar;
int main() {
  int n = 42;
  int saved = n;
  end(n);
  return saved;
}
