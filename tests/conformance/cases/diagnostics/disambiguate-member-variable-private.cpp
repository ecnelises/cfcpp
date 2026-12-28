/* cf-test
purpose = "Enforce private access to a static member variable template."
clauses = ["temp.names", "expr.ref", "temp.static"]
mode = "diagnose"
code = "E.member.access"
*/
class X {
  template<class T> static constexpr int v = 42;
};
int main() {
  X x;
  return x.template v<int>; // cf-fail
}
