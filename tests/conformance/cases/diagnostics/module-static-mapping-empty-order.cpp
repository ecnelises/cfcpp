/* cf-test
purpose = "An empty class pack remains part of a dependent initializer during ordering."
clauses = ["module.import", "temp.constr.order", "temp.dep.constexpr"]
units = ["units/semantic_static_mapping_bad_empty_order.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_static_mapping_bad_empty_order;
int main() {
  using Y = X<>;
  return Y{}.f(); // cf-fail
}
