/* cf-test
purpose = "Resolve a qualified value using the type parameter selected by the class alias."
clauses = ["module.import", "dcl.typedef", "temp.inst"]
units = ["units/semantic_member_type_lookup.cppm"]
mode = "run"
result = 42
*/
import semantic_member_type_lookup;
int main() {
  using Y = X<Base>;
  return Y{}.f();
}
