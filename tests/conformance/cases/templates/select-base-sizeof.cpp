/* cf-test
purpose = "Evaluate sizeof of a supplied type in a fixed base argument."
clauses = ["temp.deduct.call", "expr.sizeof"]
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
struct D : B<1, A>, B<sizeof(C) + 1, C> {};
template<class I, class T> int read(const B<sizeof(I) + 1, T> *) {
  return T::value;
}
template<class I> int read(...) { return 9; }
int main() {
  D d;
  return read<C>(&d);
}
