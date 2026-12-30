/* cf-test
purpose = "Evaluate an expression using the explicit prefix in each trial."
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
template<int K, class T> struct B {};
struct D : B<1, A>, B<2, C> {};
template<int I, class T> int read(const B<I + 1, T> *) { return T::value; }
template<int I> int read(...) { return 9; }
int main() {
  D d;
  return read<1>(&d);
}
