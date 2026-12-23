/* cf-test
purpose = "Recognize the direct base through an in-class alias."
clauses = ["over.match.class.deduct"]
mode = "run"
result = 42
years = [23, 26]
*/
template <class T> struct A {
  T n;
  A(T x) : n(x) {}
};
template <class V> struct D : A<V> {
  using Parent = A<V>;
  using Parent::Parent;
};
int main() {
  D d(42);
  return d.n;
}
