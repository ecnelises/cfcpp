/* cf-test
purpose = "Reject a consumer call that supplies a singleton to a concept requiring a pair."
clauses = ["module.import", "temp.constr.concept", "temp.variadic"]
years = [26]
units = ["units/semantic_apply_head_bad_types.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_apply_head_bad_types;
int main() {
  return eval<Accept, int>(); // cf-fail
}
