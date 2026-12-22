/* cf-test
purpose = "Equally viable functions from distinct bases remain ambiguous after using declarations"
clauses = ["namespace.udecl","over.match.best"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
struct A {
  static int read(int);
};
struct B {
  static int read(int);
};
struct F : A, B {
  using A::read;
  using B::read;
};
int main() { return F::read(2); } // cf-fail
