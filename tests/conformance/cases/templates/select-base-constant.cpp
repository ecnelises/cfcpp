/* cf-test
purpose = "Resolve a static constant through the explicitly supplied type."
clauses = ["temp.deduct.call", "temp.deduct.type"]
mode = "run"
result = 42
*/
struct A {
  static constexpr int value = 21;
};
struct C {
  using type = C;
  static constexpr int value = 42;
};
template<class T> using Id = T;
template<int K, class T> struct B {};
struct D : B<1, A>, B<2, C> {};
template<class I, class T> int read(const B<I::value / 21, T> *) {
  return T::value;
}
template<class I> int read(...) { return 9; }
int main() {
  D d;
  return read<C>(&d);
}
