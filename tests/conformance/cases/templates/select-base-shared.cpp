/* cf-test
purpose = "Use a shared virtual base with a distinct non-matching sibling."
clauses = ["temp.deduct.call", "class.mi"]
mode = "run"
result = 42
*/
struct A {
  static constexpr int value = 21;
};
struct C {
  static constexpr int value = 42;
};
template<int K, class T> struct B {
  using type = T;
};
struct L : virtual B<1, C> {};
struct R : virtual B<1, C> {};
struct D : L, R, B<0, A> {};
template<int I, class T> int read(B<I, T> *) { return T::value; }
template<int I> int read(...) { return 9; }
int main() {
  D d;
  return read<1>(&d);
}
