/* cf-test
purpose = "A template prefix does not permit a non-template static data member."
clauses = ["temp.names", "expr.prim.id.qual"]
mode = "diagnose"
code = "E.template"
*/
struct S {
  static constexpr int A = 42;
};
int main() { return S::template A; } // cf-fail
