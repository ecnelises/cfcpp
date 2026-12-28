/* cf-test
purpose = "An empty expanded argument list cannot supply a nonzero sum."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_bad_size_empty.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_apply_bad_size_empty;
int main() {
  return test<>(); // cf-fail
}
