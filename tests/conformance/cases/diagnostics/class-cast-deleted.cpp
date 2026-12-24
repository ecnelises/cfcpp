/* cf-test
purpose = "Reject a discarded cast requiring a deleted copy constructor"
clauses = ["expr.static.cast", "expr.type.conv", "dcl.init"]
mode = "diagnose"
code = "E.copy.deleted"
*/
struct X {
  X() = default;
  X(const X &) = delete;
};
int main() {
  X x;
  static_cast<X>(x); // cf-fail
}
