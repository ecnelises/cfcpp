/* cf-test
purpose = "Look up a member type in the explicitly bound prefix."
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
template<class K, class T> struct B {};
struct D : B<A, A>, B<C, C> {};
template<class I, class T> int read(const B<typename I::type, T> *) {
  return T::value;
}
template<class I> int read(...) { return 9; }
int main() {
  D d;
  return read<C>(&d);
}
