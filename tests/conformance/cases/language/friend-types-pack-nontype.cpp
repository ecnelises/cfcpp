/* cf-test
purpose = "Expand a constant parameter pack inside friend specializations."
clauses = ["class.friend", "temp.variadic"]
mode = "run"
result = 42
years = [26]
*/
template <int N> struct A;
template <int... N> class X {
  friend A<N>...;
  int n = 21;
};
template <int N> struct A {
  static int get(X<1, 2> x) { return x.n; }
};
int main() { return A<1>::get({}) + A<2>::get({}); }
