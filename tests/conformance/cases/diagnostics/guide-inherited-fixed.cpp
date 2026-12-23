/* cf-test
purpose = "An unrelated derived parameter cannot be recovered from a fixed base."
clauses = ["over.match.class.deduct"]
mode = "diagnose"
code = "E.template.deduction"
years = [23, 26]
*/
template <class T> struct B {
  T value;
  B(T x) : value(x) {}
};
template <class T> struct C : B<T> {
  using B<T>::B;
};

template <class T> struct E : B<int> {
  using B<int>::B;
};
int main() {
  E e(42); // cf-fail
}
