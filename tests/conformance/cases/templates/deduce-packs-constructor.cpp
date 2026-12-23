/* cf-test
purpose = "Constructor templates deduce independent packs from two class arguments"
clauses = ["temp.deduct.call","temp.variadic"]
mode = "run"
result = 42
hosted = false
*/
template <class... T> struct L {};
struct S {
  int n;
  template <class... A, class... B>
  S(L<A...>, L<B...>) : n(sizeof...(A) * 40 + sizeof...(B)) {}
};
int main() { return S(L<int>{}, L<double, char>{}).n; }
