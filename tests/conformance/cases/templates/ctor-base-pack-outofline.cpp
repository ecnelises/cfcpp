/* cf-test
purpose = "Bind both packs in a constructor defined outside its class."
clauses = ["temp.variadic", "class.base.init"]
mode = "run"
result = 42
*/
template <int N> struct B {
  int i;
  B(int x) : i(x + N) {}
};
template <int... N> struct D : B<N>... {
  template <class... T> D(T...);
};
template <int... N> template <class... T> D<N...>::D(T... xs) : B<N>(xs)... {}
int main() {
  D<1, 2> d(19, 20);
  return d.B<1>::i + d.B<2>::i;
}
