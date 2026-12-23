/* cf-test
purpose = "Reject indistinguishable constructors inherited from unrelated class templates."
clauses = ["over.match.class.deduct"]
mode = "diagnose"
code = "E.template.deduction"
years = [23, 26]
*/
template <class T> struct A {
  A(T) {}
  A() = default;
};
template <class U> struct B {
  B(U) {}
  B() = default;
};
template <class V> struct D : A<V>, B<V> {
  using A<V>::A;
  using B<V>::B;
};
int main() {
  D d(42); // cf-fail
}
