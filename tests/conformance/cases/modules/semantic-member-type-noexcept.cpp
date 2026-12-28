/* cf-test
purpose = "Substitute the class alias in an exception specification before a noexcept query."
clauses = ["module.import", "dcl.typedef", "temp.inst"]
units = ["units/semantic_member_type_noexcept.cppm"]
mode = "run"
result = 42
*/
import semantic_member_type_noexcept;
int main() {
  using Y = X<int>;
  Y y;
  static_assert(noexcept(y.f()));
  return y.f();
}
