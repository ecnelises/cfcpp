/* cf-test
purpose = "Evaluate the array bound through a member alias after substitution."
clauses = ["module.import", "dcl.typedef", "temp.inst"]
units = ["units/semantic_member_type_bound.cppm"]
mode = "run"
result = 42
*/
import semantic_member_type_bound;
int main() {
  using Y = X<int>;
  Y y{};
  y.a[3] = 42;
  return y.a[3];
}
