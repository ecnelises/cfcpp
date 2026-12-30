/* cf-test
purpose = "Deduce two distinct base types at consecutive call sites."
clauses = ["temp.deduct.call", "temp.arg.explicit"]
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
  return read<1>(&d) - read<0>(&d) + 21;
}
