/* cf-test
purpose = "An rvalue reference to a class parameter cannot forward an lvalue."
clauses = ["over.match.class.deduct", "temp.deduct.call"]
mode = "diagnose"
code = "E.template.deduction"
*/
template <class T> struct A {
  A(T &&) {}
};
int main() {
  int i = 42;
  A a(i); // cf-fail
}
