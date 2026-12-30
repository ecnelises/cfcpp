/* cf-test
purpose = "Forward an explicit argument from an outer template into a base deduction."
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
struct D : B<1, A>, B<2, C>, B<3, C> {};
template<int I, class T> int read(B<I, T> *) { return T::value; }
template<int I> int read(...) { return 9; }
template<int I> int f(D *d) { return read<I>(d); }
int main() {
  D d;
  return f<3>(&d);
}
