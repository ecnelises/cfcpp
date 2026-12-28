/* cf-test
purpose = "The named constant and its dependent sizeof initializer identify different arguments."
clauses = ["module.import", "temp.constr.order", "temp.dep.constexpr"]
units = ["units/semantic_static_mapping_bad_query.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_static_mapping_bad_query;
int main() {
  using Y = X<int>;
  return Y{}.f(); // cf-fail
}
