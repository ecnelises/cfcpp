/* cf-test
purpose = "Reject ambiguous deductions when the same key maps to two distinct types."
clauses = ["temp.deduct.call", "temp.deduct.type"]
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
struct D : B<1, C>, B<1, A> {};
template<int I, class T> int read(B<I, T> *) { return T::value; }
template<int I> int read(...) { return 9; }
int main() {
  D d;
  return read<1>(&d) + 33;
}
