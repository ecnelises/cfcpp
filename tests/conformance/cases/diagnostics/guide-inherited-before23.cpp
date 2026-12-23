/* cf-test
purpose = "In C++20 a constructor using-declaration introduces no deduction guides."
clauses = ["over.match.class.deduct"]
mode = "diagnose"
code = "E.template.deduction"
years = [20]
*/
template <class T> struct B {
  T value;
  B(T x) : value(x) {}
};
template <class T> struct C : B<T> {
  using B<T>::B;
};

int main() {
  C c(42); // cf-fail
}
