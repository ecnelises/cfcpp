/* cf-test
purpose = "Keep an ellipsis overload when the fixed argument matches no base."
clauses = ["temp.deduct.call", "over.match.best"]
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
struct D : B<0, A>, B<1, C> {};
template<int I, class T> int read(B<I, T> *) { return T::value; }
template<int I> int read(...) { return 9; }
int main() {
  D d;
  return read<2>(&d) + 33;
}
