/* cf-test
purpose = "Respect the enclosing alias in a nested elaborated type."
clauses = ["dcl.type.elab"]
mode = "diagnose"
code = "E.type.elaborated"
*/
template<class T> struct X {
  using S = T;
  struct Y {
    struct S *p; // cf-fail
  };
};
int main() { return 42; }
