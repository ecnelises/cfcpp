/* cf-test
purpose = "A constraint on a derived class participates before selection."
clauses = ["over.match.class.deduct"]
mode = "diagnose"
code = "E.template.deduction"
years = [23, 26]
*/
template <class T> struct B {
  B(T) {}
};
template <class T>
  requires(sizeof(T) > 1)
struct D : B<T> {
  using B<T>::B;
};
int main() {
  D d(char(42)); // cf-fail
}
