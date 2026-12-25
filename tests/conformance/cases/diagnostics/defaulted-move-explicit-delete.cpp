/* cf-test
purpose = "An explicitly deleted move is still a candidate and blocks the copy fallback."
clauses = ["class.copy.ctor", "dcl.fct.def.delete"]
mode = "diagnose"
code = "E.copy.deleted"
*/
struct Value {
  int n = 1;
  Value() = default;
  Value(const Value&) noexcept : n(42) {}
  Value(Value&&) = delete;
};
int main() {
  Value a;
  Value b = static_cast<Value&&>(a); // cf-fail
}
