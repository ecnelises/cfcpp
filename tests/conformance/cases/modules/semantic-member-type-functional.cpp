/* cf-test
purpose = "Apply a functional conversion to an alias of an enclosing type parameter."
clauses = ["module.import", "dcl.typedef", "temp.inst"]
units = ["units/semantic_member_type_functional.cppm"]
mode = "run"
result = 42
*/
import semantic_member_type_functional;
int main() {
  using Y = X<int>;
  return Y{}.f();
}
