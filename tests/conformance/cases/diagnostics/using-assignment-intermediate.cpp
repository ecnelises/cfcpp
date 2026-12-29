/* cf-test
purpose = "An intermediate implicit declaration hides an unintroduced grandparent assignment."
clauses = ["namespace.udecl"]
mode = "diagnose"
code = "E.overload.none"
*/
struct A {
  int n;
};
struct B : A {};
struct C : B {
  using B::operator=;
};
int main() {
  C c;
  c = A{42}; // cf-fail
  return c.n;
}
