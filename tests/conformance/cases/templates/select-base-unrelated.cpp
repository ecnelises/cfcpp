/* cf-test
purpose = "Consider an ellipsis for a type with no matching bases."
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
struct D {};
template<int I, class T> int read(B<I, T> *) { return T::value; }
template<int I> int read(...) { return 9; }
int main() {
  D d;
  return read<1>(&d) + 33;
}
