/* cf-test
purpose = "A volatile base source cannot bind to an implicit const reference."
clauses = ["class.copy.assign"]
mode = "diagnose"
code = "E.overload.none"
*/
struct B {
  int n;
};
struct D : B {
  using B::operator=;
  int x;
};
int main() {
  D d{{0}, 22};
  volatile B b{20};
  d = b; // cf-fail
  return d.n + d.x;
}
