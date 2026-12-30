/* cf-test
purpose = "Preserve volatile qualification in the deduced pointer parameter."
clauses = ["temp.deduct.call", "conv.qual"]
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
template<int I, class T> int read(volatile B<I, T> *) { return T::value; }
int main() {
  D d;
  return read<1>(&d);
}
