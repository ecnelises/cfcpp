/* cf-test
purpose = "Expand a pack through a chain of member type aliases."
clauses = ["over.match.class.deduct","temp.deduct"]
mode = "run"
result = 42
hosted = false
*/
template <class... T> struct K {
  using type = int;
};
template <class T, class... U> struct S {
  using X = K<T, U...>;
  using Y = typename X::type;
  int v;
  S(T x, U...) : v(x) {}
  S(double, T, Y) : v(1) {}
};
int main() {
  S x(42, 2);
  return x.v;
}
