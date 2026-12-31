/* cf-test
purpose = "Reject a disambiguator on a non-template in a functional cast."
clauses = ["temp.names", "expr.type.conv"]
mode = "diagnose"
code = "E.template"
*/
struct S {
  struct A {
    int x = 42;
  };
};
int main() { return S::template A{}.x; } // cf-fail
