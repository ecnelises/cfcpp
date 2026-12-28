/* cf-test
purpose = "Keep the enclosing parameter distinct from a fixed argument on a converting constructor."
clauses = ["module.import", "temp.constr.order", "temp.constr.atomic"]
units = ["units/semantic_outer_bad_ctor.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_outer_bad_ctor;
int main() {
  using Y = X<int>;
  return Y(0).result; // cf-fail
}
