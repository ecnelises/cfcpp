/* cf-test
purpose = "A pointer added by the first declarator does not apply to the second declarator."
clauses = ["module.import", "dcl.typedef", "temp.inst"]
units = ["units/semantic_member_type_pointer_list.cppm"]
mode = "run"
result = 42
*/
import semantic_member_type_pointer_list;
int main() {
  using Y = X<int>;
  int n = 21;
  int *p = &n;
  Y y{&p, p};
  return **y.a + *y.b;
}
