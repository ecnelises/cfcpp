/* cf-test
purpose = "Pass a pointer through a member whose signature uses an alias."
clauses = ["module.import", "dcl.typedef", "temp.inst"]
units = ["units/semantic_member_type_indirect.cppm"]
mode = "run"
result = 42
*/
import semantic_member_type_indirect;
int main() {
  using Y = X<int>;
  int x = 42;
  return *Y{}.f(&x);
}
