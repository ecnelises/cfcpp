/* cf-test
purpose = "Substitute a pointer formed from an explicit type."
clauses = ["temp.deduct.call", "temp.arg.explicit"]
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
struct D : B<A *, A>, B<C *, C> {};
template<class I, class T> int read(const B<I *, T> *) { return T::value; }
template<class I> int read(...) { return 9; }
int main() {
  D d;
  return read<C>(&d);
}
