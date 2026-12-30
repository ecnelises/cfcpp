/* cf-test
purpose = "Substitute a deduced non-type parameter with a fixed destination type."
clauses = ["temp.deduct.call", "temp.arg.nontype"]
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
template<auto I, class T> int read(const B<I, T> *) { return T::value; }
template<auto I> int read(...) { return 9; }
int main() {
  D d;
  return read<2>(&d);
}
