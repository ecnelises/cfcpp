/* cf-test
purpose = "Reject an extra constructor argument when the base pack ends."
clauses = ["temp.variadic", "class.base.init"]
mode = "diagnose"
code = "E.template.pack"
*/
template <int N> struct B {
  B(int) {}
};
template <int... Ns> struct D : B<Ns>... {
  template <class... T> D(T... v) : B<Ns>(v)... {} // cf-fail
};
int main() {
  D<0, 1> d(1, 2, 3);
  return 42;
}
