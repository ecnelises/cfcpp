/* cf-test
purpose = "Expand a transparent alias of an enclosing parameter on a static member template."
clauses = ["module.import", "temp.constr.order", "temp.constr.atomic"]
units = ["units/semantic_outer_identity.cppm"]
mode = "run"
result = 42
*/
import semantic_outer_identity;
int main() {
  using Y = X<int>;
  return Y::f(0);
}
