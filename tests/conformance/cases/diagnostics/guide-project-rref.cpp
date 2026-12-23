/* cf-test
purpose = "A direct alias keeps the class parameter of an implicit guide non-forwarding."
clauses = ["over.match.class.deduct", "temp.deduct.call", "temp.alias"]
mode = "diagnose"
code = "E.template.deduction"
*/
template <class T> struct A {
  A(T &&) {}
};
template <class U> using B = A<U>;
int main() {
  int i = 42;
  B b(i); // cf-fail
  return 42;
}
