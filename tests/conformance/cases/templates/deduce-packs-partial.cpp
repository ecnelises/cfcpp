/* cf-test
purpose = "Deduce independent packs in the patterns of a class partial specialization"
clauses = ["temp.spec.partial","temp.variadic"]
mode = "run"
result = 42
hosted = false
[cxx20]
clauses = ["temp.class.spec","temp.variadic"]
*/
template <class... T> struct L {};
template <class A, class B> struct S;
template <class... X, class... Y> struct S<L<X...>, L<Y...>> {
  static constexpr int value = sizeof...(X) * 40 + sizeof...(Y);
};
int main() { return S<L<char>, L<int, char>>::value; }
