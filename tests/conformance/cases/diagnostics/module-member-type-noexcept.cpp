/* cf-test
purpose = "Reject a non-throwing assertion for an alias that makes the exception condition false."
clauses = ["module.import", "dcl.typedef", "temp.inst"]
units = ["units/semantic_member_type_bad_noexcept.cppm"]
mode = "diagnose"
code = "E.static_assert"
*/
import semantic_member_type_bad_noexcept;
int main() {
  using Y = X<long long>;
  static_assert(noexcept(Y{}.f())); // cf-fail
  return 42;
}
