/* cf-test
purpose = "A projected class parameter preserves the rvalue requirement of the base."
clauses = ["over.match.class.deduct", "temp.deduct.call"]
mode = "diagnose"
code = "E.template.deduction"
years = [23, 26]
*/
template <class T> struct B {
  B(T &&) {}
};
template <class U> struct D : B<U> {
  using B<U>::B;
};
int main() {
  int i = 42;
  D d(i); // cf-fail
}
